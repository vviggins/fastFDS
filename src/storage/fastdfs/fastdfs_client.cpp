#include "fastdfs_client.h"

bool FastDfsClient::connect() {
    connected_ = true;
    return true;
}

FileInfo FastDfsClient::uploadFile(
    const std::string& filename,
    const std::string& md5,
    std::uint64_t file_size) const {
    FileInfo file_info;
    file_info.filename = filename;
    file_info.file_id = "group1/" + md5;
    file_info.md5 = md5;
    file_info.file_size = file_size;
    file_info.storage_path = "/group1/M00/" + filename;
    return file_info;
}

FileInfo FastDfsClient::mergeChunks(
    const std::string& filename,
    const std::string& md5,
    std::uint64_t file_size) const {
    return uploadFile(filename, md5, file_size);
}
