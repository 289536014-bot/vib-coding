#include "disk_reader.h"

namespace recovery {

DiskReader::DiskReader(std::string path, uint32_t sector_size)
    : path_(std::move(path)), sector_size_(sector_size) {}

bool DiskReader::Open() {
    in_.open(path_, std::ios::binary);
    return in_.good();
}

bool DiskReader::IsOpen() const { return in_.is_open(); }

bool DiskReader::ReadBytes(uint64_t offset, uint64_t length, std::vector<uint8_t>* out) const {
    if (!out || !in_.is_open()) return false;
    out->assign(length, 0);
    in_.clear();
    in_.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
    if (!in_.good()) return false;
    in_.read(reinterpret_cast<char*>(out->data()), static_cast<std::streamsize>(length));
    return static_cast<uint64_t>(in_.gcount()) == length;
}

bool DiskReader::ReadSector(uint64_t lba, std::vector<uint8_t>* out) const {
    return ReadBytes(lba * sector_size_, sector_size_, out);
}

uint64_t DiskReader::GetFileSize() const {
    if (!in_.is_open()) return 0;
    const auto cur = in_.tellg();
    in_.clear();
    in_.seekg(0, std::ios::end);
    const auto end = in_.tellg();
    in_.seekg(cur, std::ios::beg);
    return static_cast<uint64_t>(end);
}

uint32_t DiskReader::SectorSize() const { return sector_size_; }

}  // namespace recovery
