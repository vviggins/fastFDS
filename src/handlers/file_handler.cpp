#include "file_handler.h"

Response FileHandler::listFiles(const Request& request) {
    return buildListResponse(file_service_.listFiles(request));
}

Response FileHandler::uploadFile(const Request& request) {
    return buildUploadResponse(file_service_.uploadFile(request));
}

Response FileHandler::deleteFile(const Request& request) {
    return buildActionResponse(file_service_.deleteFile(request));
}

Response FileHandler::createShare(const Request& request) {
    return buildShareResponse(file_service_.createShare(request));
}

Response FileHandler::transferSharedFile(const Request& request) {
    return buildUploadResponse(file_service_.transferSharedFile(request));
}

Response FileHandler::initChunkUpload(const Request& request) {
    return buildChunkResponse(file_service_.initChunkUpload(request));
}

Response FileHandler::uploadChunk(const Request& request) {
    return buildChunkResponse(file_service_.uploadChunk(request));
}

Response FileHandler::finishChunkUpload(const Request& request) {
    return buildChunkResponse(file_service_.finishChunkUpload(request));
}

Response FileHandler::listTopFiles() {
    return buildListResponse(file_service_.listTopFiles());
}

Response FileHandler::buildResponse(const FileInfo& file_info) const {
    return {
        200,
        std::to_string(file_info.id) + ":" + file_info.filename + ":" + file_info.file_id + ":" +
            file_info.md5 + ":" + std::to_string(file_info.file_size)
    };
}

Response FileHandler::buildListResponse(const std::vector<FileInfo>& files) const {
    if (files.empty()) {
        return {404, "no files"};
    }

    return buildResponse(files.front());
}

Response FileHandler::buildUploadResponse(const UploadResult& upload_result) const {
    if (!upload_result.success) {
        return {401, upload_result.message};
    }

    const std::string prefix = upload_result.instant_upload ? "instant:" : "uploaded:";
    return {200, prefix + buildResponse(upload_result.file_info).body};
}

Response FileHandler::buildShareResponse(const ShareInfo& share_info) const {
    if (!share_info.success) {
        return {401, share_info.message};
    }

    return {200, share_info.share_code + ":" + buildResponse(share_info.file_info).body};
}

Response FileHandler::buildChunkResponse(const ChunkResult& chunk_result) const {
    if (!chunk_result.success) {
        return {401, chunk_result.message};
    }

    if (chunk_result.file_info.id == 0) {
        return {
            200,
            chunk_result.upload_id + ":" + std::to_string(chunk_result.uploaded_chunks) + ":" +
                std::to_string(chunk_result.total_chunks)
        };
    }

    return {
        200,
        chunk_result.upload_id + ":" + std::to_string(chunk_result.uploaded_chunks) + ":" +
            std::to_string(chunk_result.total_chunks) + ":" + buildResponse(chunk_result.file_info).body
    };
}

Response FileHandler::buildActionResponse(const ActionResult& action_result) const {
    return {action_result.success ? 200 : 401, action_result.message};
}
