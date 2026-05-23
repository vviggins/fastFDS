#pragma once

#include <optional>
#include <vector>

#include "../../models/file_info.h"
#include "../../models/user.h"
#include "db_config.h"
#include "mysql_repository.h"

class Database {
public:
    Database();

    bool connect();
    bool createUser(const User& user);
    std::optional<User> findUserByName(const std::string& username) const;

    bool createFile(const FileInfo& file_info);
    std::optional<FileInfo> findFileByMd5(const std::string& md5) const;
    std::optional<FileInfo> findFileById(std::uint64_t file_db_id) const;
    bool bindUserFile(std::uint64_t user_id, std::uint64_t file_db_id, const std::string& alias_name);
    std::vector<FileInfo> listFilesByUserId(std::uint64_t user_id) const;
    bool deleteUserFileBinding(std::uint64_t user_id, std::uint64_t file_db_id);
    std::optional<std::uint64_t> findUserFileId(std::uint64_t user_id, std::uint64_t file_db_id) const;
    bool createShare(std::uint64_t user_file_id, const std::string& share_code);
    std::optional<FileInfo> findFileByShareCode(const std::string& share_code) const;

private:
    DbConfig config_;
    MySqlRepository mysql_repository_;
    bool mysql_ready_ = false;
};
