#pragma once

#include <cstdint>
#include <string>

#include "file_info.h"

struct ChunkResult {
    bool success = false;
    std::string message;
    std::string upload_id;
    std::uint32_t uploaded_chunks = 0;
    std::uint32_t total_chunks = 0;
    FileInfo file_info;
};
