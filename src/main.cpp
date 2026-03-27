#include <iomanip>
#include <iostream>
#include <string>

#include "disk_reader.h"
#include "recovery_engine.h"

using namespace recovery;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: disk_recovery <disk-image-path>\n";
        return 1;
    }

    DiskReader reader(argv[1]);
    if (!reader.Open()) {
        std::cerr << "Failed to open disk image: " << argv[1] << "\n";
        return 1;
    }

    RecoveryEngine engine(&reader);

    auto parts = engine.DetectPartitions();
    std::cout << "Detected partitions: " << parts.size() << "\n";
    for (size_t i = 0; i < parts.size(); ++i) {
        std::cout << "  [" << i << "] type=0x" << std::hex << static_cast<int>(parts[i].type) << std::dec
                  << " lba_start=" << parts[i].first_lba << " sectors=" << parts[i].sector_count;

        auto fs = engine.DetectFilesystem(parts[i].first_lba);
        if (fs) std::cout << " fs=" << *fs;
        std::cout << "\n";
    }

    const uint64_t size = reader.GetFileSize();
    auto hits = engine.CarveKnownTypes(0, size);
    std::cout << "Carving hits: " << hits.size() << "\n";
    for (const auto& hit : hits) {
        std::cout << "  " << std::left << std::setw(12) << hit.type << " @ offset " << hit.offset << "\n";
    }

    return 0;
}
