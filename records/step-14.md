# 第 14 步

- 做什么：补数据库访问层的第一版骨架。
- 用什么：`src/storage/db.h`、`src/storage/db.cpp`，以及对应 service。
- 怎么做：先用内存容器模拟数据库接口，再让 service 通过 `Database` 访问数据。
- 为什么：先把数据库调用结构搭好，后面替换成真正的 MySQL 实现会更顺。

