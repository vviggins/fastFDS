# 第二阶段总结

## 第二阶段包含什么

- 数据库表设计
- 数据模型补全
- `service -> db` 调用链
- 数据库配置文件
- MySQL 仓储接口骨架
- 统一数据库入口 `Database`

## 你为什么没看到真正的 MySQL 连接

因为当前代码还没有引入真实的 MySQL 客户端库，所以现在只有接口骨架，没有真正发起网络连接。

现在真正“应该连接数据库”的位置就在：

- `src/storage/mysql_repository.cpp`
- `MySqlRepository::connect()`

后面如果接入 MySQL C API 或 Connector，这个函数就是核心入口。

## 第二阶段现在补全到什么程度

已经补全到“结构完整版”：

- 有表结构
- 有配置
- 有统一入口
- 有内存实现
- 有 MySQL 预留实现

还没有补全到“真实连库版”：

- 没有真正连接 MySQL 服务
- 没有执行真实 SQL
- 没有引入 MySQL 第三方库

