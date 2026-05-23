#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "../../models/chunk_upload_state.h"

class RedisClient {
public:
    bool connect();

    bool setSession(const std::string& token, std::uint64_t user_id);
    std::optional<std::uint64_t> getUserIdByToken(const std::string& token) const;
    bool removeSession(const std::string& token);

    bool setShareCode(const std::string& share_code, std::uint64_t file_db_id);
    std::optional<std::uint64_t> getFileIdByShareCode(const std::string& share_code) const;

    bool createChunkUpload(const ChunkUploadState& state);
    std::optional<ChunkUploadState> getChunkUpload(const std::string& upload_id) const;
    bool saveChunk(const std::string& upload_id, std::uint32_t chunk_index, const std::string& content);
    bool clearChunkUpload(const std::string& upload_id);

    bool increaseFileScore(std::uint64_t file_db_id);
    std::vector<std::uint64_t> topFileIds(std::size_t limit) const;

private:
    bool connected_ = false;
    inline static std::unordered_map<std::string, std::uint64_t> sessions_;
    inline static std::unordered_map<std::string, std::uint64_t> share_codes_;
    inline static std::unordered_map<std::string, ChunkUploadState> chunk_uploads_;
    inline static std::unordered_map<std::uint64_t, std::uint64_t> file_scores_;
};
