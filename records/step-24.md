# 第 24 步

- 做什么：把 `storage` 目录按职责拆成子目录。
- 用什么：`src/storage/db/`、`src/storage/redis/`、`src/storage/fastdfs/`。
- 怎么做：移动数据库、Redis、FastDFS 相关文件到各自子目录，并统一修正 include 和构建配置。
- 为什么：当前 `storage` 直接堆文件太乱，拆分后更符合真实项目的可读性。

