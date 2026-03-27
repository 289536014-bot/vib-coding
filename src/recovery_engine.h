#pragma once

#include <optional>
#include <string>
#include <vector>

#include "disk_reader.h"
#include "fs_structs.h"

namespace recovery {

class RecoveryEngine {
public:
    explicit RecoveryEngine(DiskReader* reader);

    std::vector<PartitionInfo> DetectPartitions();
    std::optional<std::string> DetectFilesystem(uint64_t partition_lba);
    std::vector<FileHit> CarveKnownTypes(uint64_t start_offset, uint64_t end_offset);

private:
    static uint16_t ReadLe16(const uint8_t* p);
    DiskReader* reader_;
};

}  // namespace recovery
