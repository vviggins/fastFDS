#pragma once

#include <string>

struct Response {
    int status_code = 200;
    std::string body;
};
