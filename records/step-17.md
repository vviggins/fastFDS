# 第 17 步

- 做什么：补真实 MySQL 接口骨架和数据库配置。
- 用什么：`src/storage/db_config.h`、`src/storage/mysql_repository.h/.cpp`、`conf/db.conf`。
- 怎么做：先定义配置结构和仓储接口，暂时不引入真正的 MySQL 库。
- 为什么：先把切换到真实数据库的代码形状定下来，后面接库时改动范围更小。

