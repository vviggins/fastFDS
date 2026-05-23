#include "router.h"

void Router::registerRoute(const std::string& path, const std::string& method) {
    routes_.push_back(method + " " + path);
}

Response Router::handle(const std::string& path, const std::string& method, const Request& request) {
    if (path == "/register" && method == "POST") {
        return user_handler_.registerUser(request);
    }

    if (path == "/login" && method == "POST") {
        return user_handler_.loginUser(request);
    }

    if (path == "/logout" && method == "POST") {
        return user_handler_.logout(request);
    }

    if (path == "/files" && method == "GET") {
        return file_handler_.listFiles(request);
    }

    if (path == "/files" && method == "POST") {
        return file_handler_.uploadFile(request);
    }

    if (path == "/files" && method == "DELETE") {
        return file_handler_.deleteFile(request);
    }

    if (path == "/share" && method == "POST") {
        return file_handler_.createShare(request);
    }

    if (path == "/transfer" && method == "POST") {
        return file_handler_.transferSharedFile(request);
    }

    if (path == "/chunks/init" && method == "POST") {
        return file_handler_.initChunkUpload(request);
    }

    if (path == "/chunks/upload" && method == "POST") {
        return file_handler_.uploadChunk(request);
    }

    if (path == "/chunks/finish" && method == "POST") {
        return file_handler_.finishChunkUpload(request);
    }

    if (path == "/top-files" && method == "GET") {
        return file_handler_.listTopFiles();
    }

    return {404, "not found"};
}

void Router::printRoutes() const {
    std::cout << "Registered routes:" << std::endl;
    for (const auto& route : routes_) {
        std::cout << "  " << route << std::endl;
    }
}
