# fastDFS 学习项目

这是一个面向学习和简历包装的 C++ 云盘后端项目。

项目目标不是一开始就做完整的生产级分布式网盘，而是按阶段把下面这些能力逐步搭出来：

- 用户注册
- 用户登录
- Session 校验
- 文件上传
- 文件列表查询
- 文件删除
- 秒传
- 分片上传
- 分享链接
- 转存共享文件
- 文件排行榜
- MySQL 持久化
- Redis 会话与状态缓存
- FastDFS 文件存储抽象

## 项目定位

这个仓库更适合两类用途：

1. 用来学习一个中大型 C++ 后端项目是怎么拆层的
2. 用来整理成一个可以写进简历的“云盘后端项目”

当前代码已经完成了核心业务主链，后续你主要需要做的是：

- 调整配置文件
- 把 Redis / FastDFS 的抽象客户端替换成你自己的真实实现
- 结合 Linux、Nginx、FastCGI 做部署

## 当前项目已经完成什么

### 第一阶段：最小后端骨架

已完成：

- `main -> router -> handler -> service -> storage` 分层
- 基础请求和响应结构
- 最小可运行程序入口

### 第二阶段：MySQL 用户与文件系统

已完成：

- MySQL 表设计
- MySQL 真实连接
- 用户注册、登录查库
- 文件元数据写入和查询
- 用户文件关系表写入

### 第三阶段：Redis Session

已完成代码链路：

- 登录生成 token
- Session 写入 Redis 抽象层
- 文件相关接口按 token 鉴权

说明：

- 当前 `src/storage/redis/redis_client.cpp` 还是抽象版实现
- 你后续只需要补真实 Redis 配置和底层调用

### 第四阶段：FastDFS 文件存储

已完成代码链路：

- 文件上传走 FastDFS 抽象客户端
- 秒传前先做 MD5 查重
- 文件元数据落库

说明：

- 当前 `src/storage/fastdfs/fastdfs_client.cpp` 还是抽象版实现
- 你后续只需要补真实 FastDFS 配置和底层调用

### 第五阶段：高级业务

已完成：

- 秒传
- 分享链接
- 转存共享文件
- 分片上传初始化
- 分片上传
- 分片合并
- 文件排行榜
- 文件删除用户关系

## 技术栈

- 语言：C++17
- 数据库：MySQL 8.x
- 缓存：Redis
- 文件存储：FastDFS
- 调试/编译：MSYS2 `g++`
- 目标部署环境：Linux + Nginx + FastCGI

## 目录结构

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
│  │  ├─ request.h
│  │  └─ response.h
│  ├─ handlers/
│  │  ├─ user_handler.h
│  │  ├─ user_handler.cpp
│  │  ├─ file_handler.h
│  │  └─ file_handler.cpp
│  ├─ services/
│  │  ├─ user_service.h
│  │  ├─ user_service.cpp
│  │  ├─ file_service.h
│  │  └─ file_service.cpp
│  ├─ models/
│  └─ storage/
│     ├─ db/
│     ├─ redis/
│     └─ fastdfs/
└─ tests/
```

## 各层职责

### `main.cpp`

负责程序入口和演示主链。

### `router`

负责按路径和方法分发请求。

### `handlers`

负责接收请求并把结果转换成统一 `Response`。

### `services`

负责真正的业务逻辑，比如：

- 登录
- 上传
- 秒传
- 分享
- 分片上传

### `storage/db`

负责 MySQL 相关逻辑：

- 数据库配置读取
- 数据库统一入口
- MySQL 仓储实现

### `storage/redis`

负责 Redis 相关状态：

- Session
- 分享码缓存
- 分片上传状态
- 文件排行榜分数

### `storage/fastdfs`

负责文件上传与合并抽象。

## 需要你自己修改的配置

你后续最主要改这几个文件：

- `conf/db.conf`
- `conf/redis.conf`
- `conf/fastdfs.conf`

如果你要换真实底层实现，主要改这里：

- `src/storage/redis/redis_client.cpp`
- `src/storage/fastdfs/fastdfs_client.cpp`

## MySQL 相关说明

项目已经接入真实 MySQL。

主要文件：

- `conf/mysql.sql`
- `src/storage/db/mysql_repository.h`
- `src/storage/db/mysql_repository.cpp`

当前数据库相关能力包括：

- 创建用户
- 按用户名查用户
- 创建文件元数据
- 按 MD5 查文件
- 按文件 ID 查文件
- 建立用户和文件关系
- 按用户查文件列表
- 建立分享记录

## Redis 与 FastDFS 当前状态

目前这两个部分是“业务链完整、底层实现可替换”的状态。

也就是说：

- 上层调用关系已经写好
- 配置入口已经留好
- 你后面只要替换客户端实现，不用重写业务层

## 如何编译

当前仓库使用 MSYS2 的 `g++` 编译。

VSCode：

1. `Ctrl + Shift + B`
2. 运行默认任务 `build-fastdfs-demo`
3. 编译产物为 `fastdfs_demo.exe`

如果你想直接命令行编译，核心命令思路就是：

```powershell
g++ -std=c++17 -g -Isrc -I<mysql_include> ... -lmysql -o fastdfs_demo.exe
```

项目里的 `.vscode/tasks.json` 已经写好完整版本。

## 如何学习这个项目

如果你想从“学懂”角度拆这个项目，不要按功能名拆，而要按“依赖关系”拆。

最好的顺序是：

### 第 1 步：先理解程序骨架

先看：

- `src/main.cpp`
- `src/router.h`
- `src/router.cpp`
- `src/http/request.h`
- `src/http/response.h`

你要搞懂的是：

- 请求怎么进来
- 路由怎么分发
- 响应怎么返回

### 第 2 步：再理解用户主链

再看：

- `src/handlers/user_handler.*`
- `src/services/user_service.*`
- `src/models/user.h`

你要搞懂的是：

- 注册做了什么
- 登录做了什么
- token 是在哪里生成的

### 第 3 步：再理解数据库层

再看：

- `src/storage/db/db_config.*`
- `src/storage/db/db.*`
- `src/storage/db/mysql_repository.*`
- `conf/mysql.sql`

你要搞懂的是：

- 配置从哪里来
- 谁在真正执行 SQL
- service 为什么不直接写 SQL

### 第 4 步：再理解文件主链

再看：

- `src/models/file_info.h`
- `src/models/upload_result.h`
- `src/handlers/file_handler.*`
- `src/services/file_service.*`

你要搞懂的是：

- 普通上传怎么走
- 秒传怎么判断
- 文件元数据怎么落 MySQL

### 第 5 步：再理解 Redis 相关能力

再看：

- `src/storage/redis/redis_client.*`

你要搞懂的是：

- token 为什么要放 Redis
- 分享码为什么适合放 Redis
- 分片上传状态为什么适合放 Redis
- 排行榜为什么适合放 Redis

### 第 6 步：再理解 FastDFS 抽象

再看：

- `src/storage/fastdfs/fastdfs_client.*`

你要搞懂的是：

- 为什么上传逻辑不直接写在 service 里
- 为什么要单独抽一个文件存储客户端
- 后面替换成真实 FastDFS 时该改哪里

### 第 7 步：最后看高级业务

最后看：

- 分享
- 转存
- 分片上传
- 排行榜
- 删除

这一步你要重点理解“多个模块怎么协作”。

也就是：

- MySQL 负责什么
- Redis 负责什么
- FastDFS 负责什么
- service 怎么把这些拼起来

## 如果你想一步一步拆解实现，推荐顺序

这是最推荐的拆解顺序：

1. 只保留 `main + router + response`
2. 加 `user_handler + user_service`
3. 加 MySQL
4. 加 `file_handler + file_service`
5. 加秒传判断
6. 加 Redis Session
7. 加分享与转存
8. 加分片上传
9. 加排行榜
10. 最后接真实 FastDFS、真实 Redis、Nginx、FastCGI

这个顺序的原因很重要：

- 先搭骨架，再加数据
- 先完成主链，再补增强功能
- 先学单模块，再学多模块协作

## 配套文档

如果你想继续细拆，可以配合这些文档一起看：

- [学习路线文档](./LEARNING_PLAN.md)
- [第一阶段总览](./docs/01-project-overview.md)
- [MySQL 设计](./docs/04-mysql-design.md)
- [第二阶段总结](./docs/07-second-phase-summary.md)
- [真实 MySQL 接入](./docs/08-real-mysql.md)
- [第三、第四阶段总结](./docs/10-phase-3-4-summary.md)
- [第五阶段总结](./docs/11-phase-5-summary.md)

## 测试文件

可以直接参考这些测试文件理解接口场景：

- `tests/test_user.http`
- `tests/test_file.http`
- `tests/test_auth_and_upload.http`
- `tests/test_phase_5.http`

## 简历描述参考

你后面可以把它整理成这样的简历项目：

`基于 C++ / MySQL / Redis / FastDFS 的云盘后端系统`

可以突出这些点：

- 基于 C++ 完成分层后端架构设计
- 基于 MySQL 实现用户、文件、分享等核心数据持久化
- 基于 Redis 实现 Session、分片状态与排行榜缓存
- 基于 FastDFS 抽象文件上传、秒传和分片合并链路
- 实现分享、转存、分片上传、文件排行等功能

## 当前状态说明

当前代码已经比较接近“完整后端原型”，但还不是最终部署版。

还需要你自己处理的通常是：

- Redis 真实配置
- FastDFS 真实配置
- Linux 部署
- Nginx / FastCGI 接入
- 压测和调优

如果你的目标是“学懂并写进简历”，现在这套代码已经够用了。
