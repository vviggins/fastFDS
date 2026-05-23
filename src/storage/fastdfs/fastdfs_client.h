#pragma once

#include <string>

#include "../../models/file_info.h"

class FastDfsClient {
public:
    bool connect();
    FileInfo uploadFile(const std::string& filename, const std::string& md5, std::uint64_t file_size) const;
    FileInfo mergeChunks(const std::string& filename, const std::string& md5, std::uint64_t file_size) const;

private:
    bool connected_ = false;
};
