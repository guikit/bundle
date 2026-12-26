#pragma once

#include "keel/array.h"
#include "keel/bare/block_device.h"
#include "keel/core.h"
#include "keel/error.h"
#include "keel/io.h"
#include "keel/ref.h"
#include "keel/string.h"

namespace guikit::tools {

/// Target CPU/boot architecture layout inside a generated raw USB disk image.
enum class UsbBootArch : keel::u8 {
    X86_64 = 0,
    AArch64 = 1,
    RiscV64 = 2,
    LoongArch64 = 3,
};

/// Additional file injected into Partition 2 (`KEEL_LIVE` exFAT, mounted at `/data`).
struct UsbExtraDataFile {
    keel::String destPath{}; ///< Destination path inside KEEL_LIVE (e.g. "/firmware/i915/adlp_guc_70.bin")
    keel::Array<keel::u8> bytes{};
};

/// Declarative specification for creating a bootable GPT (or Hybrid MBR+GPT) USB disk image.
struct UsbImageSpec {
    UsbBootArch arch{UsbBootArch::X86_64};
    /// When true, writes a Hybrid MBR with FAT32 LBA (0x0C, bootable 0x80) in slot 0 for
    /// Raspberry Pi 4/5 BootROM alongside the protective GPT entry and full Primary/Backup GPT.
    bool hybridMbrForRpi{false};
    keel::u32 espSizeMiB{64u};
    keel::u32 dataSizeMiB{64u};
    /// Optional boot payload bytes (e.g. BOOTX64.EFI, kernel8.img, kernel.elf).
    keel::ByteRef bootPayload{};
    /// Optional secondary UEFI ARM64 payload bytes (e.g. BOOTAA64.EFI) for dual-mode AArch64 images.
    keel::ByteRef extraEfiArm64Payload{};
    /// Optional video command-line override written to `/boot_cmdline.txt` (e.g. "video=1920x1080@120").
    keel::StringRef videoCmdline{};
    /// Optional volume label for Partition 1 (FAT32 ESP).
    keel::StringRef espVolumeLabel{"GUIKITEFI"};
    /// Optional volume label for Partition 2 (exFAT KEEL_LIVE data volume).
    keel::StringRef dataVolumeLabel{"KEELLIVE"};
    /// Optional in-memory extra files written into Partition 2 (`KEEL_LIVE`).
    keel::ArrayRef<UsbExtraDataFile> extraDataFiles{};
    /// Optional host directory whose contents are recursively copied into `KEEL_LIVE:/firmware/...`.
    keel::StringRef firmwareSourceDir{};
};

/// File-backed 512-byte sector `keel::bare::BlockDevice` using `keel::File`.
class HostFileBlockDevice final : public keel::bare::BlockDevice {
public:
    HostFileBlockDevice() noexcept = default;

    [[nodiscard]] keel::Error create(keel::StringRef path, keel::u64 totalBytes, keel::u32 blockSize = 512u) noexcept;
    [[nodiscard]] keel::Error openExisting(keel::StringRef path, keel::u32 blockSize = 512u) noexcept;
    [[nodiscard]] keel::Error close() noexcept;

    [[nodiscard]] keel::u32 block_size() const noexcept override { return m_blockSize; }
    [[nodiscard]] keel::u64 block_count() const noexcept override { return m_blockCount; }

    [[nodiscard]] keel::Error read_blocks(keel::u64 lba, keel::MutByteRef dst) noexcept override;
    [[nodiscard]] keel::Error write_blocks(keel::u64 lba, keel::ByteRef src) noexcept override;
    [[nodiscard]] keel::Error flush() noexcept override;

private:
    keel::File m_file{};
    keel::u32 m_blockSize{512u};
    keel::u64 m_blockCount{0u};
};

/// Computes the exact total disk image size in bytes required for `spec`.
[[nodiscard]] keel::u64 ComputeUsbImageTotalBytes(const UsbImageSpec& spec) noexcept;

/// Formats `disk` with:
/// - LBA 0: Canonical Protective MBR (0xEE) or Hybrid MBR (0x0C bootable + 0xEE)
/// - Primary & Backup GPT with IEEE CRC-32 checksums and 1 MiB (2048-LBA) alignment
/// - Partition 1 ("EFI SYSTEM", FAT32): boot payload, optional config.txt / boot_cmdline.txt
/// - Partition 2 ("KEEL_LIVE", exFAT): `/ftp`, `/firmware`, `/welcome.txt`
[[nodiscard]] keel::Error BuildBootableUsbImage(keel::bare::BlockDevice& disk, const UsbImageSpec& spec) noexcept;

} // namespace guikit::tools
