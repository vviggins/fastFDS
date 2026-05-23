#pragma once

#include <cstdint>
#include <string>

struct Request {
    std::string username;
    std::string password_hash;
    std::string token;
    std::string target_username;
    std::string alias_name;
    std::string share_code;

    std::string filename;
    std::string md5;
    std::uint64_t file_size = 0;
    std::string file_content;
    std::uint64_t file_db_id = 0;
    std::string upload_id;
    std::uint32_t chunk_index = 0;
    std::uint32_t total_chunks = 0;
};
