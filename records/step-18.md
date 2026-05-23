# 第 18 步

- 做什么：把第二阶段补成“统一数据库入口”结构。
- 用什么：`src/storage/db_config.*`、`src/storage/db.*`、`docs/07-second-phase-summary.md`。
- 怎么做：让 `Database` 支持内存版和 MySQL 骨架版两种后端，并补数据库配置加载。
- 为什么：这样第二阶段就形成完整结构，后面真连 MySQL 时只需要补仓储实现。

