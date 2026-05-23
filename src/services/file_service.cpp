#include "file_service.h"

FileService::FileService() = default;

std::vector<FileInfo> FileService::listFiles(const Request& request) {
    db_.connect();
    redis_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {};
    }

    return db_.listFilesByUserId(user_id.value());
}

UploadResult FileService::uploadFile(const Request& request) {
    db_.connect();
    redis_client_.connect();
    fastdfs_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {false, false, "invalid token", {}};
    }

    const std::string filename = request.filename.empty() ? "demo.txt" : request.filename;
    const std::string md5 = request.md5.empty() ? "md5_demo_001" : request.md5;
    const std::uint64_t file_size = request.file_size == 0 ? 1024 : request.file_size;

    const auto existing_file = db_.findFileByMd5(md5);
    if (existing_file.has_value()) {
        db_.bindUserFile(user_id.value(), existing_file->id, filename);
        redis_client_.increaseFileScore(existing_file->id);
        return {true, true, "instant upload ok", existing_file.value()};
    }

    FileInfo uploaded_file = fastdfs_client_.uploadFile(filename, md5, file_size);
    if (!db_.createFile(uploaded_file)) {
        return {false, false, "create file metadata failed", {}};
    }

    const auto saved_file = db_.findFileByMd5(md5);
    if (!saved_file.has_value()) {
        return {false, false, "load saved file failed", {}};
    }

    db_.bindUserFile(user_id.value(), saved_file->id, filename);
    redis_client_.increaseFileScore(saved_file->id);
    return {true, false, "upload ok", saved_file.value()};
}

ActionResult FileService::deleteFile(const Request& request) {
    db_.connect();
    redis_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {false, "invalid token"};
    }

    if (request.file_db_id == 0) {
        return {false, "file_db_id is required"};
    }

    if (!db_.deleteUserFileBinding(user_id.value(), request.file_db_id)) {
        return {false, "delete user file failed"};
    }

    return {true, "delete ok"};
}

ShareInfo FileService::createShare(const Request& request) {
    db_.connect();
    redis_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {false, "invalid token", "", {}};
    }

    if (request.file_db_id == 0) {
        return {false, "file_db_id is required", "", {}};
    }

    const auto user_file_id = db_.findUserFileId(user_id.value(), request.file_db_id);
    if (!user_file_id.has_value()) {
        return {false, "user file relation not found", "", {}};
    }

    const auto file_info = db_.findFileById(request.file_db_id);
    if (!file_info.has_value()) {
        return {false, "file not found", "", {}};
    }

    const std::string share_code = generateShareCode(request, request.file_db_id);
    db_.createShare(user_file_id.value(), share_code);
    redis_client_.setShareCode(share_code, request.file_db_id);

    return {true, "share ok", share_code, file_info.value()};
}

UploadResult FileService::transferSharedFile(const Request& request) {
    db_.connect();
    redis_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {false, false, "invalid token", {}};
    }

    std::optional<FileInfo> file_info;
    const auto cached_file_id = redis_client_.getFileIdByShareCode(request.share_code);
    if (cached_file_id.has_value()) {
        file_info = db_.findFileById(cached_file_id.value());
    }

    if (!file_info.has_value()) {
        file_info = db_.findFileByShareCode(request.share_code);
    }

    if (!file_info.has_value()) {
        return {false, false, "share not found", {}};
    }

    db_.bindUserFile(user_id.value(), file_info->id, file_info->filename);
    redis_client_.increaseFileScore(file_info->id);
    return {true, true, "transfer ok", file_info.value()};
}

ChunkResult FileService::initChunkUpload(const Request& request) {
    redis_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {false, "invalid token", "", 0, 0, {}};
    }

    ChunkUploadState state;
    state.upload_id = generateUploadId(request);
    state.user_id = user_id.value();
    state.filename = request.filename;
    state.md5 = request.md5;
    state.file_size = request.file_size;
    state.total_chunks = request.total_chunks;
    state.chunks.resize(request.total_chunks);
    redis_client_.createChunkUpload(state);

    return {true, "chunk init ok", state.upload_id, 0, state.total_chunks, {}};
}

ChunkResult FileService::uploadChunk(const Request& request) {
    redis_client_.connect();

    const auto user_id = redis_client_.getUserIdByToken(request.token);
    if (!user_id.has_value()) {
        return {false, "invalid token", request.upload_id, 0, 0, {}};
    }

    const auto state = redis_client_.getChunkUpload(request.upload_id);
    if (!state.has_value()) {
        return {false, "upload session not found", request.upload_id, 0, 0, {}};
    }

    if (!redis_client_.saveChunk(request.upload_id, request.chunk_index, request.file_content)) {
        return {false, "save chunk failed", request.upload_id, 0, state->total_chunks, {}};
    }

    const auto updated_state = redis_client_.getChunkUpload(request.upload_id);
    std::uint32_t uploaded_chunks = 0;
    for (const auto& chunk : updated_state->chunks) {
        if (!chunk.empty()) {
            ++uploaded_chunks;
        }
    }

    return {true, "chunk upload ok", request.upload_id, uploaded_chunks, updated_state->total_chunks, {}};
}

ChunkResult FileService::finishChunkUpload(const Request& request) {
    db_.connect();
    redis_client_.connect();
    fastdfs_client_.connect();

    const auto state = redis_client_.getChunkUpload(request.upload_id);
    if (!state.has_value()) {
        return {false, "upload session not found", request.upload_id, 0, 0, {}};
    }

    for (const auto& chunk : state->chunks) {
        if (chunk.empty()) {
            return {false, "chunks not complete", request.upload_id, 0, state->total_chunks, {}};
        }
    }

    const auto existing_file = db_.findFileByMd5(state->md5);
    if (existing_file.has_value()) {
        db_.bindUserFile(state->user_id, existing_file->id, state->filename);
        redis_client_.clearChunkUpload(request.upload_id);
        redis_client_.increaseFileScore(existing_file->id);
        return {
            true,
            "chunk merge instant ok",
            request.upload_id,
            state->total_chunks,
            state->total_chunks,
            existing_file.value()
        };
    }

    FileInfo file_info = fastdfs_client_.mergeChunks(state->filename, state->md5, state->file_size);
    if (!db_.createFile(file_info)) {
        return {false, "save merged file failed", request.upload_id, 0, state->total_chunks, {}};
    }

    const auto saved_file = db_.findFileByMd5(state->md5);
    if (!saved_file.has_value()) {
        return {false, "load merged file failed", request.upload_id, 0, state->total_chunks, {}};
    }

    db_.bindUserFile(state->user_id, saved_file->id, state->filename);
    redis_client_.clearChunkUpload(request.upload_id);
    redis_client_.increaseFileScore(saved_file->id);
    return {
        true,
        "chunk merge ok",
        request.upload_id,
        state->total_chunks,
        state->total_chunks,
        saved_file.value()
    };
}

std::vector<FileInfo> FileService::listTopFiles() {
    db_.connect();
    redis_client_.connect();

    std::vector<FileInfo> result;
    for (const auto file_id : redis_client_.topFileIds(10)) {
        const auto file = db_.findFileById(file_id);
        if (file.has_value()) {
            result.push_back(file.value());
        }
    }

    return result;
}

std::string FileService::generateShareCode(const Request& request, std::uint64_t file_db_id) const {
    if (!request.share_code.empty()) {
        return request.share_code;
    }

    return "share_" + std::to_string(file_db_id);
}

std::string FileService::generateUploadId(const Request& request) const {
    if (!request.upload_id.empty()) {
        return request.upload_id;
    }

    return "upload_" + request.md5 + "_" + std::to_string(request.total_chunks);
}
