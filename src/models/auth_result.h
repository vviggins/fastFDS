#pragma once

#include <string>

#include "user.h"

struct AuthResult {
    bool success = false;
    std::string message;
    std::string token;
    User user;
};
