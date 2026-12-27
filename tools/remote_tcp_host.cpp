#include "remote_tcp_host.hpp"

#include "guikit/app/automation.hpp"
#include "guikit/app/main_window.hpp"
#include "keel/format.h"
#include "keel/fs.h"
#include "keel/io.h"
#include "keel/json.h"
#include "keel/memory.h"
#include "keel/time.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace guikit::remote {

namespace {

constexpr keel::u64 kInvalidSock = 0xFFFFFFFFFFFFFFFFULL;

#if defined(_WIN32)
using NativeSock = SOCKET;
using SockLen = keel::i32;

void EnsureSocketsInit() noexcept {
    static keel::Mutex mu;
    static bool initialized = false;
    keel::LockGuard<keel::Mutex> lk(mu);
    if (!initialized) {
        WSADATA wsa{};
        if (WSAStartup(MAKEWORD(2, 2), &wsa) == 0) {
            initialized = true;
        }
    }
}

void CloseNativeSock(keel::u64 h) noexcept {
    if (h == kInvalidSock) return;
    closesocket(static_cast<NativeSock>(h));
}

bool PollReadable(keel::u64 h, keel::u32 timeoutMs) noexcept {
    if (h == kInvalidSock) return false;
    WSAPOLLFD pfd{};
    pfd.fd = static_cast<NativeSock>(h);
    pfd.events = POLLIN;
    return WSAPoll(&pfd, 1u, keel::as<keel::i32>(timeoutMs)) > 0 && ((pfd.revents & (POLLIN | POLLERR | POLLHUP)) != 0);
}
#else
using NativeSock = keel::i32;
using SockLen = socklen_t;

void EnsureSocketsInit() noexcept {}

void CloseNativeSock(keel::u64 h) noexcept {
    if (h == kInvalidSock) return;
    close(static_cast<NativeSock>(h));
}

bool PollReadable(keel::u64 h, keel::u32 timeoutMs) noexcept {
    if (h == kInvalidSock) return false;
    struct pollfd pfd{};
    pfd.fd = static_cast<NativeSock>(h);
    pfd.events = POLLIN;
    return poll(&pfd, 1u, keel::as<keel::i32>(timeoutMs)) > 0 && ((pfd.revents & (POLLIN | POLLERR | POLLHUP)) != 0);
}
#endif

[[nodiscard]] bool WriteAllSock(keel::u64 h, keel::ByteRef bytes) noexcept {
    keel::usize sent = 0u;
    while (sent < bytes.size()) {
        const auto rc = send(
            static_cast<NativeSock>(h),
            reinterpret_cast<const char*>(bytes.data() + sent),
            keel::as<keel::i32>(keel::min<keel::usize>(bytes.size() - sent, 65536u)),
            0
        );
        if (rc <= 0) return false;
        sent += keel::as<keel::usize>(rc);
    }
    return true;
}

[[nodiscard]] keel::String ExtractIdRawJson(const keel::json::Value& root) {
    keel::String out;
    const auto* idVal = root.find("id");
    if (!idVal || idVal->is_null()) {
        out.assign("null");
        return out;
    }
    keel::json::Writer w(out);
    if (idVal->is_string()) w.string_value(idVal->str_or());
    else if (idVal->is_uint()) w.uint_value(idVal->u64_or());
    else if (idVal->is_int()) w.int_value(idVal->i64_or());
    else w.null_value();
    w.finish();
    return out;
}

[[nodiscard]] bool ResolveSandboxedPath(keel::StringRef root, keel::StringRef relOrVirt, keel::String& outHostPath) {
    outHostPath.clear();
    if (root.empty() || relOrVirt.empty()) return false;
    if (relOrVirt.find("..") != keel::kInvalidIndex) return false;
    keel::StringRef sub = relOrVirt;
    if (sub.starts_with("/data/")) sub = sub.substr(6u);
    else if (sub == "/data") sub = "";
    else if (sub.starts_with("/")) sub = sub.substr(1u);

    outHostPath.assign(root);
    if (!outHostPath.empty() && outHostPath.back() != '/' && outHostPath.back() != '\\') {
        outHostPath.push_back('/');
    }
    outHostPath.append(sub);
    return true;
}

} // namespace

// ============================================================================
// DesktopRemoteDebugServer
// ============================================================================

bool DesktopRemoteDebugServer::Start(
    MainWindow& window,
    keel::StringRef bindIp,
    keel::u16 tcpPort,
    keel::StringRef fsRootDir,
    keel::StringRef appName,
    bool enableUdpDiscovery,
    keel::u16 udpPort
) {
    if (m_running.load(keel::MemoryOrder::Acquire)) return true;
    EnsureSocketsInit();
    m_window = &window;
    m_fsRoot.assign(fsRootDir);
    m_appName.assign(appName.empty() ? "guikit_desktop" : appName);
    m_stop.store(false, keel::MemoryOrder::Release);

    NativeSock ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#if defined(_WIN32)
    if (ls == INVALID_SOCKET) return false;
#else
    if (ls < 0) return false;
#endif
    const keel::i32 reuse = 1;
    keel::discard(setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse)));

    sockaddr_in sin{};
    sin.sin_family = AF_INET;
    sin.sin_port = htons(tcpPort);
    if (bindIp.empty() || bindIp == "0.0.0.0") {
        sin.sin_addr.s_addr = htonl(INADDR_ANY);
    } else {
        keel::String ipZ = keel::String::from(bindIp);
        if (inet_pton(AF_INET, ipZ.c_str(), &sin.sin_addr) != 1) {
            CloseNativeSock(keel::as<keel::u64>(ls));
            return false;
        }
    }
    if (bind(ls, reinterpret_cast<const sockaddr*>(&sin), sizeof(sin)) != 0 || listen(ls, 8) != 0) {
        CloseNativeSock(keel::as<keel::u64>(ls));
        return false;
    }
    sockaddr_in bound{};
    SockLen blen = sizeof(bound);
    if (getsockname(ls, reinterpret_cast<sockaddr*>(&bound), &blen) == 0) {
        m_boundTcpPort = ntohs(bound.sin_port);
    } else {
        m_boundTcpPort = tcpPort;
    }
    m_listenSock = keel::as<keel::u64>(ls);

    m_udpSock = kInvalidSock;
    m_boundUdpPort = 0u;
    if (enableUdpDiscovery) {
        NativeSock us = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
#if defined(_WIN32)
        const bool uOk = (us != INVALID_SOCKET);
#else
        const bool uOk = (us >= 0);
#endif
        if (uOk) {
            keel::discard(setsockopt(us, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse)));
            sockaddr_in usin{};
            usin.sin_family = AF_INET;
            usin.sin_port = htons(udpPort == 0u ? m_boundTcpPort : udpPort);
            usin.sin_addr.s_addr = htonl(INADDR_ANY);
            if (bind(us, reinterpret_cast<const sockaddr*>(&usin), sizeof(usin)) == 0) {
                sockaddr_in ubound{};
                SockLen ulen = sizeof(ubound);
                if (getsockname(us, reinterpret_cast<sockaddr*>(&ubound), &ulen) == 0) {
                    m_boundUdpPort = ntohs(ubound.sin_port);
                }
                m_udpSock = keel::as<keel::u64>(us);
            } else {
                CloseNativeSock(keel::as<keel::u64>(us));
            }
        }
    }

    m_running.store(true, keel::MemoryOrder::Release);
    auto tr = keel::Thread::spawn([this]() { ServerLoop(); }, "guikit_remote_tcp");
    if (tr.is_err()) {
        m_running.store(false, keel::MemoryOrder::Release);
        return false;
    }
    m_thread = keel::move(tr.value());
    return true;
}

void DesktopRemoteDebugServer::Stop() noexcept {
    if (!m_running.load(keel::MemoryOrder::Acquire) && m_listenSock == kInvalidSock) return;
    m_stop.store(true, keel::MemoryOrder::Release);
    if (m_thread.joinable()) {
        m_thread.join();
    }
    if (m_listenSock != kInvalidSock) {
        CloseNativeSock(m_listenSock);
        m_listenSock = kInvalidSock;
    }
    if (m_udpSock != kInvalidSock) {
        CloseNativeSock(m_udpSock);
        m_udpSock = kInvalidSock;
    }
    m_running.store(false, keel::MemoryOrder::Release);
}

void DesktopRemoteDebugServer::HandleDiscovery(
    keel::u64 udpHandle,
    const void* addrPtr,
    keel::usize addrLen,
    keel::ByteRef payload
) {
    const keel::StringRef msg(reinterpret_cast<const char*>(payload.data()), payload.size());
    if (msg.find("GUIKIT_DISCOVER_V1") == keel::kInvalidIndex) return;
    keel::String reply;
    keel::json::Writer w(reply);
    w.begin_object();
    w.field("magic", "GUIKIT_DESKTOP_V1");
    w.field("app", m_appName.as_ref());
    w.field("ip", "127.0.0.1");
    w.field("port", m_boundTcpPort);
    w.end_object();
    w.finish();
    keel::discard(sendto(
        static_cast<NativeSock>(udpHandle),
        reply.data(),
        keel::as<keel::i32>(reply.size()),
        0,
        static_cast<const sockaddr*>(addrPtr),
        keel::as<SockLen>(addrLen)
    ));
}

void DesktopRemoteDebugServer::ServerLoop() {
    while (!m_stop.load(keel::MemoryOrder::Acquire)) {
        if (m_udpSock != kInvalidSock && PollReadable(m_udpSock, 10u)) {
            char buf[256]{};
            sockaddr_in src{};
            SockLen slen = sizeof(src);
            const auto n = recvfrom(
                static_cast<NativeSock>(m_udpSock),
                buf,
                keel::as<keel::i32>(sizeof(buf)),
                0,
                reinterpret_cast<sockaddr*>(&src),
                &slen
            );
            if (n > 0) {
                HandleDiscovery(m_udpSock, &src, keel::as<keel::usize>(slen),
                                keel::ByteRef(reinterpret_cast<const keel::u8*>(buf), keel::as<keel::usize>(n)));
            }
        }
        if (PollReadable(m_listenSock, 30u)) {
            sockaddr_in cli{};
            SockLen clen = sizeof(cli);
            NativeSock cs = accept(static_cast<NativeSock>(m_listenSock), reinterpret_cast<sockaddr*>(&cli), &clen);
#if defined(_WIN32)
            const bool cOk = (cs != INVALID_SOCKET);
#else
            const bool cOk = (cs >= 0);
#endif
            if (cOk) {
                const keel::i32 nodelay = 1;
                keel::discard(setsockopt(cs, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&nodelay), sizeof(nodelay)));
                ServeClient(keel::as<keel::u64>(cs));
            }
        }
    }
    m_running.store(false, keel::MemoryOrder::Release);
}

void DesktopRemoteDebugServer::ServeClient(keel::u64 sockHandle) {
    RemoteRpcSession rpc;
    keel::Array<keel::String> lines;
    keel::u8 rx[4096]{};
    keel::String resp;

    while (!m_stop.load(keel::MemoryOrder::Acquire)) {
        if (!PollReadable(sockHandle, 50u)) continue;
        const auto n = recv(static_cast<NativeSock>(sockHandle), reinterpret_cast<char*>(rx), keel::as<keel::i32>(sizeof(rx)), 0);
        if (n <= 0) break;
        lines.clear();
        if (!rpc.FeedBytes(keel::ByteRef(rx, keel::as<keel::usize>(n)), lines)) break;
        for (keel::usize i = 0u; i < lines.size(); ++i) {
            resp.clear();
            DispatchRequest(lines[i].as_ref(), resp);
            if (!resp.empty()) {
                if (!WriteAllSock(sockHandle, keel::ByteRef(reinterpret_cast<const keel::u8*>(resp.data()), resp.size()))) {
                    CloseNativeSock(sockHandle);
                    return;
                }
            }
        }
    }
    CloseNativeSock(sockHandle);
}

void DesktopRemoteDebugServer::DispatchRequest(keel::StringRef line, keel::String& outLine) {
    auto parsed = keel::json::parse_value(line);
    if (parsed.is_err() || !parsed.value().is_object()) {
        RemoteRpcSession::FormatErrorLine("null", -32700, "Invalid JSON", outLine);
        return;
    }
    const auto& root = parsed.value();
    const keel::String idRaw = ExtractIdRawJson(root);
    const auto* mVal = root.find("method");
    if (!mVal || !mVal->is_string()) {
        RemoteRpcSession::FormatErrorLine(idRaw.as_ref(), -32600, "Missing method", outLine);
        return;
    }
    const keel::StringRef method = mVal->str_or();
    const auto* params = root.find("params");
    if (method.starts_with("sys.")) {
        HandleSys(idRaw.as_ref(), method, params, outLine);
        return;
    }
    if (method.starts_with("fs.")) {
        HandleFs(idRaw.as_ref(), method, params, outLine);
        return;
    }
    if (!m_window) {
        RemoteRpcSession::FormatErrorLine(idRaw.as_ref(), -32010, "MainWindow unavailable", outLine);
        return;
    }
    outLine = m_window->GetAutomation().ExecuteRpcBlocking(line, 5000u);
    if (!outLine.empty() && outLine.back() != '\n') outLine.push_back('\n');
}

void DesktopRemoteDebugServer::HandleSys(keel::StringRef idRaw, keel::StringRef method, const void*, keel::String& out) {
    if (method == "sys.ping") {
        RemoteRpcSession::FormatResultLine(idRaw, "{\"pong\":true}", out);
        return;
    }
    if (method == "sys.info") {
        keel::String res;
        keel::json::Writer w(res);
        w.begin_object();
        w.field("app", m_appName.as_ref());
        w.field("platform", "desktop");
        w.field("port", m_boundTcpPort);
        w.field("dataMounted", !m_fsRoot.empty());
        w.field("espMounted", false);
        w.end_object();
        w.finish();
        RemoteRpcSession::FormatResultLine(idRaw, res.as_ref(), out);
        return;
    }
    if (method == "sys.logs") {
        RemoteRpcSession::FormatResultLine(idRaw, "{\"startSeq\":0,\"nextSeq\":0,\"writeSeq\":0,\"text\":\"\"}", out);
        return;
    }
    RemoteRpcSession::FormatErrorLine(idRaw, -32601, "Unsupported sys.* method on desktop server", out);
}

void DesktopRemoteDebugServer::HandleFs(keel::StringRef idRaw, keel::StringRef method, const void* paramsPtr, keel::String& out) {
    const auto* p = static_cast<const keel::json::Value*>(paramsPtr);
    if (method == "fs.sync") {
        RemoteRpcSession::FormatResultLine(idRaw, "{\"ok\":true}", out);
        return;
    }
    if (m_fsRoot.empty()) {
        RemoteRpcSession::FormatErrorLine(idRaw, -32030, "Desktop fsRoot not configured", out);
        return;
    }
    const keel::StringRef vpath = (p && p->is_object() && p->find("path")) ? p->find("path")->str_or() : keel::StringRef{};
    keel::String hostPath;
    if (!ResolveSandboxedPath(m_fsRoot.as_ref(), vpath, hostPath)) {
        RemoteRpcSession::FormatErrorLine(idRaw, -32602, "Invalid path", out);
        return;
    }

    if (method == "fs.mkdir") {
        keel::discard(keel::fs_create_dirs(hostPath.as_ref()));
        RemoteRpcSession::FormatResultLine(idRaw, "{\"ok\":true}", out);
        return;
    }
    if (method == "fs.write_chunk") {
        const keel::u64 offset = (p && p->find("offset")) ? p->find("offset")->u64_or(0u) : 0u;
        const bool truncate = (p && p->find("truncate")) ? p->find("truncate")->bool_or(false) : false;
        const keel::StringRef b64 = (p && p->find("dataBase64")) ? p->find("dataBase64")->str_or() : keel::StringRef{};
        keel::Array<keel::u8> data;
        if (!AutomationBase64Decode(b64, data)) {
            RemoteRpcSession::FormatErrorLine(idRaw, -32602, "Invalid base64 payload", out);
            return;
        }
        auto f = keel::File::open(hostPath.as_ref(), truncate ? keel::FileMode::Write : keel::FileMode::ReadWrite);
        if (f.is_err()) {
            RemoteRpcSession::FormatErrorLine(idRaw, -32037, "open failed", out);
            return;
        }
        auto wr = f.value().pwrite(offset, keel::ByteRef(data.data(), data.size()));
        keel::discard(f.value().flush());
        if (wr.is_err()) {
            RemoteRpcSession::FormatErrorLine(idRaw, -32038, "write failed", out);
            return;
        }
        keel::String res;
        keel::json::Writer w(res);
        w.begin_object();
        w.field("ok", true);
        w.field("written", wr.value());
        w.end_object();
        w.finish();
        RemoteRpcSession::FormatResultLine(idRaw, res.as_ref(), out);
        return;
    }
    if (method == "fs.read_chunk") {
        const keel::u64 offset = (p && p->find("offset")) ? p->find("offset")->u64_or(0u) : 0u;
        const keel::usize length = (p && p->find("length"))
            ? keel::clamp<keel::usize>(keel::as<keel::usize>(p->find("length")->u64_or(16384u)), 1u, 65536u)
            : 16384u;
        auto f = keel::File::open(hostPath.as_ref(), keel::FileMode::Read);
        if (f.is_err()) {
            RemoteRpcSession::FormatErrorLine(idRaw, -32035, "open failed", out);
            return;
        }
        keel::discard(f.value().seek(keel::as<keel::i64>(offset), keel::SeekOrigin::Begin));
        keel::Array<keel::u8> buf;
        buf.resize(length, 0u);
        auto rr = f.value().read(keel::MutByteRef(buf.data(), buf.size()));
        if (rr.is_err()) {
            RemoteRpcSession::FormatErrorLine(idRaw, -32036, "read failed", out);
            return;
        }
        keel::String b64;
        AutomationBase64Encode(keel::ByteRef(buf.data(), rr.value()), b64);
        keel::String res;
        keel::json::Writer w(res);
        w.begin_object();
        w.field("offset", offset);
        w.field("length", rr.value());
        w.field("eof", rr.value() < length);
        w.field("dataBase64", b64.as_ref());
        w.end_object();
        w.finish();
        RemoteRpcSession::FormatResultLine(idRaw, res.as_ref(), out);
        return;
    }
    if (method == "fs.verify_crc32") {
        auto bytes = keel::fs_read_file(hostPath.as_ref());
        if (bytes.is_err()) {
            RemoteRpcSession::FormatErrorLine(idRaw, -32035, "read failed", out);
            return;
        }
        const keel::u32 crc = AutomationCrc32(keel::ByteRef(bytes.value().data(), bytes.value().size()));
        keel::String res;
        keel::json::Writer w(res);
        w.begin_object();
        w.field("path", vpath);
        w.field("size", bytes.value().size());
        w.field("crc32", crc);
        w.end_object();
        w.finish();
        RemoteRpcSession::FormatResultLine(idRaw, res.as_ref(), out);
        return;
    }
    RemoteRpcSession::FormatErrorLine(idRaw, -32601, "Unsupported fs.* method", out);
}

// ============================================================================
// RemoteTcpClient
// ============================================================================

keel::Array<DiscoveredTarget> RemoteTcpClient::Discover(
    keel::u16 port,
    keel::u32 timeoutMs,
    keel::StringRef targetIp
) {
    keel::Array<DiscoveredTarget> out;
    EnsureSocketsInit();
    NativeSock s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
#if defined(_WIN32)
    if (s == INVALID_SOCKET) return out;
#else
    if (s < 0) return out;
#endif
    const keel::i32 bcast = 1;
    keel::discard(setsockopt(s, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&bcast), sizeof(bcast)));

    sockaddr_in dst{};
    dst.sin_family = AF_INET;
    dst.sin_port = htons(port);
    keel::String ipZ = keel::String::from(targetIp);
    if (inet_pton(AF_INET, ipZ.c_str(), &dst.sin_addr) != 1) {
        CloseNativeSock(keel::as<keel::u64>(s));
        return out;
    }

    keel::StaticArray<keel::u64, 17> sockets{};
    keel::usize socketCount = 0u;
    sockets[socketCount++] = keel::as<keel::u64>(s);

    const keel::StringRef probe = "GUIKIT_DISCOVER_V1";
    keel::discard(sendto(s, probe.data(), keel::as<keel::i32>(probe.size()), 0,
                         reinterpret_cast<const sockaddr*>(&dst), sizeof(dst)));

#if defined(_WIN32)
    if (targetIp == "255.255.255.255") {
        alignas(8) keel::u8 addrBuf[4096]{};
        DWORD bytesRet = 0u;
        if (WSAIoctl(s, SIO_ADDRESS_LIST_QUERY, nullptr, 0u,
                     addrBuf, keel::as<DWORD>(sizeof(addrBuf)),
                     &bytesRet, nullptr, nullptr) == 0) {
            const auto* list = reinterpret_cast<const SOCKET_ADDRESS_LIST*>(addrBuf);
            for (keel::i32 idx = 0; idx < list->iAddressCount && socketCount < sockets.size(); ++idx) {
                const SOCKET_ADDRESS& sa = list->Address[idx];
                if (!sa.lpSockaddr || sa.lpSockaddr->sa_family != AF_INET) continue;
                const auto* sinLocal = reinterpret_cast<const sockaddr_in*>(sa.lpSockaddr);
                const keel::u32 hostIp = ntohl(sinLocal->sin_addr.s_addr);
                if (hostIp == 0u || ((hostIp >> 24) == 127u)) continue;

                NativeSock ns = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
                if (ns == INVALID_SOCKET) continue;
                keel::discard(setsockopt(ns, SOL_SOCKET, SO_BROADCAST,
                                         reinterpret_cast<const char*>(&bcast), sizeof(bcast)));
                sockaddr_in bindAddr{};
                bindAddr.sin_family = AF_INET;
                bindAddr.sin_port = 0u;
                bindAddr.sin_addr = sinLocal->sin_addr;
                if (bind(ns, reinterpret_cast<const sockaddr*>(&bindAddr), sizeof(bindAddr)) != 0) {
                    CloseNativeSock(keel::as<keel::u64>(ns));
                    continue;
                }
                keel::discard(sendto(ns, probe.data(), keel::as<keel::i32>(probe.size()), 0,
                                     reinterpret_cast<const sockaddr*>(&dst), sizeof(dst)));
                sockaddr_in dirDst{};
                dirDst.sin_family = AF_INET;
                dirDst.sin_port = htons(port);
                dirDst.sin_addr.s_addr = htonl(hostIp | 0xFFu);
                keel::discard(sendto(ns, probe.data(), keel::as<keel::i32>(probe.size()), 0,
                                     reinterpret_cast<const sockaddr*>(&dirDst), sizeof(dirDst)));
                sockets[socketCount++] = keel::as<keel::u64>(ns);
            }
        }
    }
#endif

    const keel::u64 deadlineNs = keel::monotonic_ns() + keel::as<keel::u64>(timeoutMs) * 1000000ULL;
    while (keel::monotonic_ns() < deadlineNs) {
        bool anyRx = false;
        for (keel::usize si = 0u; si < socketCount; ++si) {
            const keel::u32 waitMs = (si + 1u == socketCount) ? 20u : 0u;
            if (!PollReadable(sockets[si], waitMs)) continue;
            anyRx = true;
            char buf[1024]{};
            sockaddr_in src{};
            SockLen slen = sizeof(src);
            const auto n = recvfrom(static_cast<NativeSock>(sockets[si]),
                                    buf, keel::as<keel::i32>(sizeof(buf) - 1u), 0,
                                    reinterpret_cast<sockaddr*>(&src), &slen);
            if (n <= 0) continue;
            char ipBuf[64]{};
            inet_ntop(AF_INET, &src.sin_addr, ipBuf, sizeof(ipBuf));
            DiscoveredTarget t{};
            t.ip.assign(ipBuf);
            t.port = port;
            t.rawJson.assign(keel::StringRef(buf, keel::as<keel::usize>(n)));
            auto doc = keel::json::parse_value(t.rawJson.as_ref());
            if (doc.is_ok() && doc.value().is_object()) {
                if (const auto* p = doc.value().find("port")) {
                    t.port = keel::as<keel::u16>(p->u64_or(port));
                }
                if (const auto* ip = doc.value().find("ip"); ip && ip->is_string() && !ip->str_or().empty()) {
                    t.ip.assign(ip->str_or());
                }
            }
            bool dup = false;
            for (keel::usize ei = 0u; ei < out.size(); ++ei) {
                if (out[ei].ip == t.ip && out[ei].port == t.port) {
                    dup = true;
                    break;
                }
            }
            if (!dup) {
                out.push_back(keel::move(t));
            }
        }
        if (!anyRx) continue;
    }
    for (keel::usize si = 0u; si < socketCount; ++si) {
        CloseNativeSock(sockets[si]);
    }
    return out;
}

bool RemoteTcpClient::Connect(keel::StringRef host, keel::u16 port, keel::u32 timeoutMs) {
    Disconnect();
    EnsureSocketsInit();
    NativeSock s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#if defined(_WIN32)
    if (s == INVALID_SOCKET) return false;
#else
    if (s < 0) return false;
#endif
    sockaddr_in sin{};
    sin.sin_family = AF_INET;
    sin.sin_port = htons(port);
    keel::String hostZ = keel::String::from(host);
    if (inet_pton(AF_INET, hostZ.c_str(), &sin.sin_addr) != 1) {
        CloseNativeSock(keel::as<keel::u64>(s));
        return false;
    }

#if defined(_WIN32)
    // Bind directly to the longest-prefix matching local UP interface so VPN routes
    // (e.g. 192.168.0.0/16) cannot hijack direct Ethernet subnet traffic (e.g. 192.168.1.77).
    const keel::u32 targetIp = ntohl(sin.sin_addr.s_addr);
    if ((targetIp >> 24) != 127u) {
        INTERFACE_INFO ifaces[32]{};
        DWORD bytesRet = 0u;
        if (WSAIoctl(s, SIO_GET_INTERFACE_LIST, nullptr, 0u,
                     ifaces, keel::as<DWORD>(sizeof(ifaces)),
                     &bytesRet, nullptr, nullptr) == 0) {
            const keel::usize count = keel::as<keel::usize>(bytesRet) / sizeof(INTERFACE_INFO);
            keel::u32 bestMask = 0u;
            bool foundBind = false;
            sockaddr_in bindAddr{};
            for (keel::usize idx = 0u; idx < count; ++idx) {
                const auto flags = ifaces[idx].iiFlags;
                if ((flags & IFF_UP) == 0u || (flags & IFF_LOOPBACK) != 0u) continue;
                if (ifaces[idx].iiAddress.Address.sa_family != AF_INET ||
                    ifaces[idx].iiNetmask.Address.sa_family != AF_INET) {
                    continue;
                }
                const keel::u32 localIp = ntohl(ifaces[idx].iiAddress.AddressIn.sin_addr.s_addr);
                const keel::u32 mask = ntohl(ifaces[idx].iiNetmask.AddressIn.sin_addr.s_addr);
                if (localIp == 0u || mask == 0u) continue;
                if ((localIp & mask) == (targetIp & mask) && mask > bestMask) {
                    bestMask = mask;
                    bindAddr = {};
                    bindAddr.sin_family = AF_INET;
                    bindAddr.sin_port = 0u;
                    bindAddr.sin_addr = ifaces[idx].iiAddress.AddressIn.sin_addr;
                    foundBind = true;
                }
            }
            if (foundBind) {
                keel::discard(bind(s, reinterpret_cast<const sockaddr*>(&bindAddr), sizeof(bindAddr)));
            }
        }
    }
#endif

    const keel::u32 effTimeoutMs = (timeoutMs == 0u) ? 3000u : timeoutMs;
    bool connected = false;
#if defined(_WIN32)
    u_long nonBlock = 1u;
    keel::discard(ioctlsocket(s, FIONBIO, &nonBlock));
    if (connect(s, reinterpret_cast<const sockaddr*>(&sin), sizeof(sin)) == 0) {
        connected = true;
    } else if (WSAGetLastError() == WSAEWOULDBLOCK) {
        WSAPOLLFD pfd{};
        pfd.fd = s;
        pfd.events = POLLOUT;
        const auto pr = WSAPoll(&pfd, 1u, keel::as<keel::i32>(effTimeoutMs));
        if (pr > 0) {
            keel::i32 soErr = 0;
            SockLen errLen = sizeof(soErr);
            if (getsockopt(s, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&soErr), &errLen) == 0 && soErr == 0) {
                connected = true;
            }
        }
    }
    nonBlock = 0u;
    keel::discard(ioctlsocket(s, FIONBIO, &nonBlock));
#else
    const keel::i32 origFlags = fcntl(s, F_GETFL, 0);
    if (origFlags >= 0) {
        keel::discard(fcntl(s, F_SETFL, origFlags | O_NONBLOCK));
    }
    if (connect(s, reinterpret_cast<const sockaddr*>(&sin), sizeof(sin)) == 0) {
        connected = true;
    } else if (errno == EINPROGRESS) {
        struct pollfd pfd{};
        pfd.fd = s;
        pfd.events = POLLOUT;
        const auto pr = poll(&pfd, 1u, keel::as<keel::i32>(effTimeoutMs));
        if (pr > 0) {
            keel::i32 soErr = 0;
            SockLen errLen = sizeof(soErr);
            if (getsockopt(s, SOL_SOCKET, SO_ERROR, &soErr, &errLen) == 0 && soErr == 0) {
                connected = true;
            }
        }
    }
    if (origFlags >= 0) {
        keel::discard(fcntl(s, F_SETFL, origFlags));
    }
#endif
    if (!connected) {
        CloseNativeSock(keel::as<keel::u64>(s));
        return false;
    }
    const keel::i32 nodelay = 1;
    keel::discard(setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&nodelay), sizeof(nodelay)));
    m_sock = keel::as<keel::u64>(s);
    m_rxBuf.clear();
    return true;
}

void RemoteTcpClient::Disconnect() noexcept {
    if (m_sock != kInvalidSock) {
        CloseNativeSock(m_sock);
        m_sock = kInvalidSock;
    }
    m_rxBuf.clear();
}

bool RemoteTcpClient::SendRawLine(keel::StringRef requestJson, keel::String& outResponseJson, keel::u32 timeoutMs) {
    outResponseJson.clear();
    if (!IsConnected()) return false;
    keel::String wire = keel::String::from(requestJson);
    if (wire.empty() || wire.back() != '\n') wire.push_back('\n');
    if (!WriteAllSock(m_sock, keel::ByteRef(reinterpret_cast<const keel::u8*>(wire.data()), wire.size()))) {
        return false;
    }

    const keel::u64 deadlineNs = keel::monotonic_ns() + keel::as<keel::u64>(timeoutMs) * 1000000ULL;
    for (;;) {
        const keel::usize nl = m_rxBuf.as_ref().find('\n');
        if (nl != keel::kInvalidIndex) {
            keel::usize end = nl;
            if (end > 0u && m_rxBuf[end - 1u] == '\r') --end;
            outResponseJson.assign(m_rxBuf.as_ref().substr(0u, end));
            const keel::String remain = keel::String::from(m_rxBuf.as_ref().substr(nl + 1u));
            m_rxBuf = remain.clone();
            return true;
        }
        if (keel::monotonic_ns() >= deadlineNs) return false;
        if (!PollReadable(m_sock, 50u)) continue;
        char buf[8192]{};
        const auto n = recv(static_cast<NativeSock>(m_sock), buf, keel::as<keel::i32>(sizeof(buf)), 0);
        if (n <= 0) return false;
        m_rxBuf.append(keel::StringRef(buf, keel::as<keel::usize>(n)));
    }
}

bool RemoteTcpClient::Call(keel::StringRef method, keel::StringRef paramsJson, keel::String& outResponseJson, keel::u32 timeoutMs) {
    keel::String req;
    req.append("{\"jsonrpc\":\"2.0\",\"id\":");
    char numBuf[32]{};
    req.append(keel::format_buf(numBuf, "{}", m_nextId++));
    req.append(",\"method\":\"");
    req.append(method);
    req.append("\"");
    if (!paramsJson.empty()) {
        req.append(",\"params\":");
        req.append(paramsJson);
    }
    req.push_back('}');
    return SendRawLine(req.as_ref(), outResponseJson, timeoutMs);
}

bool RemoteTcpClient::PushFile(
    keel::StringRef localPath,
    keel::StringRef remotePath,
    keel::u32& outCrc32,
    keel::u64& outBytes,
    keel::String& outErr
) {
    outErr.clear();
    auto dataRes = keel::fs_read_file(localPath);
    if (dataRes.is_err()) {
        outErr.assign("Failed to read local file");
        return false;
    }
    const auto& data = dataRes.value();
    outBytes = data.size();
    outCrc32 = AutomationCrc32(keel::ByteRef(data.data(), data.size()));

    constexpr keel::usize kChunk = 32768u;
    keel::usize off = 0u;
    bool first = true;
    keel::String resp;
    while (off < data.size() || first) {
        const keel::usize take = keel::min<keel::usize>(kChunk, data.size() - off);
        keel::String b64;
        if (take > 0u) {
            AutomationBase64Encode(keel::ByteRef(data.data() + off, take), b64);
        }
        keel::String params;
        keel::json::Writer w(params);
        w.begin_object();
        w.field("path", remotePath);
        w.field("offset", off);
        w.field("truncate", first);
        w.field("dataBase64", b64.as_ref());
        w.end_object();
        w.finish();
        if (!Call("fs.write_chunk", params.as_ref(), resp, 8000u) ||
            resp.as_ref().find("\"error\"") != keel::kInvalidIndex) {
            outErr.assign(resp.empty() ? "fs.write_chunk timeout" : resp.as_ref());
            return false;
        }
        off += take;
        first = false;
        if (data.empty()) break;
    }

    keel::String vParams;
    keel::json::Writer vw(vParams);
    vw.begin_object();
    vw.field("path", remotePath);
    vw.end_object();
    vw.finish();
    if (!Call("fs.verify_crc32", vParams.as_ref(), resp, 8000u)) {
        outErr.assign("fs.verify_crc32 failed");
        return false;
    }
    auto doc = keel::json::parse_value(resp.as_ref());
    if (doc.is_err() || !doc.value().find("result")) {
        outErr.assign(resp.as_ref());
        return false;
    }
    const keel::u32 remoteCrc = keel::as<keel::u32>(doc.value().find("result")->find("crc32")->u64_or(0u));
    if (remoteCrc != outCrc32) {
        outErr.assign("CRC32 verification mismatch after push");
        return false;
    }
    return true;
}

bool RemoteTcpClient::PullFile(
    keel::StringRef remotePath,
    keel::StringRef localPath,
    keel::u64& outBytes,
    keel::String& outErr
) {
    outErr.clear();
    outBytes = 0u;
    keel::Array<keel::u8> acc;
    keel::u64 off = 0u;
    keel::String resp;
    for (;;) {
        keel::String params;
        keel::json::Writer w(params);
        w.begin_object();
        w.field("path", remotePath);
        w.field("offset", off);
        w.field("length", 16384u);
        w.end_object();
        w.finish();
        if (!Call("fs.read_chunk", params.as_ref(), resp, 8000u)) {
            outErr.assign("fs.read_chunk failed");
            return false;
        }
        auto doc = keel::json::parse_value(resp.as_ref());
        const auto* res = doc.is_ok() ? doc.value().find("result") : nullptr;
        if (!res) {
            outErr.assign(resp.as_ref());
            return false;
        }
        const keel::StringRef b64 = res->find("dataBase64") ? res->find("dataBase64")->str_or() : keel::StringRef{};
        keel::Array<keel::u8> chunk;
        if (!AutomationBase64Decode(b64, chunk)) {
            outErr.assign("Invalid base64 chunk");
            return false;
        }
        for (keel::usize i = 0u; i < chunk.size(); ++i) acc.push_back(chunk[i]);
        off += chunk.size();
        if (res->find("eof") && res->find("eof")->bool_or(true)) break;
        if (chunk.empty()) break;
    }
    if (keel::fs_write_file(localPath, keel::ByteRef(acc.data(), acc.size())).is_err()) {
        outErr.assign("Failed to write local file");
        return false;
    }
    outBytes = acc.size();
    return true;
}

} // namespace guikit::remote
