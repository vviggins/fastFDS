# FastDFS Cloud Disk Backend

基于 `C++ / MySQL / Redis / FastDFS` 的云盘后端原型项目，覆盖用户认证、文件上传、秒传、分片上传、分享转存、排行榜等核心能力。

这个仓库的定位是：

- 作为一个可以继续扩展和部署的后端项目原型
- 作为一个适合拆解学习中大型 C++ 后端结构的代码仓库

## 项目概览

项目围绕“云盘后端”展开，主要解决这些问题：

- 用户注册和登录
- 登录态保存与校验
- 文件元数据持久化
- 文件上传与秒传判断
- 分片上传与合并
- 分享链接与转存
- 热门文件排行

当前代码已经具备完整的业务主链，但为了方便本地学习和二次扩展，`Redis` 和 `FastDFS` 客户端部分采用了“接口完整、实现可替换”的写法。也就是说，业务层已经打通，后续你只需要补自己的配置和底层实现。

## 已实现功能

### 用户系统

- 用户注册
- 用户登录
- token 生成
- token 校验
- 用户退出登录

### 文件系统

- 文件上传
- 文件列表查询
- 文件删除
- 秒传
- 分片上传初始化
- 分片上传
- 分片合并

### 分享与协作

- 生成分享码
- 通过分享码转存文件

### 热点与状态

- Session 管理
- 分片上传状态缓存
- 文件排行榜

## 技术栈

- `C++17`
- `MySQL 8.x`
- `Redis`
- `FastDFS`
- `MSYS2 g++`
- 目标部署环境：`Linux + Nginx + FastCGI`

## 项目结构

```text
fastDFS/
├─ README.md
├─ LEARNING_PLAN.md
├─ conf/
│  ├─ db.conf
│  ├─ redis.conf
│  ├─ fastdfs.conf
│  └─ mysql.sql
├─ docs/
├─ records/
├─ src/
│  ├─ main.cpp
│  ├─ router.h
│  ├─ router.cpp
│  ├─ http/
│  ├─ handlers/
│  ├─ services/
│  ├─ models/
│  └─ storage/
│     ├─ db/
│     ├─ redis/
│     └─ fastdfs/
└─ tests/
```

## 分层说明

### `src/main.cpp`

程序入口，负责演示主链调用。

### `src/router.*`

请求路由分发层，根据路径和方法把请求交给不同 handler。

### `src/handlers/`

接口层。负责接收请求对象、调用 service，并把结果包装为统一响应。

### `src/services/`

业务层。负责把用户、文件、分享、分片上传、排行榜这些逻辑串起来。

### `src/storage/db/`

数据库访问层。负责：

- 数据库配置读取
- MySQL 连接
- SQL 执行
- 用户、文件、分享、用户文件关系表操作

### `src/storage/redis/`

Redis 抽象层。负责：

- Session
- 分享码缓存
- 分片上传状态
- 文件热度分数

### `src/storage/fastdfs/`

FastDFS 抽象层。负责：

- 文件上传
- 分片合并后的文件落点抽象

## 数据库设计

数据库初始化脚本在：

- [conf/mysql.sql](./conf/mysql.sql)

当前主要表包括：

- `users`
- `files`
- `user_files`
- `shares`

表设计目标很明确：

- `users` 管用户
- `files` 管文件元数据
- `user_files` 管用户和文件的归属关系
- `shares` 管分享链接

## 配置文件

项目当前使用这些配置入口：

- `conf/db.conf`
- `conf/redis.conf`
- `conf/fastdfs.conf`

其中你后续最可能自己改的是：

- Redis 地址、端口、密码
- FastDFS Tracker / Group / 路径信息

## 当前实现状态说明

### MySQL

已接入真实 MySQL。

核心文件：

- `src/storage/db/mysql_repository.h`
- `src/storage/db/mysql_repository.cpp`

### Redis

当前为“业务链完整、底层实现可替换”的状态。

核心文件：

- `src/storage/redis/redis_client.h`
- `src/storage/redis/redis_client.cpp`

也就是说：

- Session、分享码、分片上传状态、排行榜这些逻辑入口已经写好
- 你后续只需要换成真实 Redis 客户端调用

### FastDFS

当前也为“业务链完整、底层实现可替换”的状态。

核心文件：

- `src/storage/fastdfs/fastdfs_client.h`
- `src/storage/fastdfs/fastdfs_client.cpp`

也就是说：

- 上传、秒传、分片合并的业务链已经写好
- 你后续只需要替换成真实 FastDFS API 调用

## 编译方式

当前仓库默认使用 MSYS2 的 `g++`。

VSCode 中可以直接：

1. `Ctrl + Shift + B`
2. 执行默认任务 `build-fastdfs-demo`

编译产物：

- `fastdfs_demo.exe`

项目中的 `.vscode/tasks.json` 已经包含完整编译参数。

## 测试示例

可以参考这些文件了解接口场景：

- `tests/test_user.http`
- `tests/test_file.http`
- `tests/test_auth_and_upload.http`
- `tests/test_phase_5.http`

## 适合怎么继续扩展

如果你要把这个项目继续做成更完整的版本，最推荐往下做的是：

1. 把 `redis_client.cpp` 替换成真实 Redis 实现
2. 把 `fastdfs_client.cpp` 替换成真实 FastDFS 实现
3. 接入 FastCGI
4. 接入 Nginx
5. 增加 Linux 部署脚本
6. 补压力测试和压测结果

## 学习入口

如果你是为了学习这套代码，而不是直接拿去扩展，建议按下面顺序阅读：

1. `main.cpp`
2. `router.*`
3. `handlers/`
4. `services/`
5. `storage/db/`
6. `storage/redis/`
7. `storage/fastdfs/`

更详细的拆解路线在：

- [LEARNING_PLAN.md](./LEARNING_PLAN.md)

## 配套文档

- [第一阶段总览](./docs/01-project-overview.md)
- [MySQL 设计](./docs/04-mysql-design.md)
- [真实 MySQL 接入](./docs/08-real-mysql.md)
- [第三、第四阶段总结](./docs/10-phase-3-4-summary.md)
- [第五阶段总结](./docs/11-phase-5-summary.md)

## 描述参考

可以把这个项目描述成：

`基于 C++ / MySQL / Redis / FastDFS 的云盘后端系统`

建议突出这些点：

- 基于 C++ 设计分层后端架构
- 基于 MySQL 实现用户、文件、分享等核心数据持久化
- 基于 Redis 抽象 Session、分片状态与热点排行
- 基于 FastDFS 抽象上传、秒传与分片合并链路
- 实现分享、转存、分片上传、排行榜等核心业务

## 当前边界

当前仓库已经是“完整后端原型”，但还不是最终生产部署版。

你通常还需要自己处理：

- Redis 真实配置
- FastDFS 真实配置
- Linux 部署
- Nginx / FastCGI 接入
- 压测与调优

