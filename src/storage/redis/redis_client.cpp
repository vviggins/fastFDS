#include "redis_client.h"

#include <algorithm>

bool RedisClient::connect() {
    connected_ = true;
    return true;
}

bool RedisClient::setSession(const std::string& token, std::uint64_t user_id) {
    if (!connected_) {
        return false;
    }

    sessions_[token] = user_id;
    return true;
}

std::optional<std::uint64_t> RedisClient::getUserIdByToken(const std::string& token) const {
    if (!connected_) {
        return std::nullopt;
    }

    const auto it = sessions_.find(token);
    if (it == sessions_.end()) {
        return std::nullopt;
    }

    return it->second;
}

bool RedisClient::removeSession(const std::string& token) {
    if (!connected_) {
        return false;
    }

    sessions_.erase(token);
    return true;
}

bool RedisClient::setShareCode(const std::string& share_code, std::uint64_t file_db_id) {
    if (!connected_) {
        return false;
    }

    share_codes_[share_code] = file_db_id;
    return true;
}

std::optional<std::uint64_t> RedisClient::getFileIdByShareCode(const std::string& share_code) const {
    if (!connected_) {
        return std::nullopt;
    }

    const auto it = share_codes_.find(share_code);
    if (it == share_codes_.end()) {
        return std::nullopt;
    }

    return it->second;
}

bool RedisClient::createChunkUpload(const ChunkUploadState& state) {
    if (!connected_) {
        return false;
    }

    chunk_uploads_[state.upload_id] = state;
    return true;
}

std::optional<ChunkUploadState> RedisClient::getChunkUpload(const std::string& upload_id) const {
    if (!connected_) {
        return std::nullopt;
    }

    const auto it = chunk_uploads_.find(upload_id);
    if (it == chunk_uploads_.end()) {
        return std::nullopt;
    }

    return it->second;
}

bool RedisClient::saveChunk(const std::string& upload_id, std::uint32_t chunk_index, const std::string& content) {
    if (!connected_) {
        return false;
    }

    auto it = chunk_uploads_.find(upload_id);
    if (it == chunk_uploads_.end()) {
        return false;
    }

    if (chunk_index >= it->second.chunks.size()) {
        return false;
    }

    it->second.chunks[chunk_index] = content;
    return true;
}

bool RedisClient::clearChunkUpload(const std::string& upload_id) {
    if (!connected_) {
        return false;
    }

    chunk_uploads_.erase(upload_id);
    return true;
}

bool RedisClient::increaseFileScore(std::uint64_t file_db_id) {
    if (!connected_) {
        return false;
    }

    ++file_scores_[file_db_id];
    return true;
}

std::vector<std::uint64_t> RedisClient::topFileIds(std::size_t limit) const {
    std::vector<std::pair<std::uint64_t, std::uint64_t>> scores(file_scores_.begin(), file_scores_.end());
    std::sort(scores.begin(), scores.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.second == rhs.second) {
            return lhs.first < rhs.first;
        }

        return lhs.second > rhs.second;
    });

    std::vector<std::uint64_t> result;
    for (std::size_t i = 0; i < scores.size() && i < limit; ++i) {
        result.push_back(scores[i].first);
    }

    return result;
}
