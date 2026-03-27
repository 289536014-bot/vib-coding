#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

namespace recovery {

class DiskReader {
public:
    explicit DiskReader(std::string path, uint32_t sector_size = 512);
    bool Open();
    bool IsOpen() const;

    bool ReadBytes(uint64_t offset, uint64_t length, std::vector<uint8_t>* out) const;
    bool ReadSector(uint64_t lba, std::vector<uint8_t>* out) const;

    uint64_t GetFileSize() const;
    uint32_t SectorSize() const;

private:
    std::string path_;
    uint32_t sector_size_;
    mutable std::ifstream in_;
};

}  // namespace recovery
