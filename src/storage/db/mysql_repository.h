#pragma once

#include <mysql.h>
#include <optional>
#include <string>
#include <vector>

#include "../../models/file_info.h"
#include "../../models/user.h"
#include "db_config.h"

class MySqlRepository {
public:
    explicit MySqlRepository(const DbConfig& config);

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
    bool execute(const std::string& sql) const;

    DbConfig config_;
    MYSQL* connection_ = nullptr;
    bool connected_ = false;
};
