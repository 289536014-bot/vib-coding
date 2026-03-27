#include "recovery_engine.h"

#include <cstring>

namespace recovery {

namespace {

bool HasPrefix(const std::vector<uint8_t>& data, uint64_t off, const std::vector<uint8_t>& sig) {
    if (off + sig.size() > data.size()) return false;
    for (size_t i = 0; i < sig.size(); ++i) {
        if (data[off + i] != sig[i]) return false;
    }
    return true;
}

}  // namespace

std::optional<FAT32BootSector> ParseFAT32BootSector(const std::vector<uint8_t>& sector) {
    if (sector.size() < 512) return std::nullopt;
    FAT32BootSector bs{};
    std::memcpy(&bs, sector.data(), sizeof(FAT32BootSector));
    if (bs.bytes_per_sector == 0 || bs.sectors_per_cluster == 0 || bs.fat_size32 == 0) {
        return std::nullopt;
    }
    return bs;
}

std::optional<NTFSBootSector> ParseNTFSBootSector(const std::vector<uint8_t>& sector) {
    if (sector.size() < 512) return std::nullopt;
    NTFSBootSector bs{};
    std::memcpy(&bs, sector.data(), sizeof(NTFSBootSector));
    if (std::strncmp(bs.oem_id, "NTFS    ", 8) != 0) return std::nullopt;
    return bs;
}

std::optional<Ext4Superblock> ParseExt4Superblock(const std::vector<uint8_t>& bytes) {
    if (bytes.size() < sizeof(Ext4Superblock)) return std::nullopt;
    Ext4Superblock sb{};
    std::memcpy(&sb, bytes.data(), sizeof(Ext4Superblock));
    if (sb.magic != 0xEF53) return std::nullopt;
    return sb;
}

std::vector<PartitionInfo> ParseMBR(const std::vector<uint8_t>& sector) {
    std::vector<PartitionInfo> out;
    if (sector.size() < 512) return out;
    if (sector[510] != 0x55 || sector[511] != 0xAA) return out;

    for (int i = 0; i < 4; ++i) {
        MBRPartitionEntry e{};
        const size_t off = 446 + i * 16;
        std::memcpy(&e, sector.data() + off, sizeof(e));
        if (e.partition_type == 0 || e.sectors == 0) continue;
        out.push_back(PartitionInfo{
            .type = e.partition_type,
            .first_lba = e.first_lba,
            .sector_count = e.sectors,
        });
    }
    return out;
}

RecoveryEngine::RecoveryEngine(DiskReader* reader) : reader_(reader) {}

uint16_t RecoveryEngine::ReadLe16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

std::vector<PartitionInfo> RecoveryEngine::DetectPartitions() {
    std::vector<uint8_t> mbr;
    if (!reader_->ReadSector(0, &mbr)) return {};
    return ParseMBR(mbr);
}

std::optional<std::string> RecoveryEngine::DetectFilesystem(uint64_t partition_lba) {
    std::vector<uint8_t> vbr;
    if (!reader_->ReadSector(partition_lba, &vbr)) return std::nullopt;

    if (vbr.size() >= 11 && std::memcmp(vbr.data() + 3, "NTFS    ", 8) == 0) {
        return "NTFS";
    }

    if (vbr.size() >= 90) {
        if (std::memcmp(vbr.data() + 82, "FAT32", 5) == 0 || std::memcmp(vbr.data() + 54, "FAT32", 5) == 0) {
            return "FAT32";
        }
    }

    // ext4 superblock is at offset 1024 bytes from filesystem start.
    std::vector<uint8_t> ext4_sb;
    const uint64_t partition_offset = partition_lba * reader_->SectorSize();
    if (!reader_->ReadBytes(partition_offset + 1024, 1024, &ext4_sb)) return std::nullopt;
    if (ext4_sb.size() >= 0x3A + 2 && ReadLe16(ext4_sb.data() + 0x38) == 0xEF53) {
        return "ext4";
    }

    return std::nullopt;
}

std::vector<FileHit> RecoveryEngine::CarveKnownTypes(uint64_t start_offset, uint64_t end_offset) {
    std::vector<FileHit> hits;
    if (end_offset <= start_offset) return hits;

    constexpr uint64_t kChunk = 4 * 1024 * 1024;
    uint64_t offset = start_offset;
    while (offset < end_offset) {
        const uint64_t to_read = std::min(kChunk, end_offset - offset);
        std::vector<uint8_t> buf;
        if (!reader_->ReadBytes(offset, to_read, &buf)) break;

        for (uint64_t i = 0; i + 16 < buf.size(); ++i) {
            if (HasPrefix(buf, i, {0xFF, 0xD8, 0xFF})) {
                hits.push_back(FileHit{"jpg", offset + i, 0});
            } else if (HasPrefix(buf, i, {0x89, 0x50, 0x4E, 0x47})) {
                hits.push_back(FileHit{"png", offset + i, 0});
            } else if (HasPrefix(buf, i, {0x50, 0x4B, 0x03, 0x04})) {
                hits.push_back(FileHit{"zip/docx/xlsx", offset + i, 0});
            } else if (HasPrefix(buf, i, {0x25, 0x50, 0x44, 0x46})) {
                hits.push_back(FileHit{"pdf", offset + i, 0});
            }
        }
        offset += to_read;
    }
    return hits;
}

}  // namespace recovery
