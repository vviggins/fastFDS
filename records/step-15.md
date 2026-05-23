# 第 15 步

- 做什么：把模型和数据库层升级成更接近真实表结构的版本。
- 用什么：`src/models/*.h`、`src/storage/db.*`、`src/services/*.cpp`、`src/handlers/*.cpp`。
- 怎么做：给用户和文件增加 `id`、`md5`、`size` 等字段，并让数据库层自动分配 id。
- 为什么：第二阶段不能一直停留在演示字符串，需要逐步贴近真实 MySQL 实体。

