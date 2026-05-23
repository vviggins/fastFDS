# 真实 MySQL 接入

这一轮已经把项目从“假数据库骨架”切到了“真实 MySQL 版”。

当前真实连库入口：

- `src/storage/mysql_repository.cpp`
- `MySqlRepository::connect()`

当前真实执行的操作：

- 连接 MySQL
- 插入用户
- 按用户名查询用户
- 插入文件
- 查询文件列表

当前使用的数据库配置文件：

- `conf/db.conf`

当前已完成的数据库初始化：

- 已执行 `conf/mysql.sql`
- 已创建 `fastdfs_demo`
- 已创建 `users`、`files`、`user_files`、`shares`

当前运行时注意点：

- Windows 下程序运行需要能找到 `libmysql.dll`
- 最简单做法是把 `libmysql.dll` 放到 `fastdfs_demo.exe` 同目录
- 当前可用的 root 密码来自 `conf/db.conf`
