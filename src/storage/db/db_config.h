#pragma once

#include <cstdint>
#include <string>

struct DbConfig {
    std::string host = "127.0.0.1";
    std::uint16_t port = 3306;
    std::string username = "root";
    std::string password = "dsqzqhlxsy";
    std::string database = "fastdfs_demo";
};

DbConfig loadDbConfig(const std::string& path);
