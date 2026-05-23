cmake_minimum_required(VERSION 3.16)

project(fastDFS_learning_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(MYSQL_ROOT "D:/Java/mysql/mysql-8.0.37-winx64")

add_executable(fastdfs_demo
    src/main.cpp
    src/router.cpp
    src/http/request.h
    src/http/response.cpp
    src/handlers/user_handler.cpp
    src/handlers/file_handler.cpp
    src/services/user_service.cpp
    src/services/file_service.cpp
    src/storage/db/db_config.cpp
    src/storage/db/db.cpp
    src/storage/redis/redis_client.cpp
    src/storage/fastdfs/fastdfs_client.cpp
    src/storage/db/mysql_repository.cpp
)

target_include_directories(fastdfs_demo PRIVATE src)
target_include_directories(fastdfs_demo PRIVATE "${MYSQL_ROOT}/include")
target_link_directories(fastdfs_demo PRIVATE "${MYSQL_ROOT}/lib")
target_link_libraries(fastdfs_demo PRIVATE libmysql)
