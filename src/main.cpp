#include "router.h"

int main() {
    Router router;
    router.registerRoute("/ping", "GET");
    router.registerRoute("/register", "POST");
    router.registerRoute("/login", "POST");
    router.registerRoute("/logout", "POST");
    router.registerRoute("/files", "GET");
    router.registerRoute("/files", "POST");
    router.registerRoute("/files", "DELETE");
    router.registerRoute("/share", "POST");
    router.registerRoute("/transfer", "POST");
    router.registerRoute("/chunks/init", "POST");
    router.registerRoute("/chunks/upload", "POST");
    router.registerRoute("/chunks/finish", "POST");
    router.registerRoute("/top-files", "GET");

    router.printRoutes();

    Request register_request;
    register_request.username = "demo_user";
    register_request.password_hash = "123456_hash";
    Response register_response = router.handle("/register", "POST", register_request);
    std::cout << "Register: " << register_response.status_code << " " << register_response.body << std::endl;

    Request login_request;
    login_request.username = "demo_user";
    login_request.password_hash = "123456_hash";
    Response login_response = router.handle("/login", "POST", login_request);
    std::cout << "Login: " << login_response.status_code << " " << login_response.body << std::endl;

    const std::size_t token_pos = login_response.body.rfind(':');
    const std::string token = token_pos == std::string::npos ? "" : login_response.body.substr(token_pos + 1);

    Request upload_request;
    upload_request.token = token;
    upload_request.filename = "demo.txt";
    upload_request.md5 = "md5_demo_001";
    upload_request.file_size = 1024;
    Response upload_response = router.handle("/files", "POST", upload_request);
    std::cout << "Upload: " << upload_response.status_code << " " << upload_response.body << std::endl;

    Request list_request;
    list_request.token = token;
    Response file_list_response = router.handle("/files", "GET", list_request);
    std::cout << "FileList: " << file_list_response.status_code << " " << file_list_response.body << std::endl;

    Request share_request;
    share_request.token = token;
    share_request.file_db_id = 1;
    Response share_response = router.handle("/share", "POST", share_request);
    std::cout << "Share: " << share_response.status_code << " " << share_response.body << std::endl;

    const std::size_t share_pos = share_response.body.find(':');
    const std::string share_code = share_pos == std::string::npos ? "" : share_response.body.substr(0, share_pos);

    Request transfer_request;
    transfer_request.token = token;
    transfer_request.share_code = share_code;
    Response transfer_response = router.handle("/transfer", "POST", transfer_request);
    std::cout << "Transfer: " << transfer_response.status_code << " " << transfer_response.body << std::endl;

    Request chunk_init_request;
    chunk_init_request.token = token;
    chunk_init_request.filename = "video.mp4";
    chunk_init_request.md5 = "md5_video_001";
    chunk_init_request.file_size = 4096;
    chunk_init_request.total_chunks = 2;
    Response chunk_init_response = router.handle("/chunks/init", "POST", chunk_init_request);
    std::cout << "ChunkInit: " << chunk_init_response.status_code << " " << chunk_init_response.body << std::endl;

    const std::size_t upload_id_pos = chunk_init_response.body.find(':');
    const std::string upload_id =
        upload_id_pos == std::string::npos ? "" : chunk_init_response.body.substr(0, upload_id_pos);

    Request chunk_upload_request_1;
    chunk_upload_request_1.token = token;
    chunk_upload_request_1.upload_id = upload_id;
    chunk_upload_request_1.chunk_index = 0;
    chunk_upload_request_1.file_content = "chunk-0";
    Response chunk_upload_response_1 = router.handle("/chunks/upload", "POST", chunk_upload_request_1);
    std::cout << "ChunkUpload1: " << chunk_upload_response_1.status_code << " " << chunk_upload_response_1.body
              << std::endl;

    Request chunk_upload_request_2;
    chunk_upload_request_2.token = token;
    chunk_upload_request_2.upload_id = upload_id;
    chunk_upload_request_2.chunk_index = 1;
    chunk_upload_request_2.file_content = "chunk-1";
    Response chunk_upload_response_2 = router.handle("/chunks/upload", "POST", chunk_upload_request_2);
    std::cout << "ChunkUpload2: " << chunk_upload_response_2.status_code << " " << chunk_upload_response_2.body
              << std::endl;

    Request chunk_finish_request;
    chunk_finish_request.token = token;
    chunk_finish_request.upload_id = upload_id;
    Response chunk_finish_response = router.handle("/chunks/finish", "POST", chunk_finish_request);
    std::cout << "ChunkFinish: " << chunk_finish_response.status_code << " " << chunk_finish_response.body
              << std::endl;

    Response top_files_response = router.handle("/top-files", "GET", {});
    std::cout << "TopFiles: " << top_files_response.status_code << " " << top_files_response.body << std::endl;

    Request delete_request;
    delete_request.token = token;
    delete_request.file_db_id = 1;
    Response delete_response = router.handle("/files", "DELETE", delete_request);
    std::cout << "Delete: " << delete_response.status_code << " " << delete_response.body << std::endl;

    Request logout_request;
    logout_request.token = token;
    Response logout_response = router.handle("/logout", "POST", logout_request);
    std::cout << "Logout: " << logout_response.status_code << " " << logout_response.body << std::endl;
    return 0;
}
