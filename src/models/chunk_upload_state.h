#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct ChunkUploadState {
    std::string upload_id;
    std::uint64_t user_id = 0;
    std::string filename;
    std::string md5;
    std::uint64_t file_size = 0;
    std::uint32_t total_chunks = 0;
    std::vector<std::string> chunks;
};
