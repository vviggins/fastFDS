#pragma once

#include "../http/response.h"
#include "../http/request.h"
#include "../services/file_service.h"

class FileHandler {
public:
    Response listFiles(const Request& request);
    Response uploadFile(const Request& request);
    Response deleteFile(const Request& request);
    Response createShare(const Request& request);
    Response transferSharedFile(const Request& request);
    Response initChunkUpload(const Request& request);
    Response uploadChunk(const Request& request);
    Response finishChunkUpload(const Request& request);
    Response listTopFiles();

private:
    FileService file_service_;
    Response buildResponse(const FileInfo& file_info) const;
    Response buildListResponse(const std::vector<FileInfo>& files) const;
    Response buildUploadResponse(const UploadResult& upload_result) const;
    Response buildShareResponse(const ShareInfo& share_info) const;
    Response buildChunkResponse(const ChunkResult& chunk_result) const;
    Response buildActionResponse(const ActionResult& action_result) const;
};
