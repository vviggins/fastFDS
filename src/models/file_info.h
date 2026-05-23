#pragma once

#include <cstdint>
#include <string>

struct FileInfo {
    std::uint64_t id = 0;
    std::string filename;
    std::string file_id;
    std::string md5;
    std::uint64_t file_size = 0;
    std::string storage_path;
};
