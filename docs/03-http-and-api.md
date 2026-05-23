# 第二阶段当前代码变化

- `User` 增加了 `id` 和 `password_hash`
- `FileInfo` 增加了 `id`、`md5`、`file_size`、`storage_path`
- `Database` 会自动分配主键 id
- `service` 开始返回更接近数据库实体的数据

这一步的重点不是“功能更多”，而是“数据更像真实项目”。

