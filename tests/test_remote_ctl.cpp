#include "../tools/remote_tcp_host.hpp"

#include "guikit/actions/button.hpp"
#include "guikit/app/automation.hpp"
#include "guikit/app/main_window.hpp"
#include "guikit/controls/slider.hpp"
#include "guikit/layout/column.hpp"
#include "guikit/sw.hpp"
#include "keel/atomic.h"
#include "keel/fs.h"
#include "keel/io.h"
#include "keel/json.h"
#include "keel/thread.h"
#include "keel/time.h"

namespace {

keel::i32 g_failures = 0;

void Check(bool cond, keel::StringRef msg) noexcept {
    if (!cond) {
        keel::eprintln("[FAIL] {}", msg);
        ++g_failures;
    }
}

class HeadlessSwWindow final : public guikit::IPlatformWindow {
public:
    HeadlessSwWindow(keel::i32 w, keel::i32 h) : m_w(w), m_h(h) {}
    bool Create(const guikit::PlatformWindowDesc&, guikit::Context&, guikit::WindowHostCallbacks) override { return true; }
    void Destroy() noexcept override {}
    bool PumpEvents(guikit::Context&, bool, keel::i32) override { return true; }
    [[nodiscard]] keel::i32 GetFramebufferWidth() const noexcept override { return m_w; }
    [[nodiscard]] keel::i32 GetFramebufferHeight() const noexcept override { return m_h; }
    [[nodiscard]] keel::i32 GetLogicalWidth() const noexcept override { return m_w; }
    [[nodiscard]] keel::i32 GetLogicalHeight() const noexcept override { return m_h; }
    [[nodiscard]] keel::f32 GetDpiScale() const noexcept override { return 1.0f; }
    [[nodiscard]] keel::StringRef GetPlatformName() const noexcept override { return "headless-sw"; }
private:
    keel::i32 m_w{480};
    keel::i32 m_h{320};
};

} // namespace

int main() {
    guikit::sw::RegisterSwVectorBackend();
    const keel::StringRef tmpDir = "remote_ctl_test_tmp";
    keel::discard(keel::fs_remove_all(tmpDir));
    keel::discard(keel::fs_create_dirs(tmpDir));

    guikit::MainWindowConfig cfg{};
    cfg.width = 480;
    cfg.height = 320;
    cfg.highDpi = false;
    cfg.iconAsset = "";
    cfg.reactiveMode = false;

    guikit::MainWindow win(
        cfg,
        keel::make_unique<HeadlessSwWindow>(480, 320),
        keel::make_unique<guikit::sw::SwCanvas>(),
        guikit::GraphicsApi::None
    );

    keel::i32 clicks = 0;
    keel::f32 gain = 0.5f;
    win.SetRenderCallback([&](guikit::Context& ui) {
        if (auto col = guikit::Column(ui, {.gap = 10.0f, .padding = guikit::Padding::All(16.0f)})) {
            if (guikit::Button(ui, "Remote Click Me")) ++clicks;
            keel::discard(guikit::Slider(ui, gain, 0.0f, 1.0f, {.textLeft = "Gain"}));
        }
    });

    Check(win.Initialize(), "MainWindow Initialize");
    win.StepRenderFrameNow();

    guikit::remote::DesktopRemoteDebugServer server;
    Check(server.Start(win, "127.0.0.1", 0u, tmpDir, "test_remote_ctl", true, 0u), "DesktopRemoteDebugServer Start");
    const keel::u16 tcpPort = server.BoundTcpPort();
    const keel::u16 udpPort = server.BoundUdpPort();
    Check(tcpPort != 0u && udpPort != 0u, "Ephemeral TCP/UDP ports bound");

    keel::Atomic<bool> clientDone{false};
    auto clientThreadRes = keel::Thread::spawn([&]() {
        auto discovered = guikit::remote::RemoteTcpClient::Discover(udpPort, 500u, "127.0.0.1");
        Check(!discovered.empty(), "UDP discovery found server");

        guikit::remote::RemoteTcpClient cli;
        Check(cli.Connect("127.0.0.1", tcpPort, 2000u), "TCP connect");

        keel::String resp;
        Check(cli.Call("sys.ping", "", resp, 3000u) && resp.as_ref().find("\"pong\":true") != keel::kInvalidIndex, "sys.ping");
        Check(cli.Call("sys.info", "", resp, 3000u) && resp.as_ref().find("test_remote_ctl") != keel::kInvalidIndex, "sys.info");
        Check(cli.Call("ui.snapshot", "{\"compact\":true}", resp, 3000u) && resp.as_ref().find("Remote Click Me") != keel::kInvalidIndex, "ui.snapshot");
        Check(cli.Call("action.click", "{\"text\":\"Remote Click Me\"}", resp, 3000u) && resp.as_ref().find("\"ok\":true") != keel::kInvalidIndex, "action.click");
        Check(cli.Call("action.set_value", "{\"text\":\"Gain\",\"value\":0.85}", resp, 3000u) && resp.as_ref().find("\"ok\":true") != keel::kInvalidIndex, "action.set_value");
        Check(cli.Call("ui.screenshot", "{\"format\":\"png\"}", resp, 5000u) && resp.as_ref().find("\"pngBase64\"") != keel::kInvalidIndex, "ui.screenshot");
        Check(cli.Call("gpu.compare_sw", "", resp, 3000u) && resp.as_ref().find("\"alreadySw\":true") != keel::kInvalidIndex, "gpu.compare_sw");
        Check(cli.Call("ui.query", "{\"anomalies\":true}", resp, 3000u) &&
              resp.as_ref().find("\"anomalies\":[") != keel::kInvalidIndex &&
              resp.as_ref().find("\"nodes\":[") == keel::kInvalidIndex, "ui.query anomalies");
        Check(cli.Call("app.step", "{\"frames\":2}", resp, 3000u) && resp.as_ref().find("\"ok\":true") != keel::kInvalidIndex, "app.step alias");

        // Chunked push + pull + CRC32 round-trip
        keel::String srcPath = keel::String::from(tmpDir);
        srcPath.append("/src.bin");
        keel::String dstPath = keel::String::from(tmpDir);
        dstPath.append("/pulled.bin");
        keel::Array<keel::u8> payload;
        payload.resize(40000u, 0u);
        for (keel::usize i = 0u; i < payload.size(); ++i) payload[i] = keel::as<keel::u8>((i * 37u + 13u) & 0xFFu);
        Check(keel::fs_write_file(srcPath.as_ref(), keel::ByteRef(payload.data(), payload.size())).is_ok(), "Write test payload");

        keel::u32 crc = 0u;
        keel::u64 pushedBytes = 0u;
        keel::u64 pulledBytes = 0u;
        keel::String err;
        Check(cli.PushFile(srcPath.as_ref(), "/data/roundtrip.bin", crc, pushedBytes, err), "PushFile multi-chunk + CRC32");
        Check(pushedBytes == payload.size(), "Pushed byte count matches");
        Check(cli.PullFile("/data/roundtrip.bin", dstPath.as_ref(), pulledBytes, err), "PullFile multi-chunk");
        Check(pulledBytes == payload.size(), "Pulled byte count matches");
        auto pulled = keel::fs_read_file(dstPath.as_ref());
        Check(pulled.is_ok() &&
              guikit::AutomationCrc32(keel::ByteRef(pulled.value().data(), pulled.value().size())) == crc,
              "Pulled CRC32 matches pushed payload");

        cli.Disconnect();
        clientDone.store(true, keel::MemoryOrder::Release);
    });

    while (!clientDone.load(keel::MemoryOrder::Acquire)) {
        win.GetAutomation().DrainQueuedOnUiThread();
        keel::sleep_ms(1u);
    }
    if (clientThreadRes.is_ok()) clientThreadRes.value().join();

    Check(clicks == 1, "Remote TCP click incremented button counter");
    Check(gain > 0.84f && gain < 0.86f, "Remote TCP set_value updated slider gain");

    server.Stop();
    win.Shutdown();
    keel::discard(keel::fs_remove_all(tmpDir));

    if (g_failures == 0) {
        keel::println("[PASS] test_remote_ctl");
        return 0;
    }
    keel::eprintln("[FAIL] test_remote_ctl: {} failure(s)", g_failures);
    return 1;
}
