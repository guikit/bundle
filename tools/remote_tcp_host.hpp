#pragma once

#include "keel/array.h"
#include "keel/atomic.h"
#include "keel/core.h"
#include "keel/ref.h"
#include "keel/string.h"
#include "keel/sync.h"
#include "keel/thread.h"

namespace guikit {
class MainWindow;
} // namespace guikit

namespace guikit::remote {

inline constexpr keel::u16 kDefaultDebugPort = 7777u;

struct DiscoveredTarget {
    keel::String ip{};
    keel::u16 port{kDefaultDebugPort};
    keel::String rawJson{};
};

/// Desktop/Host TCP+UDP debug server wrapping `MainWindow::GetAutomation()` + sandboxed `fs.*`.
/// Used by `test_remote_ctl` and optional desktop remote inspection (`--remote-port`).
class DesktopRemoteDebugServer {
public:
    DesktopRemoteDebugServer() noexcept = default;
    ~DesktopRemoteDebugServer() noexcept { Stop(); }

    DesktopRemoteDebugServer(const DesktopRemoteDebugServer&) = delete;
    DesktopRemoteDebugServer& operator=(const DesktopRemoteDebugServer&) = delete;

    [[nodiscard]] bool Start(
        MainWindow& window,
        keel::StringRef bindIp = "127.0.0.1",
        keel::u16 tcpPort = 0u,
        keel::StringRef fsRootDir = {},
        keel::StringRef appName = "guikit_desktop",
        bool enableUdpDiscovery = true,
        keel::u16 udpPort = 0u
    );
    void Stop() noexcept;

    [[nodiscard]] bool IsRunning() const noexcept { return m_running.load(keel::MemoryOrder::Acquire); }
    [[nodiscard]] keel::u16 BoundTcpPort() const noexcept { return m_boundTcpPort; }
    [[nodiscard]] keel::u16 BoundUdpPort() const noexcept { return m_boundUdpPort; }

private:
    void ServerLoop();
    void ServeClient(keel::u64 sockHandle);
    void HandleDiscovery(keel::u64 udpHandle, const void* addrPtr, keel::usize addrLen, keel::ByteRef payload);
    void DispatchRequest(keel::StringRef line, keel::String& outLine);
    void HandleSys(keel::StringRef idRaw, keel::StringRef method, const void* paramsPtr, keel::String& out);
    void HandleFs(keel::StringRef idRaw, keel::StringRef method, const void* paramsPtr, keel::String& out);

    MainWindow* m_window{nullptr};
    keel::String m_fsRoot{};
    keel::FixedString<64> m_appName{"guikit_desktop"};
    keel::u64 m_listenSock{0xFFFFFFFFFFFFFFFFULL};
    keel::u64 m_udpSock{0xFFFFFFFFFFFFFFFFULL};
    keel::u16 m_boundTcpPort{0u};
    keel::u16 m_boundUdpPort{0u};
    keel::Atomic<bool> m_running{false};
    keel::Atomic<bool> m_stop{false};
    keel::Thread m_thread{};
};

/// Host TCP+UDP client used by `guikit_ctl` and `test_remote_ctl`.
class RemoteTcpClient {
public:
    RemoteTcpClient() noexcept = default;
    ~RemoteTcpClient() noexcept { Disconnect(); }

    RemoteTcpClient(const RemoteTcpClient&) = delete;
    RemoteTcpClient& operator=(const RemoteTcpClient&) = delete;

    [[nodiscard]] static keel::Array<DiscoveredTarget> Discover(
        keel::u16 port = kDefaultDebugPort,
        keel::u32 timeoutMs = 400u,
        keel::StringRef targetIp = "255.255.255.255"
    );

    [[nodiscard]] bool Connect(keel::StringRef host, keel::u16 port = kDefaultDebugPort, keel::u32 timeoutMs = 3000u);
    void Disconnect() noexcept;
    [[nodiscard]] bool IsConnected() const noexcept { return m_sock != 0xFFFFFFFFFFFFFFFFULL; }

    [[nodiscard]] bool SendRawLine(keel::StringRef requestJson, keel::String& outResponseJson, keel::u32 timeoutMs = 5000u);
    [[nodiscard]] bool Call(keel::StringRef method, keel::StringRef paramsJson, keel::String& outResponseJson, keel::u32 timeoutMs = 5000u);

    [[nodiscard]] bool PushFile(keel::StringRef localPath, keel::StringRef remotePath, keel::u32& outCrc32, keel::u64& outBytes, keel::String& outErr);
    [[nodiscard]] bool PullFile(keel::StringRef remotePath, keel::StringRef localPath, keel::u64& outBytes, keel::String& outErr);

private:
    keel::u64 m_sock{0xFFFFFFFFFFFFFFFFULL};
    keel::u64 m_nextId{1u};
    keel::String m_rxBuf{};
};

} // namespace guikit::remote
