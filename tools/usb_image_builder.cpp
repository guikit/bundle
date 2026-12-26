#include "usb_image_builder.hpp"

#include "keel/bare/crc32.h"
#include "keel/bare/exfat.h"
#include "keel/bare/fat32.h"
#include "keel/bare/partition.h"
#include "keel/fs.h"
#include "keel/memory.h"
#include "keel/static_array.h"

namespace guikit::tools {

namespace {

constexpr keel::u32 kSectorSize = 512u;
constexpr keel::u64 kAlignLbas = 2048u; // 1 MiB alignment
constexpr keel::u32 kGptNumEntries = 128u;
constexpr keel::u32 kGptEntrySize = 128u;
constexpr keel::u64 kGptTableBytes = keel::as<keel::u64>(kGptNumEntries) * keel::as<keel::u64>(kGptEntrySize);
constexpr keel::u64 kGptTableBlocks = kGptTableBytes / kSectorSize; // 32 sectors

constexpr keel::StaticArray<keel::u8, 16> kDiskGuid = {
    0x47u, 0x55u, 0x49u, 0x4Bu, 0x49u, 0x54u, 0x55u, 0x53u,
    0x42u, 0x44u, 0x49u, 0x53u, 0x4Bu, 0x30u, 0x30u, 0x31u,
};
constexpr keel::StaticArray<keel::u8, 16> kEspUniqueGuid = {
    0x47u, 0x55u, 0x49u, 0x4Bu, 0x49u, 0x54u, 0x45u, 0x53u,
    0x50u, 0x01u, 0x22u, 0x33u, 0x44u, 0x55u, 0x66u, 0x77u,
};
constexpr keel::StaticArray<keel::u8, 16> kLiveUniqueGuid = {
    0x4Bu, 0x45u, 0x45u, 0x4Cu, 0x4Cu, 0x49u, 0x56u, 0x45u,
    0xB1u, 0x22u, 0x33u, 0x44u, 0x55u, 0x66u, 0x77u, 0x88u,
};

inline void WriteLe32(keel::u8* p, keel::u32 v) noexcept {
    p[0] = keel::as<keel::u8>(v & 0xFFu);
    p[1] = keel::as<keel::u8>((v >> 8u) & 0xFFu);
    p[2] = keel::as<keel::u8>((v >> 16u) & 0xFFu);
    p[3] = keel::as<keel::u8>((v >> 24u) & 0xFFu);
}

inline void WriteLe64(keel::u8* p, keel::u64 v) noexcept {
    WriteLe32(p, keel::as<keel::u32>(v & 0xFFFFFFFFULL));
    WriteLe32(p + 4u, keel::as<keel::u32>(v >> 32u));
}

inline void EncodeUtf16LeGptName(keel::StringRef name, keel::u8* dst, keel::usize maxUnits) noexcept {
    keel::mem_zero(dst, maxUnits * 2u);
    const keel::usize n = (name.size() < maxUnits) ? name.size() : maxUnits;
    for (keel::usize i = 0u; i < n; ++i) {
        dst[i * 2u] = keel::as<keel::u8>(name[i]);
        dst[i * 2u + 1u] = 0u;
    }
}

[[nodiscard]] keel::ByteRef StringToBytes(keel::StringRef text, keel::Array<keel::u8>& scratch) noexcept {
    scratch.resize(text.size());
    if (!text.empty()) {
        keel::mem_copy(scratch.data(), text.data(), text.size());
    }
    return keel::ByteRef(scratch.data(), scratch.size());
}

[[nodiscard]] keel::Error WriteWholeFsFile(
    keel::bare::Filesystem& fs,
    keel::StringRef path,
    keel::ByteRef data
) noexcept {
    keel::bare::FsNodeInfo info{};
    const keel::bare::FsOpenFlags flags{.write = true, .create = true, .truncate = true};
    auto hRes = fs.open_file(path, flags, info);
    if (hRes.is_err()) return hRes.error();
    const keel::i64 handle = hRes.value();
    keel::u64 off = 0u;
    while (off < data.size()) {
        const keel::usize chunk = keel::min<keel::usize>(data.size() - keel::as<keel::usize>(off), 65536u);
        auto wRes = fs.pwrite_file(handle, off, keel::ByteRef(data.data() + off, chunk));
        if (wRes.is_err()) {
            keel::discard(fs.close_file(handle));
            return wRes.error();
        }
        if (wRes.value() == 0u) {
            keel::discard(fs.close_file(handle));
            return keel::Error{keel::ErrorCode::IoError, 0};
        }
        off += wRes.value();
    }
    return fs.close_file(handle);
}

[[nodiscard]] keel::Error WriteWholeFsText(
    keel::bare::Filesystem& fs,
    keel::StringRef path,
    keel::StringRef text
) noexcept {
    keel::Array<keel::u8> tmp;
    return WriteWholeFsFile(fs, path, StringToBytes(text, tmp));
}

[[nodiscard]] keel::Error EnsureFsParentDirs(
    keel::bare::Filesystem& fs,
    keel::StringRef path
) noexcept {
    keel::usize pos = 1u;
    while (pos < path.size()) {
        const keel::usize slash = path.find('/', pos);
        if (slash == keel::kInvalidIndex) break;
        const keel::StringRef dir = path.substr(0u, slash);
        if (!dir.empty() && fs.stat(dir).is_err()) {
            const keel::Error err = fs.create_dir(dir);
            if (err.is_err()) return err;
        }
        pos = slash + 1u;
    }
    return keel::Error::ok();
}

[[nodiscard]] keel::String NormalizeRelPath(keel::StringRef rootDir, keel::StringRef fullPath) {
    keel::String normRoot = keel::String::from(rootDir);
    for (keel::usize i = 0u; i < normRoot.size(); ++i) {
        if (normRoot[i] == '\\') normRoot[i] = '/';
    }
    while (normRoot.size() > 1u && normRoot.back() == '/') normRoot.pop_back();

    keel::String normFull = keel::String::from(fullPath);
    for (keel::usize i = 0u; i < normFull.size(); ++i) {
        if (normFull[i] == '\\') normFull[i] = '/';
    }

    keel::StringRef rel = normFull.as_ref();
    if (rel.starts_with(normRoot.as_ref())) {
        rel.remove_prefix(normRoot.size());
        while (!rel.empty() && rel.front() == '/') rel.remove_prefix(1u);
    }
    return keel::String::from(rel);
}

} // namespace

keel::Error HostFileBlockDevice::create(keel::StringRef path, keel::u64 totalBytes, keel::u32 blockSize) noexcept {
    if (blockSize < 512u || (blockSize % 512u) != 0u || totalBytes < blockSize || (totalBytes % blockSize) != 0u) {
        return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    }
    auto fRes = keel::File::open(path, keel::FileMode::Write);
    if (fRes.is_err()) return fRes.error();
    keel::discard(fRes.value().close());

    auto rwRes = keel::File::open(path, keel::FileMode::ReadWrite);
    if (rwRes.is_err()) return rwRes.error();
    m_file = keel::move(rwRes.value());
    const keel::Error rErr = m_file.resize(totalBytes);
    if (rErr.is_err()) {
        keel::discard(m_file.close());
        return rErr;
    }
    m_blockSize = blockSize;
    m_blockCount = totalBytes / blockSize;
    return keel::Error::ok();
}

keel::Error HostFileBlockDevice::openExisting(keel::StringRef path, keel::u32 blockSize) noexcept {
    if (blockSize < 512u || (blockSize % 512u) != 0u) {
        return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    }
    auto rwRes = keel::File::open(path, keel::FileMode::ReadWrite);
    if (rwRes.is_err()) return rwRes.error();
    auto szRes = rwRes.value().size();
    if (szRes.is_err() || szRes.value() <= 0) {
        keel::discard(rwRes.value().close());
        return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    }
    m_file = keel::move(rwRes.value());
    m_blockSize = blockSize;
    m_blockCount = keel::as<keel::u64>(szRes.value()) / blockSize;
    return keel::Error::ok();
}

keel::Error HostFileBlockDevice::close() noexcept {
    m_blockCount = 0u;
    if (!m_file.is_open()) return keel::Error::ok();
    return m_file.close();
}

keel::Error HostFileBlockDevice::read_blocks(keel::u64 lba, keel::MutByteRef dst) noexcept {
    if (!m_file.is_open()) return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    if (dst.empty()) return keel::Error::ok();
    if ((dst.size() % m_blockSize) != 0u) return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    const keel::u64 count = keel::as<keel::u64>(dst.size() / m_blockSize);
    if (lba >= m_blockCount || count > m_blockCount - lba) {
        return keel::Error{keel::ErrorCode::OutOfRange, 0};
    }
    const keel::u64 baseOff = lba * m_blockSize;
    keel::usize done = 0u;
    while (done < dst.size()) {
        auto rRes = m_file.pread(baseOff + done, keel::MutByteRef(dst.data() + done, dst.size() - done));
        if (rRes.is_err()) return rRes.error();
        if (rRes.value() == 0u) return keel::Error{keel::ErrorCode::EndOfFile, 0};
        done += rRes.value();
    }
    return keel::Error::ok();
}

keel::Error HostFileBlockDevice::write_blocks(keel::u64 lba, keel::ByteRef src) noexcept {
    if (!m_file.is_open()) return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    if (src.empty()) return keel::Error::ok();
    if ((src.size() % m_blockSize) != 0u) return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    const keel::u64 count = keel::as<keel::u64>(src.size() / m_blockSize);
    if (lba >= m_blockCount || count > m_blockCount - lba) {
        return keel::Error{keel::ErrorCode::OutOfRange, 0};
    }
    const keel::u64 baseOff = lba * m_blockSize;
    keel::usize done = 0u;
    while (done < src.size()) {
        auto wRes = m_file.pwrite(baseOff + done, keel::ByteRef(src.data() + done, src.size() - done));
        if (wRes.is_err()) return wRes.error();
        if (wRes.value() == 0u) return keel::Error{keel::ErrorCode::IoError, 0};
        done += wRes.value();
    }
    return keel::Error::ok();
}

keel::Error HostFileBlockDevice::flush() noexcept {
    if (!m_file.is_open()) return keel::Error::ok();
    return m_file.flush();
}

keel::u64 ComputeUsbImageTotalBytes(const UsbImageSpec& spec) noexcept {
    // Strict UEFI FAT32 requires >= 65,525 clusters; 40 MiB at 1 sector/cluster yields ~80,000 clusters.
    const keel::u64 espMiB = keel::max<keel::u64>(40u, spec.espSizeMiB);
    const keel::u64 dataMiB = keel::max<keel::u64>(12u, spec.dataSizeMiB);
    // 1 MiB lead-in + ESP + DATA + 1 MiB backup GPT tail
    return (1u + espMiB + dataMiB + 1u) * (1024ULL * 1024ULL);
}

keel::Error BuildBootableUsbImage(keel::bare::BlockDevice& disk, const UsbImageSpec& spec) noexcept {
    const keel::u32 bs = disk.block_size();
    const keel::u64 totalBlocks = disk.block_count();
    if (bs != kSectorSize) {
        return keel::Error{keel::ErrorCode::InvalidArgument, 0};
    }

    const keel::u64 espBlocks = keel::max<keel::u64>(40u, spec.espSizeMiB) * 2048ULL;
    const keel::u64 minDataBlocks = 8192ULL; // >= 4 MiB for exFAT
    const keel::u64 backupHdrLba = totalBlocks - 1u;
    const keel::u64 backupTableLba = backupHdrLba - kGptTableBlocks;
    const keel::u64 lastUsableLba = backupTableLba - 1u;

    const keel::u64 espFirst = kAlignLbas;
    const keel::u64 espLast = espFirst + espBlocks - 1u;
    const keel::u64 dataFirst = espLast + 1u; // Already 2048-LBA aligned
    if (totalBlocks < dataFirst + minDataBlocks + kGptTableBlocks + 2u || dataFirst > lastUsableLba) {
        return keel::Error{keel::ErrorCode::OutOfRange, 0};
    }
    const keel::u64 dataLast = lastUsableLba;
    const keel::u64 dataBlocks = (dataLast - dataFirst) + 1u;

    // 1. Write LBA 0 (Canonical Protective MBR or Hybrid MBR for Raspberry Pi 4/5 BootROM)
    keel::StaticArray<keel::u8, kSectorSize> sector{};
    if (spec.hybridMbrForRpi) {
        // Slot 0: FAT32 LBA (0x0C), active bootable (0x80), pointing at Partition 1 (ESP)
        keel::u8* p0 = sector.data() + 446u;
        p0[0] = 0x80u;
        p0[1] = 0xFEu; p0[2] = 0xFFu; p0[3] = 0xFFu;
        p0[4] = 0x0Cu;
        p0[5] = 0xFEu; p0[6] = 0xFFu; p0[7] = 0xFFu;
        WriteLe32(p0 + 8u, keel::as<keel::u32>(espFirst));
        WriteLe32(p0 + 12u, keel::as<keel::u32>(espBlocks));

        // Slot 1: Protective GPT entry covering LBA 1..espFirst-1 (Primary GPT header + entries)
        keel::u8* p1 = sector.data() + 446u + 16u;
        p1[0] = 0x00u;
        p1[1] = 0x00u; p1[2] = 0x02u; p1[3] = 0x00u;
        p1[4] = 0xEEu;
        p1[5] = 0xFEu; p1[6] = 0xFFu; p1[7] = 0xFFu;
        WriteLe32(p1 + 8u, 1u);
        WriteLe32(p1 + 12u, keel::as<keel::u32>(espFirst - 1u));
    } else {
        // Canonical UEFI Protective MBR covering [1 .. totalBlocks-1]
        keel::u8* pmbr = sector.data() + 446u;
        pmbr[1] = 0x00u; pmbr[2] = 0x02u; pmbr[3] = 0x00u;
        pmbr[4] = 0xEEu;
        pmbr[5] = 0xFFu; pmbr[6] = 0xFFu; pmbr[7] = 0xFFu;
        WriteLe32(pmbr + 8u, 1u);
        const keel::u64 mbrSectors = (totalBlocks - 1u > 0xFFFFFFFFULL) ? 0xFFFFFFFFULL : (totalBlocks - 1u);
        WriteLe32(pmbr + 12u, keel::as<keel::u32>(mbrSectors));
    }
    sector[510] = 0x55u;
    sector[511] = 0xAAu;
    keel::Error err = disk.write_blocks(0u, keel::ByteRef(sector.data(), sector.size()));
    if (err.is_err()) return err;

    // 2. Build 128-entry GPT partition array (Partition 0 = EFI SYSTEM, Partition 1 = KEEL_LIVE)
    keel::Array<keel::u8> table;
    table.resize(keel::as<keel::usize>(kGptTableBytes), keel::u8{0u});
    {
        keel::u8* e0 = table.data();
        keel::mem_copy(e0 + 0u, keel::bare::kGptEfiSystemTypeGuid.data(), 16u);
        keel::mem_copy(e0 + 16u, kEspUniqueGuid.data(), 16u);
        WriteLe64(e0 + 32u, espFirst);
        WriteLe64(e0 + 40u, espLast);
        EncodeUtf16LeGptName("EFI SYSTEM", e0 + 56u, 36u);

        keel::u8* e1 = table.data() + kGptEntrySize;
        keel::mem_copy(e1 + 0u, keel::bare::kGptBasicDataTypeGuid.data(), 16u);
        keel::mem_copy(e1 + 16u, kLiveUniqueGuid.data(), 16u);
        WriteLe64(e1 + 32u, dataFirst);
        WriteLe64(e1 + 40u, dataLast);
        EncodeUtf16LeGptName("KEEL_LIVE", e1 + 56u, 36u);
    }
    const keel::u32 entriesCrc = keel::bare::crc32_ieee(keel::ByteRef(table.data(), table.size()));

    err = disk.write_blocks(2u, keel::ByteRef(table.data(), table.size()));
    if (err.is_err()) return err;
    err = disk.write_blocks(backupTableLba, keel::ByteRef(table.data(), table.size()));
    if (err.is_err()) return err;

    // 3. Write Primary & Backup GPT Headers
    const keel::u64 firstUsableLba = 2u + kGptTableBlocks;
    auto writeGptHeader = [&](keel::u64 myLba, keel::u64 altLba, keel::u64 tblLba) noexcept -> keel::Error {
        keel::mem_zero(sector.data(), sector.size());
        keel::mem_copy(sector.data(), "EFI PART", 8u);
        WriteLe32(sector.data() + 8u, 0x00010000u);
        WriteLe32(sector.data() + 12u, 92u);
        WriteLe32(sector.data() + 16u, 0u);
        WriteLe32(sector.data() + 20u, 0u);
        WriteLe64(sector.data() + 24u, myLba);
        WriteLe64(sector.data() + 32u, altLba);
        WriteLe64(sector.data() + 40u, firstUsableLba);
        WriteLe64(sector.data() + 48u, lastUsableLba);
        keel::mem_copy(sector.data() + 56u, kDiskGuid.data(), 16u);
        WriteLe64(sector.data() + 72u, tblLba);
        WriteLe32(sector.data() + 80u, kGptNumEntries);
        WriteLe32(sector.data() + 84u, kGptEntrySize);
        WriteLe32(sector.data() + 88u, entriesCrc);
        const keel::u32 hdrCrc = keel::bare::crc32_ieee(keel::ByteRef(sector.data(), 92u));
        WriteLe32(sector.data() + 16u, hdrCrc);
        return disk.write_blocks(myLba, keel::ByteRef(sector.data(), sector.size()));
    };

    err = writeGptHeader(1u, backupHdrLba, 2u);
    if (err.is_err()) return err;
    err = writeGptHeader(backupHdrLba, 1u, backupTableLba);
    if (err.is_err()) return err;

    // 4. Format & Populate Partition 1 (FAT32 ESP)
    keel::bare::PartitionBlockDevice espPart;
    err = espPart.init(disk, espFirst, espBlocks);
    if (err.is_err()) return err;
    err = keel::bare::Fat32Filesystem::mkfs(espPart, spec.espVolumeLabel.empty() ? "GUIKITEFI" : spec.espVolumeLabel);
    if (err.is_err()) return err;
    auto fatRes = keel::bare::Fat32Filesystem::mount(espPart);
    if (fatRes.is_err()) return fatRes.error();
    auto& fat = *fatRes.value();

    if (spec.arch == UsbBootArch::X86_64) {
        err = fat.create_dir("/EFI");
        if (err.is_err()) return err;
        err = fat.create_dir("/EFI/BOOT");
        if (err.is_err()) return err;
        if (!spec.bootPayload.empty()) {
            err = WriteWholeFsFile(fat, "/EFI/BOOT/BOOTX64.EFI", spec.bootPayload);
            if (err.is_err()) return err;
        }
    } else if (spec.arch == UsbBootArch::AArch64) {
        if (!spec.bootPayload.empty()) {
            err = WriteWholeFsFile(fat, "/kernel8.img", spec.bootPayload);
            if (err.is_err()) return err;
        }
        err = WriteWholeFsText(
            fat,
            "/config.txt",
            "arm_64bit=1\nkernel=kernel8.img\ndisable_overscan=1\nframebuffer_depth=32\n"
        );
        if (err.is_err()) return err;
        if (!spec.extraEfiArm64Payload.empty()) {
            err = fat.create_dir("/EFI");
            if (err.is_err()) return err;
            err = fat.create_dir("/EFI/BOOT");
            if (err.is_err()) return err;
            err = WriteWholeFsFile(fat, "/EFI/BOOT/BOOTAA64.EFI", spec.extraEfiArm64Payload);
            if (err.is_err()) return err;
        }
    } else if (spec.arch == UsbBootArch::RiscV64) {
        if (!spec.bootPayload.empty()) {
            err = WriteWholeFsFile(fat, "/kernel.img", spec.bootPayload);
            if (err.is_err()) return err;
        }
    } else {
        if (!spec.bootPayload.empty()) {
            err = WriteWholeFsFile(fat, "/kernel.elf", spec.bootPayload);
            if (err.is_err()) return err;
        }
    }

    if (!spec.videoCmdline.empty()) {
        // Raspberry Pi 4/5 BootROM reads /cmdline.txt into FDT /chosen/bootargs.
        err = WriteWholeFsText(fat, "/cmdline.txt", spec.videoCmdline);
        if (err.is_err()) return err;

        // UEFI Shell / startup script forwards video arguments via LoadedImage->LoadOptions.
        if (spec.arch == UsbBootArch::X86_64) {
            keel::FixedString<256> nsh;
            nsh.assign("\\EFI\\BOOT\\BOOTX64.EFI ");
            nsh.append(spec.videoCmdline);
            nsh.push_back('\n');
            err = WriteWholeFsText(fat, "/startup.nsh", nsh.as_ref());
            if (err.is_err()) return err;
        } else if (spec.arch == UsbBootArch::AArch64 && !spec.extraEfiArm64Payload.empty()) {
            keel::FixedString<256> nsh;
            nsh.assign("\\EFI\\BOOT\\BOOTAA64.EFI ");
            nsh.append(spec.videoCmdline);
            nsh.push_back('\n');
            err = WriteWholeFsText(fat, "/startup.nsh", nsh.as_ref());
            if (err.is_err()) return err;
        }
    }
    err = WriteWholeFsText(
        fat,
        "/README.TXT",
        "GuiKit Bare-Metal Bootable USB Image\nPartition 1: EFI SYSTEM (FAT32)\nPartition 2: KEEL_LIVE (exFAT, mounted at /data)\n"
    );
    if (err.is_err()) return err;
    err = fat.sync();
    if (err.is_err()) return err;

    // 5. Format & Populate Partition 2 (exFAT KEEL_LIVE -> auto-mounted at /data)
    keel::bare::PartitionBlockDevice dataPart;
    err = dataPart.init(disk, dataFirst, dataBlocks);
    if (err.is_err()) return err;
    err = keel::bare::ExfatFilesystem::mkfs(dataPart, spec.dataVolumeLabel.empty() ? "KEELLIVE" : spec.dataVolumeLabel, 8u);
    if (err.is_err()) return err;
    auto exfatRes = keel::bare::ExfatFilesystem::mount(dataPart);
    if (exfatRes.is_err()) return exfatRes.error();
    auto& exfat = *exfatRes.value();

    err = exfat.create_dir("/ftp");
    if (err.is_err()) return err;
    err = exfat.create_dir("/firmware");
    if (err.is_err()) return err;
    for (keel::usize i = 0u; i < spec.extraDataFiles.size(); ++i) {
        const auto& item = spec.extraDataFiles[i];
        if (item.destPath.empty()) continue;
        keel::String dst = keel::String::from(item.destPath.as_ref());
        if (dst[0] != '/') {
            keel::String prefixed = keel::String::from("/");
            prefixed.append(dst.as_ref());
            dst = keel::move(prefixed);
        }
        err = EnsureFsParentDirs(exfat, dst.as_ref());
        if (err.is_err()) return err;
        err = WriteWholeFsFile(exfat, dst.as_ref(), keel::ByteRef(item.bytes.data(), item.bytes.size()));
        if (err.is_err()) return err;
    }
    if (!spec.firmwareSourceDir.empty()) {
        if (!keel::fs_is_dir(spec.firmwareSourceDir)) {
            return keel::Error{keel::ErrorCode::NotFound, 0};
        }
        keel::Error copyErr = keel::Error::ok();
        const keel::Error walkErr = keel::fs_walk_dir(
            spec.firmwareSourceDir,
            [&](const keel::DirEntry& entry) -> bool {
                if (!entry.is_file) return true;
                const keel::String rel = NormalizeRelPath(spec.firmwareSourceDir, entry.full_path);
                if (rel.empty()) return true;
                auto bytesRes = keel::fs_read_file(entry.full_path);
                if (bytesRes.is_err()) {
                    copyErr = bytesRes.error();
                    return false;
                }
                keel::String dst = keel::String::from("/firmware/");
                dst.append(rel.as_ref());
                copyErr = EnsureFsParentDirs(exfat, dst.as_ref());
                if (copyErr.is_err()) return false;
                copyErr = WriteWholeFsFile(
                    exfat,
                    dst.as_ref(),
                    keel::ByteRef(bytesRes.value().data(), bytesRes.value().size())
                );
                return copyErr.is_ok();
            }
        );
        if (walkErr.is_err()) return walkErr;
        if (copyErr.is_err()) return copyErr;
    }
    err = WriteWholeFsText(
        exfat,
        "/welcome.txt",
        "Hello from guikit_mkusb + keel::bare (GPT KEEL_LIVE exFAT)!\n"
    );
    if (err.is_err()) return err;
    err = exfat.sync();
    if (err.is_err()) return err;

    return disk.flush();
}

} // namespace guikit::tools
