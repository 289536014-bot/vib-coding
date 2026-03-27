#pragma once

#include <cstdint>

#ifdef _WIN32
#define RECOVERY_API __declspec(dllexport)
#else
#define RECOVERY_API
#endif

extern "C" {

using RecoveryProgressCallback = void (*)(uint32_t percent, const char* stage, void* user_data);
using RecoveryFileCallback = void (*)(const char* file_type, uint64_t offset, uint64_t estimated_size, void* user_data);

struct RecoveryOptions {
    const char* image_path;
    uint64_t start_offset;
    uint64_t end_offset;
};

// 返回 0 表示成功，非 0 表示失败。
RECOVERY_API int recover_files(const RecoveryOptions* options,
                               RecoveryProgressCallback progress_cb,
                               RecoveryFileCallback file_cb,
                               void* user_data);

}
