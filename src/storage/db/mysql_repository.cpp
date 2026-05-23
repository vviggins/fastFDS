#include "mysql_repository.h"

#include <sstream>

namespace {

std::string escapeText(MYSQL* connection, const std::string& input) {
    std::string escaped(input.size() * 2 + 1, '\0');
    const auto escaped_len = mysql_real_escape_string(
        connection,
        escaped.data(),
        input.c_str(),
        static_cast<unsigned long>(input.size())
    );
    escaped.resize(escaped_len);
    return escaped;
}

std::optional<FileInfo> fetchSingleFile(MYSQL* connection, const std::string& sql) {
    if (mysql_query(connection, sql.c_str()) != 0) {
        return std::nullopt;
    }

    MYSQL_RES* result = mysql_store_result(connection);
    if (result == nullptr) {
        return std::nullopt;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    if (row == nullptr) {
        mysql_free_result(result);
        return std::nullopt;
    }

    FileInfo file_info;
    file_info.id = row[0] == nullptr ? 0 : std::stoull(row[0]);
    file_info.filename = row[1] == nullptr ? "" : row[1];
    file_info.file_id = row[2] == nullptr ? "" : row[2];
    file_info.md5 = row[3] == nullptr ? "" : row[3];
    file_info.file_size = row[4] == nullptr ? 0 : std::stoull(row[4]);
    file_info.storage_path = row[5] == nullptr ? "" : row[5];

    mysql_free_result(result);
    return file_info;
}

}  // namespace

MySqlRepository::MySqlRepository(const DbConfig& config) : config_(config) {}

bool MySqlRepository::connect() {
    if (connected_ && connection_ != nullptr) {
        return true;
    }

    connection_ = mysql_init(nullptr);
    if (connection_ == nullptr) {
        return false;
    }

    if (mysql_real_connect(
            connection_,
            config_.host.c_str(),
            config_.username.c_str(),
            config_.password.c_str(),
            config_.database.c_str(),
            config_.port,
            nullptr,
            0) == nullptr) {
        mysql_close(connection_);
        connection_ = nullptr;
        connected_ = false;
        return false;
    }

    connected_ = true;
    return true;
}

bool MySqlRepository::createUser(const User& user) {
    if (!connected_ || connection_ == nullptr) {
        return false;
    }

    const std::string username = escapeText(connection_, user.username);
    const std::string password_hash = escapeText(connection_, user.password_hash);

    std::ostringstream sql;
    sql << "INSERT INTO users (username, password_hash) VALUES ('"
        << username << "', '" << password_hash << "')";

    return execute(sql.str());
}

std::optional<User> MySqlRepository::findUserByName(const std::string& username) const {
    if (!connected_ || connection_ == nullptr) {
        return std::nullopt;
    }

    const std::string escaped_name = escapeText(connection_, username);
    const std::string sql =
        "SELECT id, username, password_hash FROM users WHERE username='" + escaped_name + "' LIMIT 1";

    if (mysql_query(connection_, sql.c_str()) != 0) {
        return std::nullopt;
    }

    MYSQL_RES* result = mysql_store_result(connection_);
    if (result == nullptr) {
        return std::nullopt;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    if (row == nullptr) {
        mysql_free_result(result);
        return std::nullopt;
    }

    User user;
    user.id = row[0] == nullptr ? 0 : std::stoull(row[0]);
    user.username = row[1] == nullptr ? "" : row[1];
    user.password_hash = row[2] == nullptr ? "" : row[2];

    mysql_free_result(result);
    return user;
}

bool MySqlRepository::createFile(const FileInfo& file_info) {
    if (!connected_ || connection_ == nullptr) {
        return false;
    }

    const std::string filename = escapeText(connection_, file_info.filename);
    const std::string file_id = escapeText(connection_, file_info.file_id);
    const std::string md5 = escapeText(connection_, file_info.md5);
    const std::string storage_path = escapeText(connection_, file_info.storage_path);

    std::ostringstream sql;
    sql << "INSERT INTO files (file_id, md5, filename, file_size, storage_path) VALUES ('"
        << file_id << "', '" << md5 << "', '" << filename << "', "
        << file_info.file_size << ", '" << storage_path << "')";

    return execute(sql.str());
}

std::optional<FileInfo> MySqlRepository::findFileByMd5(const std::string& md5) const {
    if (!connected_ || connection_ == nullptr) {
        return std::nullopt;
    }

    const std::string escaped_md5 = escapeText(connection_, md5);
    const std::string sql =
        "SELECT id, filename, file_id, md5, file_size, storage_path FROM files WHERE md5='" + escaped_md5 +
        "' LIMIT 1";
    return fetchSingleFile(connection_, sql);
}

std::optional<FileInfo> MySqlRepository::findFileById(std::uint64_t file_db_id) const {
    if (!connected_ || connection_ == nullptr) {
        return std::nullopt;
    }

    const std::string sql =
        "SELECT id, filename, file_id, md5, file_size, storage_path FROM files WHERE id=" +
        std::to_string(file_db_id) + " LIMIT 1";
    return fetchSingleFile(connection_, sql);
}

bool MySqlRepository::bindUserFile(std::uint64_t user_id, std::uint64_t file_db_id, const std::string& alias_name) {
    if (!connected_ || connection_ == nullptr) {
        return false;
    }

    const std::string escaped_alias = escapeText(connection_, alias_name);
    std::ostringstream sql;
    sql << "INSERT INTO user_files (user_id, file_id, alias_name) VALUES ("
        << user_id << ", " << file_db_id << ", '" << escaped_alias << "') "
        << "ON DUPLICATE KEY UPDATE alias_name=VALUES(alias_name)";

    return execute(sql.str());
}

std::vector<FileInfo> MySqlRepository::listFilesByUserId(std::uint64_t user_id) const {
    std::vector<FileInfo> files;
    if (!connected_ || connection_ == nullptr) {
        return files;
    }

    const std::string sql =
        "SELECT f.id, f.filename, f.file_id, f.md5, f.file_size, f.storage_path "
        "FROM user_files uf "
        "INNER JOIN files f ON uf.file_id = f.id "
        "WHERE uf.user_id = " + std::to_string(user_id) + " ORDER BY f.id ASC";

    if (mysql_query(connection_, sql.c_str()) != 0) {
        return files;
    }

    MYSQL_RES* result = mysql_store_result(connection_);
    if (result == nullptr) {
        return files;
    }

    MYSQL_ROW row = nullptr;
    while ((row = mysql_fetch_row(result)) != nullptr) {
        FileInfo file_info;
        file_info.id = row[0] == nullptr ? 0 : std::stoull(row[0]);
        file_info.filename = row[1] == nullptr ? "" : row[1];
        file_info.file_id = row[2] == nullptr ? "" : row[2];
        file_info.md5 = row[3] == nullptr ? "" : row[3];
        file_info.file_size = row[4] == nullptr ? 0 : std::stoull(row[4]);
        file_info.storage_path = row[5] == nullptr ? "" : row[5];
        files.push_back(file_info);
    }

    mysql_free_result(result);
    return files;
}

bool MySqlRepository::deleteUserFileBinding(std::uint64_t user_id, std::uint64_t file_db_id) {
    if (!connected_ || connection_ == nullptr) {
        return false;
    }

    const std::string sql =
        "DELETE FROM user_files WHERE user_id = " + std::to_string(user_id) +
        " AND file_id = " + std::to_string(file_db_id);
    return execute(sql);
}

std::optional<std::uint64_t> MySqlRepository::findUserFileId(std::uint64_t user_id, std::uint64_t file_db_id) const {
    if (!connected_ || connection_ == nullptr) {
        return std::nullopt;
    }

    const std::string sql =
        "SELECT id FROM user_files WHERE user_id = " + std::to_string(user_id) +
        " AND file_id = " + std::to_string(file_db_id) + " LIMIT 1";
    if (mysql_query(connection_, sql.c_str()) != 0) {
        return std::nullopt;
    }

    MYSQL_RES* result = mysql_store_result(connection_);
    if (result == nullptr) {
        return std::nullopt;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    if (row == nullptr) {
        mysql_free_result(result);
        return std::nullopt;
    }

    const auto user_file_id = row[0] == nullptr ? 0 : std::stoull(row[0]);
    mysql_free_result(result);
    return user_file_id;
}

bool MySqlRepository::createShare(std::uint64_t user_file_id, const std::string& share_code) {
    if (!connected_ || connection_ == nullptr) {
        return false;
    }

    const std::string escaped_share_code = escapeText(connection_, share_code);
    const std::string sql =
        "INSERT INTO shares (user_file_id, share_code) VALUES (" + std::to_string(user_file_id) + ", '" +
        escaped_share_code + "')";
    return execute(sql);
}

std::optional<FileInfo> MySqlRepository::findFileByShareCode(const std::string& share_code) const {
    if (!connected_ || connection_ == nullptr) {
        return std::nullopt;
    }

    const std::string escaped_share_code = escapeText(connection_, share_code);
    const std::string sql =
        "SELECT f.id, f.filename, f.file_id, f.md5, f.file_size, f.storage_path "
        "FROM shares s "
        "INNER JOIN user_files uf ON s.user_file_id = uf.id "
        "INNER JOIN files f ON uf.file_id = f.id "
        "WHERE s.share_code = '" + escaped_share_code + "' LIMIT 1";
    return fetchSingleFile(connection_, sql);
}

bool MySqlRepository::execute(const std::string& sql) const {
    return mysql_query(connection_, sql.c_str()) == 0;
}
