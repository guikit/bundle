#include "remote_tcp_host.hpp"

#include "guikit/app/automation.hpp"
#include "keel/format.h"
#include "keel/fs.h"
#include "keel/io.h"
#include "keel/json.h"
#include "keel/number.h"
#include "keel/time.h"

namespace {

[[nodiscard]] bool SaveBase64FieldToFile(
    keel::StringRef respJson,
    keel::StringRef fieldName,
    keel::StringRef outPath,
    keel::String& outErr
) {
    auto doc = keel::json::parse_value(respJson);
    const auto* res = doc.is_ok() ? doc.value().find("result") : nullptr;
    const auto* b64V = res ? res->find(fieldName) : nullptr;
    if (!b64V || !b64V->is_string()) {
        outErr.assign(respJson);
        return false;
    }
    keel::Array<keel::u8> data;
    if (!guikit::AutomationBase64Decode(b64V->str_or(), data)) {
        outErr.assign("Invalid base64 payload");
        return false;
    }
    if (keel::fs_write_file(outPath, keel::ByteRef(data.data(), data.size())).is_err()) {
        outErr.assign("Failed to write output file");
        return false;
    }
    return true;
}

[[nodiscard]] keel::String PrettyPrintJson(keel::StringRef raw) {
    keel::String out;
    out.reserve(raw.size() + raw.size() / 2u);
    keel::i32 indent = 0;
    bool inStr = false;
    bool escaped = false;
    auto pushIndent = [&]() {
        for (keel::i32 k = 0; k < indent; ++k) {
            out.push_back(' ');
            out.push_back(' ');
        }
    };
    for (keel::usize i = 0u; i < raw.size(); ++i) {
        const char c = raw[i];
        if (inStr) {
            out.push_back(c);
            if (escaped) escaped = false;
            else if (c == '\\') escaped = true;
            else if (c == '"') inStr = false;
            continue;
        }
        if (c == '"') {
            inStr = true;
            out.push_back(c);
        } else if (c == '{' || c == '[') {
            out.push_back(c);
            if (i + 1u < raw.size() && ((c == '{' && raw[i + 1u] == '}') || (c == '[' && raw[i + 1u] == ']'))) {
                continue;
            }
            ++indent;
            out.push_back('\n');
            pushIndent();
        } else if (c == '}' || c == ']') {
            if (i > 0u && ((c == '}' && raw[i - 1u] == '{') || (c == ']' && raw[i - 1u] == '['))) {
                out.push_back(c);
            } else {
                if (indent > 0) --indent;
                out.push_back('\n');
                pushIndent();
                out.push_back(c);
            }
        } else if (c == ',') {
            out.push_back(c);
            out.push_back('\n');
            pushIndent();
        } else if (c == ':') {
            out.push_back(':');
            out.push_back(' ');
        } else if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
            out.push_back(c);
        }
    }
    return out;
}

[[nodiscard]] keel::String BuildSelectorParams(
    keel::StringRef selector,
    keel::StringRef extraKey = {},
    keel::StringRef extraRawVal = {}
) {
    keel::String params;
    keel::json::Writer w(params);
    w.begin_object();
    if (selector.starts_with("0x") || selector.starts_with("0X")) {
        w.field("id", selector);
    } else {
        w.field("text", selector);
    }
    w.end_object();
    w.finish();
    if (!extraKey.empty() && !extraRawVal.empty() && !params.empty() && params.back() == '}') {
        params.pop_back();
        params.push_back(',');
        params.push_back('"');
        params.append(extraKey);
        params.append("\":");
        params.append(extraRawVal);
        params.push_back('}');
    }
    return params;
}

void PrintUsage() {
    keel::println("Usage: guikit_ctl [--host <ip|auto>] [--port <7777>] [--timeout <ms>] [--pretty] <command> [args...]");
    keel::println("Commands:");
    keel::println("  discover | ping | info | logs [--since N] | gpu | state | step [N]");
    keel::println("  hw [all|telemetry|pcie|usb|usb-rescan|i2c|edid|audio|net|storage|backlight <pct>]");
    keel::println("  snapshot [--compact] [--depth N]");
    keel::println("  query [--type T] [--text S] [--id ID] [--anomalies]");
    keel::println("  click <sel> | toggle <sel> | scroll-to <sel> | key <keyName>");
    keel::println("  set-value <sel> <num> | set-text <sel> <str> | select <sel> <idx_or_option>");
    keel::println("  backend <toggle|gl|sw> | theme <dark|light> | dpi <scale>");
    keel::println("  screenshot <out.png> | compare-sw [--threshold N] [--diff <out.png>]");
    keel::println("  ls <remote_path> | push <local> <remote> | pull <remote> <local>");
    keel::println("  deploy-efi <local.efi> [--reboot] [--wait-online] | reboot | poweroff");
    keel::println("  rpc <method> [params_json] | batch <ndjson_file>");
}

} // namespace

int main(int argc, char* argv[]) {
    keel::String host = keel::String::from("auto");
    keel::u16 port = guikit::remote::kDefaultDebugPort;
    keel::u32 timeoutMs = 5000u;
    bool pretty = false;

    keel::i32 argi = 1;
    while (argi < argc) {
        const keel::StringRef a = argv[argi];
        if (a == "--host" && argi + 1 < argc) {
            host.assign(argv[argi + 1]);
            argi += 2;
        } else if (a == "--port" && argi + 1 < argc) {
            if (auto r = keel::parse_u64(argv[argi + 1], 10); r.is_ok()) {
                port = keel::as<keel::u16>(r.value());
            }
            argi += 2;
        } else if (a == "--timeout" && argi + 1 < argc) {
            if (auto r = keel::parse_u64(argv[argi + 1], 10); r.is_ok()) {
                timeoutMs = keel::as<keel::u32>(r.value());
            }
            argi += 2;
        } else if (a == "--pretty") {
            pretty = true;
            ++argi;
        } else {
            break;
        }
    }

    if (argi >= argc) {
        PrintUsage();
        return 1;
    }

    const keel::StringRef cmd = argv[argi++];
    if (cmd == "discover") {
        auto found = guikit::remote::RemoteTcpClient::Discover(port, 600u);
        for (keel::usize i = 0u; i < found.size(); ++i) {
            const keel::String payload = pretty ? PrettyPrintJson(found[i].rawJson.as_ref()) : found[i].rawJson.clone();
            keel::println("{} {}:{} {}", i, found[i].ip.as_ref(), found[i].port, payload.as_ref());
        }
        return found.empty() ? 1 : 0;
    }

    if (host.as_ref() == "auto") {
        auto found = guikit::remote::RemoteTcpClient::Discover(port, 350u);
        if (!found.empty()) {
            host = found[0].ip.clone();
            port = found[0].port;
        } else {
            host.assign("127.0.0.1");
        }
    }

    guikit::remote::RemoteTcpClient client;
    if (!client.Connect(host.as_ref(), port, timeoutMs)) {
        keel::eprintln("[guikit_ctl] Failed to connect to {}:{}", host.as_ref(), port);
        return 2;
    }

    keel::String resp;
    bool ok = false;

    if (cmd == "ping") {
        ok = client.Call("sys.ping", "", resp, timeoutMs);
    } else if (cmd == "info") {
        ok = client.Call("sys.info", "", resp, timeoutMs);
    } else if (cmd == "logs") {
        keel::u64 since = 0u;
        if (argi + 1 < argc && keel::StringRef(argv[argi]) == "--since") {
            if (auto r = keel::parse_u64(argv[argi + 1], 10); r.is_ok()) since = r.value();
        }
        char buf[64]{};
        ok = client.Call("sys.logs", keel::format_buf(buf, "{{\"sinceSeq\":{}}}", since), resp, timeoutMs);
    } else if (cmd == "gpu") {
        ok = client.Call("gpu.diag", "", resp, timeoutMs);
    } else if (cmd == "state") {
        ok = client.Call("app.get_state", "", resp, timeoutMs);
    } else if (cmd == "step") {
        keel::u32 count = 1u;
        if (argi < argc) {
            if (auto r = keel::parse_u64(argv[argi], 10); r.is_ok()) count = keel::as<keel::u32>(r.value());
        }
        char buf[64]{};
        ok = client.Call("app.step_frames", keel::format_buf(buf, "{{\"count\":{}}}", count), resp, timeoutMs);
    } else if (cmd == "backend" && argi < argc) {
        const keel::StringRef mode = argv[argi++];
        keel::String stResp;
        if (mode == "toggle") {
            ok = client.Call("app.set_state", "{\"toggleRenderer\":true}", resp, timeoutMs);
        } else if (client.Call("app.get_state", "", stResp, timeoutMs)) {
            auto doc = keel::json::parse_value(stResp.as_ref());
            const auto* res = doc.is_ok() ? doc.value().find("result") : nullptr;
            const bool isGpu = (res && res->find("gpu3d")) ? res->find("gpu3d")->bool_or(false) : false;
            const bool wantGpu = (mode == "gl" || mode == "gpu");
            if (wantGpu != isGpu) {
                ok = client.Call("app.set_state", "{\"toggleRenderer\":true}", resp, timeoutMs);
            } else {
                resp = keel::move(stResp);
                ok = true;
            }
        }
    } else if (cmd == "theme" && argi < argc) {
        const keel::StringRef t = argv[argi++];
        const bool dark = !(t == "light" || t == "Light");
        char buf[64]{};
        ok = client.Call("app.set_state", keel::format_buf(buf, "{{\"darkMode\":{}}}", dark ? "true" : "false"), resp, timeoutMs);
    } else if (cmd == "dpi" && argi < argc) {
        char buf[64]{};
        ok = client.Call("app.set_state", keel::format_buf(buf, "{{\"shellScale\":{}}}", argv[argi]), resp, timeoutMs);
    } else if (cmd == "hw") {
        const keel::StringRef sub = (argi < argc) ? argv[argi++] : "telemetry";
        if (sub == "all") {
            static constexpr keel::StringRef kSubs[8] = {
                "telemetry", "pcie", "usb", "i2c", "edid", "audio", "net", "storage"
            };
            resp.assign("{");
            ok = true;
            for (keel::usize i = 0u; i < 8u; ++i) {
                keel::String m = keel::String::from("hw.");
                m.append(kSubs[i]);
                keel::String subResp;
                if (!client.Call(m.as_ref(), "", subResp, timeoutMs)) {
                    ok = false;
                    break;
                }
                if (i > 0u) resp.push_back(',');
                resp.push_back('"');
                resp.append(kSubs[i]);
                resp.append("\":");
                auto doc = keel::json::parse_value(subResp.as_ref());
                if (doc.is_ok() && doc.value().find("result")) {
                    const keel::usize rPos = subResp.as_ref().find("\"result\":");
                    if (rPos != keel::kInvalidIndex && subResp.size() > rPos + 10u) {
                        resp.append(subResp.as_ref().substr(rPos + 9u, subResp.size() - rPos - 10u));
                    } else {
                        resp.append(subResp.as_ref());
                    }
                } else {
                    resp.append(subResp.as_ref());
                }
            }
            resp.push_back('}');
        } else if (sub == "backlight" && argi < argc) {
            char buf[64]{};
            ok = client.Call("hw.set_backlight", keel::format_buf(buf, "{{\"percent\":{}}}", argv[argi]), resp, timeoutMs);
        } else if (sub == "usb-rescan") {
            ok = client.Call("hw.usb_rescan", "", resp, timeoutMs);
        } else {
            keel::String m = keel::String::from("hw.");
            m.append(sub);
            ok = client.Call(m.as_ref(), "", resp, timeoutMs);
        }
    } else if (cmd == "snapshot") {
        bool compact = false;
        keel::u32 maxDepth = 32u;
        while (argi < argc) {
            const keel::StringRef a = argv[argi++];
            if (a == "--compact") compact = true;
            else if (a == "--depth" && argi < argc) {
                if (auto r = keel::parse_u64(argv[argi++], 10); r.is_ok()) maxDepth = keel::as<keel::u32>(r.value());
            }
        }
        char buf[96]{};
        ok = client.Call("ui.snapshot", keel::format_buf(buf, "{{\"compact\":{},\"maxDepth\":{}}}", compact ? "true" : "false", maxDepth), resp, timeoutMs);
    } else if (cmd == "query") {
        keel::String params;
        keel::json::Writer w(params);
        w.begin_object();
        while (argi < argc) {
            const keel::StringRef a = argv[argi++];
            if (a == "--type" && argi < argc) w.field("type", argv[argi++]);
            else if (a == "--text" && argi < argc) w.field("text", argv[argi++]);
            else if (a == "--id" && argi < argc) w.field("id", argv[argi++]);
            else if (a == "--anomalies") w.field("anomalies", true);
        }
        w.end_object();
        w.finish();
        ok = client.Call("ui.query", params.as_ref(), resp, timeoutMs);
    } else if (cmd == "click" && argi < argc) {
        ok = client.Call("action.click", BuildSelectorParams(argv[argi]).as_ref(), resp, timeoutMs);
    } else if (cmd == "toggle" && argi < argc) {
        ok = client.Call("action.toggle", BuildSelectorParams(argv[argi]).as_ref(), resp, timeoutMs);
    } else if (cmd == "scroll-to" && argi < argc) {
        ok = client.Call("action.scroll_to", BuildSelectorParams(argv[argi]).as_ref(), resp, timeoutMs);
    } else if (cmd == "set-value" && argi + 1 < argc) {
        ok = client.Call("action.set_value", BuildSelectorParams(argv[argi], "value", argv[argi + 1]).as_ref(), resp, timeoutMs);
    } else if (cmd == "set-text" && argi + 1 < argc) {
        keel::String valJson;
        keel::json::Writer vw(valJson);
        vw.string_value(argv[argi + 1]);
        vw.finish();
        ok = client.Call("action.set_text", BuildSelectorParams(argv[argi], "text", valJson.as_ref()).as_ref(), resp, timeoutMs);
    } else if (cmd == "select" && argi + 1 < argc) {
        const keel::StringRef sel = argv[argi];
        const keel::StringRef opt = argv[argi + 1];
        if (auto r = keel::parse_u64(opt, 10); r.is_ok()) {
            char buf[32]{};
            ok = client.Call("action.select", BuildSelectorParams(sel, "index", keel::format_buf(buf, "{}", r.value())).as_ref(), resp, timeoutMs);
        } else {
            keel::String valJson;
            keel::json::Writer vw(valJson);
            vw.string_value(opt);
            vw.finish();
            ok = client.Call("action.select", BuildSelectorParams(sel, "option", valJson.as_ref()).as_ref(), resp, timeoutMs);
        }
    } else if (cmd == "key" && argi < argc) {
        keel::String params;
        keel::json::Writer w(params);
        w.begin_object();
        w.field("key", argv[argi]);
        w.end_object();
        w.finish();
        ok = client.Call("input.key", params.as_ref(), resp, timeoutMs);
    } else if (cmd == "screenshot" && argi < argc) {
        const keel::StringRef outPath = argv[argi];
        if (client.Call("ui.screenshot", "{\"format\":\"png\"}", resp, timeoutMs)) {
            keel::String err;
            ok = SaveBase64FieldToFile(resp.as_ref(), "pngBase64", outPath, err);
            if (ok) {
                keel::println("Saved screenshot to {}", outPath);
                return 0;
            }
            resp = keel::move(err);
        }
    } else if (cmd == "compare-sw") {
        keel::u32 threshold = 4u;
        keel::StringRef diffPath{};
        while (argi < argc) {
            const keel::StringRef a = argv[argi++];
            if (a == "--threshold" && argi < argc) {
                if (auto r = keel::parse_u64(argv[argi++], 10); r.is_ok()) threshold = keel::as<keel::u32>(r.value());
            } else if (a == "--diff" && argi < argc) {
                diffPath = argv[argi++];
            }
        }
        char buf[96]{};
        ok = client.Call(
            "gpu.compare_sw",
            keel::format_buf(buf, "{{\"threshold\":{},\"includeDiffPng\":{}}}", threshold, diffPath.empty() ? "false" : "true"),
            resp,
            timeoutMs
        );
        if (ok && !diffPath.empty()) {
            keel::String err;
            if (SaveBase64FieldToFile(resp.as_ref(), "diffPngBase64", diffPath, err)) {
                keel::println("Saved diff heatmap to {}", diffPath);
            } else {
                keel::eprintln("[guikit_ctl] Failed to save diff PNG: {}", err.as_ref());
            }
        }
    } else if (cmd == "ls" && argi < argc) {
        keel::String params;
        keel::json::Writer w(params);
        w.begin_object();
        w.field("path", argv[argi]);
        w.end_object();
        w.finish();
        ok = client.Call("fs.list", params.as_ref(), resp, timeoutMs);
    } else if (cmd == "push" && argi + 1 < argc) {
        keel::u32 crc = 0u;
        keel::u64 bytes = 0u;
        keel::String err;
        ok = client.PushFile(argv[argi], argv[argi + 1], crc, bytes, err);
        if (ok) {
            keel::println("Pushed {} bytes (crc32=0x{:08x})", bytes, crc);
            return 0;
        }
        resp = keel::move(err);
    } else if (cmd == "pull" && argi + 1 < argc) {
        keel::u64 bytes = 0u;
        keel::String err;
        ok = client.PullFile(argv[argi], argv[argi + 1], bytes, err);
        if (ok) {
            keel::println("Pulled {} bytes", bytes);
            return 0;
        }
        resp = keel::move(err);
    } else if (cmd == "deploy-efi" && argi < argc) {
        const keel::StringRef localEfi = argv[argi++];
        bool doReboot = false;
        bool waitOnline = false;
        while (argi < argc) {
            const keel::StringRef fl = argv[argi++];
            if (fl == "--reboot") doReboot = true;
            else if (fl == "--wait-online") waitOnline = true;
        }
        keel::String mkResp;
        keel::discard(client.Call("fs.mkdir", "{\"path\":\"/data/staging\"}", mkResp, timeoutMs));
        keel::u32 crc = 0u;
        keel::u64 bytes = 0u;
        keel::String err;
        if (!client.PushFile(localEfi, "/data/staging/update.efi", crc, bytes, err)) {
            keel::eprintln("[guikit_ctl] Staging push failed: {}", err.as_ref());
            return 3;
        }
        char pbuf[160]{};
        ok = client.Call("sys.deploy_efi",
                         keel::format_buf(pbuf, "{{\"srcPath\":\"/data/staging/update.efi\",\"crc32\":{}}}", crc),
                         resp, 15000u);
        if (ok && doReboot && resp.as_ref().find("\"error\"") == keel::kInvalidIndex) {
            keel::println("{}", pretty ? PrettyPrintJson(resp.as_ref()).as_ref() : resp.as_ref());
            keel::String rResp;
            keel::discard(client.Call("sys.reboot", "", rResp, 3000u));
            client.Disconnect();
            if (waitOnline) {
                keel::sleep_ms(2000u);
                const keel::u64 deadline = keel::monotonic_ns() + 45000000000ULL;
                while (keel::monotonic_ns() < deadline) {
                    guikit::remote::RemoteTcpClient probe;
                    keel::String pResp;
                    if (probe.Connect(host.as_ref(), port, 1500u) &&
                        probe.Call("sys.ping", "", pResp, 1500u) &&
                        pResp.as_ref().find("\"pong\":true") != keel::kInvalidIndex) {
                        keel::println("[guikit_ctl] Target back online!");
                        return 0;
                    }
                    keel::sleep_ms(500u);
                }
                keel::eprintln("[guikit_ctl] Timed out waiting for target after reboot");
                return 4;
            }
            return 0;
        }
    } else if (cmd == "reboot") {
        ok = client.Call("sys.reboot", "", resp, timeoutMs);
    } else if (cmd == "poweroff") {
        ok = client.Call("sys.power_off", "", resp, timeoutMs);
    } else if (cmd == "rpc" && argi < argc) {
        const keel::StringRef method = argv[argi++];
        const keel::StringRef params = (argi < argc) ? argv[argi] : "";
        ok = client.Call(method, params, resp, timeoutMs);
    } else if (cmd == "batch" && argi < argc) {
        auto contentRes = keel::fs_read_file(argv[argi]);
        if (contentRes.is_err()) {
            keel::eprintln("[guikit_ctl] Failed to read batch file: {}", argv[argi]);
            return 3;
        }
        const keel::StringRef all(reinterpret_cast<const char*>(contentRes.value().data()), contentRes.value().size());
        keel::usize pos = 0u;
        ok = true;
        while (pos < all.size()) {
            keel::usize nl = all.find('\n', pos);
            if (nl == keel::kInvalidIndex) nl = all.size();
            keel::StringRef line = all.substr(pos, nl - pos);
            if (!line.empty() && line.back() == '\r') line = line.substr(0u, line.size() - 1u);
            pos = nl + 1u;
            if (line.empty()) continue;
            keel::String lineResp;
            if (!client.SendRawLine(line, lineResp, timeoutMs)) {
                ok = false;
                break;
            }
            keel::println("{}", pretty ? PrettyPrintJson(lineResp.as_ref()).as_ref() : lineResp.as_ref());
        }
        return ok ? 0 : 1;
    } else {
        PrintUsage();
        return 1;
    }

    if (!resp.empty()) {
        keel::println("{}", pretty ? PrettyPrintJson(resp.as_ref()).as_ref() : resp.as_ref());
    }
    return ok && resp.as_ref().find("\"error\"") == keel::kInvalidIndex ? 0 : 1;
}
