#include "db_config.h"

#include <fstream>
#include <string>

namespace {

void applyConfigLine(const std::string& line, DbConfig& config) {
    const auto pos = line.find('=');
    if (pos == std::string::npos) {
        return;
    }

    const std::string key = line.substr(0, pos);
    const std::string value = line.substr(pos + 1);

    if (key == "host") {
        config.host = value;
    } else if (key == "port") {
        config.port = static_cast<std::uint16_t>(std::stoi(value));
    } else if (key == "username") {
        config.username = value;
    } else if (key == "password") {
        config.password = value;
    } else if (key == "database") {
        config.database = value;
    }
}

}  // namespace

DbConfig loadDbConfig(const std::string& path) {
    DbConfig config;
    std::ifstream input(path);
    if (!input.is_open()) {
        return config;
    }

    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty()) {
            applyConfigLine(line, config);
        }
    }

    return config;
}
