# 第 19 步

- 做什么：把项目切成真实 MySQL 连接版。
- 用什么：`src/storage/mysql_repository.*`、`src/services/*.cpp`、`conf/db.conf`。
- 怎么做：引入 MySQL C API，真实连接数据库并执行插入、查询操作。
- 为什么：第二阶段要从结构学习进入真实数据读写，不能一直停留在假数据。

结果：

- 已执行 `conf/mysql.sql`
- 已真实写入 `users` 和 `files`
- 已验证程序输出来自 MySQL
