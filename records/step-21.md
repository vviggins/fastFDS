# 第 21 步

- 做什么：删除内存模式，只保留 MySQL 路径。
- 用什么：`src/storage/db.h`、`src/storage/db.cpp`、`src/services/*.cpp`。
- 怎么做：移除 `StorageMode`、`vector` 存储和 fallback 分支，让 `Database` 只代理 `MySqlRepository`。
- 为什么：当前项目已经进入真实数据库阶段，继续保留双实现只会增加理解成本。

