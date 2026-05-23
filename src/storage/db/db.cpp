#include "db.h"

Database::Database()
    : config_(loadDbConfig("conf/db.conf")),
      mysql_repository_(config_) {}

bool Database::connect() {
    mysql_ready_ = mysql_repository_.connect();
    return mysql_ready_;
}

bool Database::createUser(const User& user) {
    return mysql_ready_ && mysql_repository_.createUser(user);
}

std::optional<User> Database::findUserByName(const std::string& username) const {
    if (!mysql_ready_) {
        return std::nullopt;
    }

    return mysql_repository_.findUserByName(username);
}

bool Database::createFile(const FileInfo& file_info) {
    return mysql_ready_ && mysql_repository_.createFile(file_info);
}

std::optional<FileInfo> Database::findFileByMd5(const std::string& md5) const {
    if (!mysql_ready_) {
        return std::nullopt;
    }

    return mysql_repository_.findFileByMd5(md5);
}

std::optional<FileInfo> Database::findFileById(std::uint64_t file_db_id) const {
    if (!mysql_ready_) {
        return std::nullopt;
    }

    return mysql_repository_.findFileById(file_db_id);
}

bool Database::bindUserFile(std::uint64_t user_id, std::uint64_t file_db_id, const std::string& alias_name) {
    return mysql_ready_ && mysql_repository_.bindUserFile(user_id, file_db_id, alias_name);
}

std::vector<FileInfo> Database::listFilesByUserId(std::uint64_t user_id) const {
    if (!mysql_ready_) {
        return {};
    }

    return mysql_repository_.listFilesByUserId(user_id);
}

bool Database::deleteUserFileBinding(std::uint64_t user_id, std::uint64_t file_db_id) {
    return mysql_ready_ && mysql_repository_.deleteUserFileBinding(user_id, file_db_id);
}

std::optional<std::uint64_t> Database::findUserFileId(std::uint64_t user_id, std::uint64_t file_db_id) const {
    if (!mysql_ready_) {
        return std::nullopt;
    }

    return mysql_repository_.findUserFileId(user_id, file_db_id);
}

bool Database::createShare(std::uint64_t user_file_id, const std::string& share_code) {
    return mysql_ready_ && mysql_repository_.createShare(user_file_id, share_code);
}

std::optional<FileInfo> Database::findFileByShareCode(const std::string& share_code) const {
    if (!mysql_ready_) {
        return std::nullopt;
    }

    return mysql_repository_.findFileByShareCode(share_code);
}
