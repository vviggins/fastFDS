#pragma once

#include <cstdint>
#include <string>

struct User {
    std::uint64_t id = 0;
    std::string username;
    std::string password_hash;
};
