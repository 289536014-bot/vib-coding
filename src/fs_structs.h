#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace recovery {

#pragma pack(push, 1)
struct MBRPartitionEntry {
    uint8_t boot_indicator;
    uint8_t start_chs[3];
    uint8_t partition_type;
    uint8_t end_chs[3];
    uint32_t first_lba;
    uint32_t sectors;
};

struct FAT32BootSector {
    uint8_t jmp_boot[3];
    char oem_name[8];
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sector_count;
    uint8_t num_fats;
    uint16_t root_entry_count;
    uint16_t total_sectors16;
    uint8_t media;
    uint16_t fat_size16;
    uint16_t sectors_per_track;
    uint16_t num_heads;
    uint32_t hidden_sectors;
    uint32_t total_sectors32;
    uint32_t fat_size32;
    uint16_t ext_flags;
    uint16_t fs_version;
    uint32_t root_cluster;
};

struct NTFSBootSector {
    uint8_t jmp_boot[3];
    char oem_id[8];
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved;
    uint8_t zeros1[7];
    uint8_t media_descriptor;
    uint16_t zeros2;
    uint16_t sectors_per_track;
    uint16_t num_heads;
    uint32_t hidden_sectors;
    uint32_t unused1;
    uint32_t unused2;
    uint64_t total_sectors;
    uint64_t mft_lcn;
    uint64_t mft_mirror_lcn;
    int8_t clusters_per_file_record;
    uint8_t reserved0[3];
    int8_t clusters_per_index_buffer;
};

struct Ext4Superblock {
    uint32_t inodes_count;
    uint32_t blocks_count_lo;
    uint32_t r_blocks_count_lo;
    uint32_t free_blocks_count_lo;
    uint32_t free_inodes_count;
    uint32_t first_data_block;
    uint32_t log_block_size;
    uint32_t log_cluster_size;
    uint32_t blocks_per_group;
    uint32_t clusters_per_group;
    uint32_t inodes_per_group;
    uint32_t mtime;
    uint32_t wtime;
    uint16_t mnt_count;
    uint16_t max_mnt_count;
    uint16_t magic;
};
#pragma pack(pop)

struct PartitionInfo {
    uint8_t type{};
    uint64_t first_lba{};
    uint64_t sector_count{};
};

struct FileHit {
    std::string type;
    uint64_t offset;
    uint64_t estimated_size;
};

std::optional<FAT32BootSector> ParseFAT32BootSector(const std::vector<uint8_t>& sector);
std::optional<NTFSBootSector> ParseNTFSBootSector(const std::vector<uint8_t>& sector);
std::optional<Ext4Superblock> ParseExt4Superblock(const std::vector<uint8_t>& bytes);
std::vector<PartitionInfo> ParseMBR(const std::vector<uint8_t>& sector);

}  // namespace recovery
