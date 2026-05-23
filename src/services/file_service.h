#pragma once

#include "../http/request.h"
#include "../models/action_result.h"
#include "../models/chunk_result.h"
#include "../models/file_info.h"
#include "../models/share_info.h"
#include "../models/upload_result.h"
#include "../storage/db/db.h"
#include "../storage/fastdfs/fastdfs_client.h"
#include "../storage/redis/redis_client.h"

class FileService {
public:
    FileService();

    std::vector<FileInfo> listFiles(const Request& request);
    UploadResult uploadFile(const Request& request);
    ActionResult deleteFile(const Request& request);
    ShareInfo createShare(const Request& request);
    UploadResult transferSharedFile(const Request& request);
    ChunkResult initChunkUpload(const Request& request);
    ChunkResult uploadChunk(const Request& request);
    ChunkResult finishChunkUpload(const Request& request);
    std::vector<FileInfo> listTopFiles();

private:
    std::string generateShareCode(const Request& request, std::uint64_t file_db_id) const;
    std::string generateUploadId(const Request& request) const;

    Database db_;
    RedisClient redis_client_;
    FastDfsClient fastdfs_client_;
};
