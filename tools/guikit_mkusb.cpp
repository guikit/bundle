#include "usb_image_builder.hpp"

#include "keel/format.h"
#include "keel/fs.h"
#include "keel/keel.h"

namespace {

[[nodiscard]] bool ParseU32Arg(keel::StringRef s, keel::u32& out) noexcept {
    if (s.empty()) return false;
    keel::u64 v = 0u;
    for (keel::usize i = 0u; i < s.size(); ++i) {
        const char c = s[i];
        if (c < '0' || c > '9') return false;
        v = v * 10u + keel::as<keel::u64>(c - '0');
        if (v > 65536u) return false;
    }
    out = keel::as<keel::u32>(v);
    return true;
}

[[nodiscard]] bool ParseArch(keel::StringRef s, guikit::tools::UsbBootArch& out) noexcept {
    if (s == "x86_64" || s == "amd64") { out = guikit::tools::UsbBootArch::X86_64; return true; }
    if (s == "aarch64" || s == "arm64") { out = guikit::tools::UsbBootArch::AArch64; return true; }
    if (s == "riscv64" || s == "rv64") { out = guikit::tools::UsbBootArch::RiscV64; return true; }
    if (s == "loongarch64" || s == "la64") { out = guikit::tools::UsbBootArch::LoongArch64; return true; }
    return false;
}

void PrintUsage() noexcept {
    keel::println("Usage: guikit_mkusb --arch <x86_64|aarch64|riscv64|loongarch64> --boot <path> --out <output.img>");
    keel::println("                    [--esp-mb <64>] [--data-mb <64>] [--video <video=WxH@DPI>]");
    keel::println("                    [--cmdline \"<ip=... video=...>\"] [--hybrid-mbr]");
    keel::println("                    [--efi-arm64 <BOOTAA64.EFI>] [--firmware-dir <dir>]");
}

} // namespace

int main(int argc, char** argv) { // keel-lint: ignore
    guikit::tools::UsbImageSpec spec{};
    keel::StringRef bootPath{};
    keel::StringRef efiArm64Path{};
    keel::StringRef firmwareDir{};
    keel::StringRef outPath{};
    keel::FixedString<256> cmdlineBuf{};
    auto appendCmdline = [&](keel::StringRef part) noexcept {
        if (part.empty()) return;
        if (!cmdlineBuf.empty() && cmdlineBuf.size() < 255u) {
            cmdlineBuf.append(" ");
        }
        cmdlineBuf.append(part);
    };

    for (keel::i32 i = 1; i < argc; ++i) {
        const keel::StringRef arg(argv[i]);
        auto nextArg = [&]() noexcept -> keel::StringRef {
            return (i + 1 < argc) ? keel::StringRef(argv[++i]) : keel::StringRef{};
        };
        if (arg == "-h" || arg == "--help") {
            PrintUsage();
            return 0;
        }
        if (arg == "--arch") {
            if (!ParseArch(nextArg(), spec.arch)) {
                keel::eprintln("[ERROR] Invalid --arch value");
                return 1;
            }
        } else if (arg == "--boot") {
            bootPath = nextArg();
        } else if (arg == "--efi-arm64") {
            efiArm64Path = nextArg();
        } else if (arg == "--firmware-dir") {
            firmwareDir = nextArg();
        } else if (arg == "--out") {
            outPath = nextArg();
        } else if (arg == "--esp-mb") {
            if (!ParseU32Arg(nextArg(), spec.espSizeMiB)) {
                keel::eprintln("[ERROR] Invalid --esp-mb value");
                return 1;
            }
        } else if (arg == "--data-mb") {
            if (!ParseU32Arg(nextArg(), spec.dataSizeMiB)) {
                keel::eprintln("[ERROR] Invalid --data-mb value");
                return 1;
            }
        } else if (arg == "--video") {
            appendCmdline(nextArg());
        } else if (arg == "--cmdline") {
            appendCmdline(nextArg());
        } else if (arg == "--hybrid-mbr") {
            spec.hybridMbrForRpi = true;
        } else {
            keel::eprintln("[ERROR] Unknown argument: {}", arg);
            PrintUsage();
            return 1;
        }
    }

    if (!cmdlineBuf.empty()) {
        spec.videoCmdline = cmdlineBuf.as_ref();
    }

    if (bootPath.empty() || outPath.empty()) {
        keel::eprintln("[ERROR] Both --boot and --out are required.");
        PrintUsage();
        return 1;
    }

    auto bootDataRes = keel::fs_read_file(bootPath);
    if (bootDataRes.is_err()) {
        keel::eprintln("[ERROR] Failed to read boot artifact: {}", bootPath);
        return 1;
    }
    spec.bootPayload = keel::ByteRef(bootDataRes.value().data(), bootDataRes.value().size());

    keel::Array<keel::u8> extraArm64Bytes;
    if (!efiArm64Path.empty()) {
        auto extraRes = keel::fs_read_file(efiArm64Path);
        if (extraRes.is_err()) {
            keel::eprintln("[ERROR] Failed to read --efi-arm64 artifact: {}", efiArm64Path);
            return 1;
        }
        extraArm64Bytes = keel::move(extraRes.value());
        spec.extraEfiArm64Payload = keel::ByteRef(extraArm64Bytes.data(), extraArm64Bytes.size());
    }

    if (!firmwareDir.empty()) {
        if (!keel::fs_is_dir(firmwareDir)) {
            keel::eprintln("[ERROR] --firmware-dir does not exist or is not a directory: {}", firmwareDir);
            return 1;
        }
        keel::u64 fwBytes = 0u;
        const keel::Error wErr = keel::fs_walk_dir(
            firmwareDir,
            [&](const keel::DirEntry& entry) -> bool {
                if (!entry.is_file) return true;
                auto st = keel::fs_stat(entry.full_path);
                if (st.is_ok()) {
                    fwBytes += keel::as<keel::u64>(st.value().size);
                }
                return true;
            }
        );
        if (wErr.is_err()) {
            keel::eprintln("[ERROR] Failed to scan --firmware-dir: {}", firmwareDir);
            return 1;
        }
        const keel::u32 fwMiB = keel::as<keel::u32>((fwBytes + (1024ULL * 1024ULL) - 1u) / (1024ULL * 1024ULL));
        spec.dataSizeMiB = keel::max<keel::u32>(spec.dataSizeMiB, fwMiB + 16u);
        spec.firmwareSourceDir = firmwareDir;
    }

    const keel::u64 totalBytes = guikit::tools::ComputeUsbImageTotalBytes(spec);
    guikit::tools::HostFileBlockDevice disk;
    keel::Error err = disk.create(outPath, totalBytes, 512u);
    if (err.is_err()) {
        keel::eprintln("[ERROR] Failed to create output image {}: code={}", outPath, keel::as<keel::i32>(err.code));
        return 1;
    }

    err = guikit::tools::BuildBootableUsbImage(disk, spec);
    keel::discard(disk.close());
    if (err.is_err()) {
        keel::eprintln("[ERROR] Failed to build bootable USB image: code={}", keel::as<keel::i32>(err.code));
        return 1;
    }

    keel::println("[OK] Wrote bootable USB image: {} ({} MiB)", outPath, totalBytes / (1024ULL * 1024ULL));
    return 0;
}
