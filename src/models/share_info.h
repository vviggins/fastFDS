#pragma once

#include <string>

#include "file_info.h"

struct ShareInfo {
    bool success = false;
    std::string message;
    std::string share_code;
    FileInfo file_info;
};
