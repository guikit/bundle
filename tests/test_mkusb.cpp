#include "usb_image_builder.hpp"

#include "keel/array.h"
#include "keel/bare/block_device.h"
#include "keel/bare/exfat.h"
#include "keel/bare/fat32.h"
#include "keel/bare/partition.h"
#include "keel/fs.h"
#include "keel/keel.h"

namespace {

keel::i32 g_failures = 0;

void Check(bool cond, keel::StringRef msg) noexcept {
    if (!cond) {
        keel::eprintln("FAIL: {}", msg);
        ++g_failures;
    }
}

[[nodiscard]] bool BytesEqual(keel::ByteRef a, keel::ByteRef b) noexcept {
    if (a.size() != b.size()) return false;
    for (keel::usize i = 0u; i < a.size(); ++i) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

[[nodiscard]] keel::Array<keel::u8> ReadWholeFsFile(keel::bare::Filesystem& fs, keel::StringRef path) {
    keel::Array<keel::u8> out;
    keel::bare::FsNodeInfo info{};
    auto hRes = fs.open_file(path, keel::bare::FsOpenFlags{.read = true}, info);
    if (hRes.is_err()) return out;
    out.resize(keel::as<keel::usize>(info.size), keel::u8{0u});
    if (!out.empty()) {
        keel::discard(fs.pread_file(hRes.value(), 0u, keel::MutByteRef(out.data(), out.size())));
    }
    keel::discard(fs.close_file(hRes.value()));
    return out;
}

void TestProtectiveUefiX86_64() {
    keel::Array<keel::u8> bootBytes;
    bootBytes.resize(73123u, keel::u8{0u});
    for (keel::usize i = 0u; i < bootBytes.size(); ++i) {
        bootBytes[i] = keel::as<keel::u8>((i * 37u + 13u) & 0xFFu);
    }

    guikit::tools::UsbImageSpec spec{};
    spec.arch = guikit::tools::UsbBootArch::X86_64;
    spec.hybridMbrForRpi = false;
    spec.espSizeMiB = 16u;
    spec.dataSizeMiB = 14u;
    spec.bootPayload = keel::ByteRef(bootBytes.data(), bootBytes.size());
    spec.videoCmdline = "video=1920x1080@120";

    const keel::u64 totalBytes = guikit::tools::ComputeUsbImageTotalBytes(spec);
    keel::Array<keel::u8> img;
    img.resize(keel::as<keel::usize>(totalBytes), keel::u8{0u});
    keel::bare::RamBlockDevice disk;
    Check(disk.init(keel::MutByteRef(img.data(), img.size()), 512u).is_ok(), "RAM disk init (x86_64)");
    Check(guikit::tools::BuildBootableUsbImage(disk, spec).is_ok(), "BuildBootableUsbImage (x86_64 UEFI GPT)");

    // Canonical Protective MBR check
    Check(img[446u + 4u] == 0xEEu && img[510u] == 0x55u && img[511u] == 0xAAu, "Canonical protective MBR (0xEE)");

    auto ptRes = keel::bare::parse_partitions(disk);
    Check(ptRes.is_ok(), "parse_partitions succeeds (x86_64)");
    if (ptRes.is_ok()) {
        const auto& pt = ptRes.value();
        Check(pt.scheme == keel::bare::PartitionScheme::Gpt && pt.count == 2u, "GPT has exactly 2 partitions");
        Check(pt.entries[0].name.as_ref() == "EFI SYSTEM", "Partition 0 named EFI SYSTEM");
        Check(pt.entries[0].type_guid == keel::bare::kGptEfiSystemTypeGuid, "Partition 0 has ESP GUID");
        Check(pt.entries[1].name.as_ref() == "KEEL_LIVE", "Partition 1 named KEEL_LIVE");
        Check(pt.entries[1].type_guid == keel::bare::kGptBasicDataTypeGuid, "Partition 1 has Basic Data GUID");

        keel::bare::PartitionBlockDevice espPart;
        Check(espPart.init(disk, pt.entries[0].first_lba, pt.entries[0].block_count).is_ok(), "ESP slice init");
        auto fatRes = keel::bare::Fat32Filesystem::mount(espPart);
        Check(fatRes.is_ok(), "FAT32 ESP mounts");
        if (fatRes.is_ok()) {
            const auto readBack = ReadWholeFsFile(*fatRes.value(), "/EFI/BOOT/BOOTX64.EFI");
            Check(BytesEqual(keel::ByteRef(readBack.data(), readBack.size()), spec.bootPayload), "BOOTX64.EFI byte-exact match");
            const auto cmdBack = ReadWholeFsFile(*fatRes.value(), "/cmdline.txt");
            const keel::StringRef expectedCmd = "video=1920x1080@120";
            bool cmdMatches = (cmdBack.size() == expectedCmd.size());
            for (keel::usize i = 0u; cmdMatches && i < expectedCmd.size(); ++i) {
                cmdMatches = (cmdBack[i] == keel::as<keel::u8>(expectedCmd[i]));
            }
            Check(cmdMatches, "cmdline.txt preserved");

            const auto nshBack = ReadWholeFsFile(*fatRes.value(), "/startup.nsh");
            const keel::StringRef expectedNsh = "\\EFI\\BOOT\\BOOTX64.EFI video=1920x1080@120\n";
            bool nshMatches = (nshBack.size() == expectedNsh.size());
            for (keel::usize i = 0u; nshMatches && i < expectedNsh.size(); ++i) {
                nshMatches = (nshBack[i] == keel::as<keel::u8>(expectedNsh[i]));
            }
            Check(nshMatches, "startup.nsh invokes BOOTX64.EFI with video cmdline");
        }

        keel::bare::PartitionBlockDevice dataPart;
        Check(dataPart.init(disk, pt.entries[1].first_lba, pt.entries[1].block_count).is_ok(), "KEEL_LIVE slice init");
        auto exfatRes = keel::bare::ExfatFilesystem::mount(dataPart);
        Check(exfatRes.is_ok(), "exFAT KEEL_LIVE mounts");
        if (exfatRes.is_ok()) {
            const auto welcome = ReadWholeFsFile(*exfatRes.value(), "/welcome.txt");
            Check(!welcome.empty(), "exFAT /welcome.txt readable");
            Check(exfatRes.value()->stat("/ftp").is_ok(), "exFAT /ftp exists");
            Check(exfatRes.value()->stat("/firmware").is_ok(), "exFAT /firmware exists");
        }
    }
}

void TestHybridMbrRpiAArch64() {
    keel::Array<keel::u8> kernelBytes;
    kernelBytes.resize(40960u, keel::u8{0x5Au});

    guikit::tools::UsbImageSpec spec{};
    spec.arch = guikit::tools::UsbBootArch::AArch64;
    spec.hybridMbrForRpi = true;
    spec.espSizeMiB = 16u;
    spec.dataSizeMiB = 14u;
    spec.videoCmdline = "video=1280x720@96";
    spec.bootPayload = keel::ByteRef(kernelBytes.data(), kernelBytes.size());

    const keel::u64 totalBytes = guikit::tools::ComputeUsbImageTotalBytes(spec);
    keel::Array<keel::u8> img;
    img.resize(keel::as<keel::usize>(totalBytes), keel::u8{0u});
    keel::bare::RamBlockDevice disk;
    Check(disk.init(keel::MutByteRef(img.data(), img.size()), 512u).is_ok(), "RAM disk init (aarch64)");
    Check(guikit::tools::BuildBootableUsbImage(disk, spec).is_ok(), "BuildBootableUsbImage (aarch64 Hybrid MBR+GPT)");

    // Hybrid MBR check for Raspberry Pi 4/5 BootROM
    Check(img[446u + 0u] == 0x80u, "Hybrid MBR slot 0 active boot flag 0x80");
    Check(img[446u + 4u] == 0x0Cu, "Hybrid MBR slot 0 FAT32 LBA type 0x0C");
    const keel::u32 mbrStartLba = keel::as<keel::u32>(img[446u + 8u]) |
                                  (keel::as<keel::u32>(img[446u + 9u]) << 8u) |
                                  (keel::as<keel::u32>(img[446u + 10u]) << 16u) |
                                  (keel::as<keel::u32>(img[446u + 11u]) << 24u);
    Check(mbrStartLba == 2048u, "Hybrid MBR slot 0 starts at LBA 2048");
    Check(img[446u + 16u + 4u] == 0xEEu, "Hybrid MBR slot 1 protective GPT entry 0xEE");

    auto ptRes = keel::bare::parse_partitions(disk);
    Check(ptRes.is_ok() && ptRes.value().scheme == keel::bare::PartitionScheme::Gpt && ptRes.value().count == 2u,
          "Hybrid MBR+GPT still parses cleanly as 2-partition GPT");
    if (ptRes.is_ok() && ptRes.value().count >= 1u) {
        keel::bare::PartitionBlockDevice espPart;
        Check(espPart.init(disk, ptRes.value().entries[0].first_lba, ptRes.value().entries[0].block_count).is_ok(), "ARM64 ESP slice init");
        auto fatRes = keel::bare::Fat32Filesystem::mount(espPart);
        Check(fatRes.is_ok(), "ARM64 FAT32 ESP mounts");
        if (fatRes.is_ok()) {
            const auto kBack = ReadWholeFsFile(*fatRes.value(), "/kernel8.img");
            Check(BytesEqual(keel::ByteRef(kBack.data(), kBack.size()), spec.bootPayload), "kernel8.img byte-exact match");
            const auto cfgBack = ReadWholeFsFile(*fatRes.value(), "/config.txt");
            Check(!cfgBack.empty(), "config.txt exists on RPi FAT32");
            const auto cmdBack = ReadWholeFsFile(*fatRes.value(), "/cmdline.txt");
            const keel::StringRef expectedCmd = "video=1280x720@96";
            bool cmdMatches = (cmdBack.size() == expectedCmd.size());
            for (keel::usize i = 0u; cmdMatches && i < expectedCmd.size(); ++i) {
                cmdMatches = (cmdBack[i] == keel::as<keel::u8>(expectedCmd[i]));
            }
            Check(cmdMatches, "cmdline.txt preserved on RPi FAT32");
        }
    }
}

void TestFirmwarePopulationOnKeelLive() {
    auto tmpDirRes = keel::fs_create_temp_dir("guikit_mkusb_fw_");
    Check(tmpDirRes.is_ok(), "create temp firmware dir");
    if (tmpDirRes.is_err()) return;
    const keel::String fwRoot = keel::move(tmpDirRes.value());

    const keel::String i915Dir = keel::path_join(fwRoot.as_ref(), "i915");
    const keel::String maliDir = keel::path_join(fwRoot.as_ref(), "arm/mali/arch10.8");
    Check(keel::fs_create_dirs(i915Dir.as_ref()).is_ok(), "create i915 firmware subdir");
    Check(keel::fs_create_dirs(maliDir.as_ref()).is_ok(), "create mali firmware subdir");

    keel::Array<keel::u8> gucData;
    gucData.resize(4099u, keel::u8{0u});
    for (keel::usize i = 0u; i < gucData.size(); ++i) gucData[i] = keel::as<keel::u8>((i * 19u + 7u) & 0xFFu);
    keel::Array<keel::u8> csfData;
    csfData.resize(2053u, keel::u8{0u});
    for (keel::usize i = 0u; i < csfData.size(); ++i) csfData[i] = keel::as<keel::u8>((i * 41u + 3u) & 0xFFu);
    keel::Array<keel::u8> extraData;
    extraData.resize(512u, keel::u8{0xA5u});

    const keel::String gucPath = keel::path_join(i915Dir.as_ref(), "adlp_guc_70.bin");
    const keel::String csfPath = keel::path_join(maliDir.as_ref(), "mali_csffw.bin");
    Check(keel::fs_write_file(gucPath.as_ref(), keel::ByteRef(gucData.data(), gucData.size())).is_ok(), "write host guc blob");
    Check(keel::fs_write_file(csfPath.as_ref(), keel::ByteRef(csfData.data(), csfData.size())).is_ok(), "write host csf blob");

    guikit::tools::UsbExtraDataFile extraFiles[1]{};
    extraFiles[0].destPath = keel::String::from("/firmware/custom/extra.bin");
    extraFiles[0].bytes = extraData.clone();

    guikit::tools::UsbImageSpec spec{};
    spec.arch = guikit::tools::UsbBootArch::X86_64;
    spec.espSizeMiB = 40u;
    spec.dataSizeMiB = 14u;
    spec.firmwareSourceDir = fwRoot.as_ref();
    spec.extraDataFiles = keel::ArrayRef<guikit::tools::UsbExtraDataFile>(extraFiles, 1u);

    const keel::u64 totalBytes = guikit::tools::ComputeUsbImageTotalBytes(spec);
    keel::Array<keel::u8> img;
    img.resize(keel::as<keel::usize>(totalBytes), keel::u8{0u});
    keel::bare::RamBlockDevice disk;
    Check(disk.init(keel::MutByteRef(img.data(), img.size()), 512u).is_ok(), "RAM disk init (fw)");
    Check(guikit::tools::BuildBootableUsbImage(disk, spec).is_ok(), "BuildBootableUsbImage with firmware dir");

    auto ptRes = keel::bare::parse_partitions(disk);
    Check(ptRes.is_ok() && ptRes.value().count == 2u, "parse GPT for fw image");
    if (ptRes.is_ok() && ptRes.value().count == 2u) {
        keel::bare::PartitionBlockDevice dataPart;
        Check(dataPart.init(disk, ptRes.value().entries[1].first_lba, ptRes.value().entries[1].block_count).is_ok(), "KEEL_LIVE slice init (fw)");
        auto exfatRes = keel::bare::ExfatFilesystem::mount(dataPart);
        Check(exfatRes.is_ok(), "exFAT KEEL_LIVE mounts (fw)");
        if (exfatRes.is_ok()) {
            const auto gucBack = ReadWholeFsFile(*exfatRes.value(), "/firmware/i915/adlp_guc_70.bin");
            Check(BytesEqual(keel::ByteRef(gucBack.data(), gucBack.size()), keel::ByteRef(gucData.data(), gucData.size())),
                  "guc firmware byte-exact match on KEEL_LIVE");
            const auto csfBack = ReadWholeFsFile(*exfatRes.value(), "/firmware/arm/mali/arch10.8/mali_csffw.bin");
            Check(BytesEqual(keel::ByteRef(csfBack.data(), csfBack.size()), keel::ByteRef(csfData.data(), csfData.size())),
                  "mali csf firmware byte-exact match on KEEL_LIVE");
            const auto extraBack = ReadWholeFsFile(*exfatRes.value(), "/firmware/custom/extra.bin");
            Check(BytesEqual(keel::ByteRef(extraBack.data(), extraBack.size()), keel::ByteRef(extraData.data(), extraData.size())),
                  "extraDataFiles byte-exact match on KEEL_LIVE");
        }
    }
    keel::discard(keel::fs_remove_all(fwRoot.as_ref()));
}

} // namespace

int main() { // keel-lint: ignore
    TestProtectiveUefiX86_64();
    TestHybridMbrRpiAArch64();
    TestFirmwarePopulationOnKeelLive();
    if (g_failures == 0) {
        keel::println("test_mkusb: PASSED");
        return 0;
    }
    keel::eprintln("test_mkusb: {} FAILED", g_failures);
    return 1;
}
