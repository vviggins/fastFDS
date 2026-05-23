#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "http/request.h"
#include "handlers/file_handler.h"
#include "handlers/user_handler.h"

class Router {
public:
    void registerRoute(const std::string& path, const std::string& method);
    Response handle(const std::string& path, const std::string& method, const Request& request);
    void printRoutes() const;

private:
    std::vector<std::string> routes_;
    UserHandler user_handler_;
    FileHandler file_handler_;
};
