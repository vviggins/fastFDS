#pragma once

#include <string>

#include "file_info.h"

struct UploadResult {
    bool success = false;
    bool instant_upload = false;
    std::string message;
    FileInfo file_info;
};
