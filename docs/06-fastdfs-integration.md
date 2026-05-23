# 第二阶段到第三阶段的衔接

当前代码已经有：

- `Database`：内存模拟版数据库访问层
- `MySqlRepository`：真实 MySQL 接口骨架
- `DbConfig`：数据库配置结构

这意味着后面要做的事情已经很明确：

1. 用真实 MySQL C API 或 MySQL Connector 替换 `mysql_repository.cpp`
2. 让 `Database` 决定当前走内存版还是 MySQL 版
3. 再把用户注册、登录、文件列表彻底切到数据库

