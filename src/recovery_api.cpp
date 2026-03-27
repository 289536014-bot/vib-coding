#include "recovery_api.h"

#include <algorithm>
#include <string>

#include "disk_reader.h"
#include "recovery_engine.h"

namespace {

void ReportProgress(RecoveryProgressCallback cb, void* user_data, uint32_t percent, const char* stage) {
    if (cb) cb(percent, stage, user_data);
}

}  // namespace

int recover_files(const RecoveryOptions* options,
                  RecoveryProgressCallback progress_cb,
                  RecoveryFileCallback file_cb,
                  void* user_data) {
    if (!options || !options->image_path) {
        return -1;
    }

    recovery::DiskReader reader(options->image_path);
    if (!reader.Open()) {
        return -2;
    }

    recovery::RecoveryEngine engine(&reader);
    ReportProgress(progress_cb, user_data, 5, "Opening image");

    auto partitions = engine.DetectPartitions();
    ReportProgress(progress_cb, user_data, 20, "Detecting partitions");

    for (const auto& p : partitions) {
        (void)engine.DetectFilesystem(p.first_lba);
    }
    ReportProgress(progress_cb, user_data, 40, "Detecting filesystems");

    const uint64_t image_size = reader.GetFileSize();
    const uint64_t start = std::min(options->start_offset, image_size);
    const uint64_t end = options->end_offset == 0 ? image_size : std::min(options->end_offset, image_size);

    auto hits = engine.CarveKnownTypes(start, end);
    ReportProgress(progress_cb, user_data, 90, "Carving signatures");

    if (file_cb) {
        for (const auto& hit : hits) {
            file_cb(hit.type.c_str(), hit.offset, hit.estimated_size, user_data);
        }
    }

    ReportProgress(progress_cb, user_data, 100, "Completed");
    return 0;
}
