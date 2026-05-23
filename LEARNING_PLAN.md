# FastDFS 简历项目学习路线

## 1. 先说结论

这个项目可以做，而且很适合写进简历，但不适合一上来就直接做完整的 `FastDFS + Nginx + FastCGI + MySQL + Redis + C++` 全家桶。

对零基础来说，正确做法是：

1. 先做一个最小可运行版本。
2. 再逐步增加数据库、登录、文件上传、秒传、分片上传这些功能。
3. 最后再补 Linux 部署、FastDFS、Nginx、压力测试，把它变成真正像简历项目的样子。

我们后面就按“每次只学 2 个文件左右”的节奏推进。

## 2. 项目最终目标

最终我们要完成一个“简化版云盘后端项目”，核心能力包括：

- 用户注册
- 用户登录
- Session 校验
- 文件上传
- 文件列表查询
- 文件删除
- 秒传
- 分片上传
- 分享链接
- Redis 缓存
- MySQL 持久化
- FastDFS 文件存储
- Nginx + FastCGI 部署

## 3. 学习策略

你现在不是直接学“分布式存储”，而是先学“怎么把一个后端项目写出来”。

所以我们分成 4 个阶段：

### 阶段 A：C++ 后端最小骨架

目标：先跑起来，不接 FastDFS，不接 Redis，不做复杂功能。

你会学到：

- 项目目录结构
- `main.cpp` 做什么
- 路由是怎么分发的
- 请求和响应是什么
- 一个接口从收到请求到返回结果的流程

### 阶段 B：数据库和用户系统

目标：先把“注册、登录、用户校验”做出来。

你会学到：

- 表结构设计
- C++ 怎么连 MySQL
- 为什么要封装数据库类
- 登录接口怎么写
- Session 为什么需要 Redis

### 阶段 C：文件系统核心功能

目标：实现上传、查询、删除、秒传。

你会学到：

- 文件元数据是什么
- MD5 为什么能做秒传
- 文件记录怎么落库
- FastDFS 在系统里的职责是什么

### 阶段 D：高级功能和部署

目标：补齐分片上传、分享、部署、压测，让项目能作为简历项目讲清楚。

你会学到：

- 大文件分片上传思路
- Redis 排行榜和分享链接
- Nginx 和 FastCGI 的关系
- Linux 上怎么部署
- 简历上怎么描述亮点

## 4. 推荐的实现路线

为了让你能学懂，我们不直接先写完整版，而是按下面顺序做：

### 第 1 版：本地假数据版

先不用 MySQL、Redis、FastDFS，只用最简单的 C++ 代码把接口流程跑通。

功能：

- `GET /ping`
- `POST /register`
- `POST /login`
- `GET /files`

意义：

- 先学后端代码结构
- 先理解“接口”到底是什么
- 先能跑起来，建立信心

第一阶段完成标准：

- 项目可以编译
- 项目可以运行
- 路由、handler、service、model 的职责清楚
- 能用测试文件模拟访问接口

### 第 2 版：接入 MySQL

把用户和文件信息从“假数据”换成数据库。

功能：

- 用户注册入库
- 用户登录查库
- 文件列表查库

### 第 3 版：接入 Redis

给登录态加 Session。

功能：

- 登录成功生成 token
- token 存 Redis
- 访问文件接口前校验 token

### 第 4 版：接入 FastDFS

让文件真正上传到分布式文件系统。

功能：

- 文件上传到 FastDFS
- 返回 file_id
- 文件记录写入 MySQL

### 第 5 版：高级功能

功能：

- 秒传
- 分片上传
- 分享链接
- 排行榜

### 第 6 版：部署和简历包装

功能：

- Linux 部署文档
- Nginx 配置
- FastCGI 启动方式
- 压测结果
- 简历项目描述

## 13. 第一阶段收口

第一阶段不是做完整云盘，而是把最小后端骨架搭起来。

第一阶段最终交付：

- 可编译、可运行的项目
- 完整分层结构
- 基础测试文件
- 一份能继续往数据库阶段推进的代码骨架

## 5. 整个项目大概会有多少文件

如果按“适合学习、又能写进简历”的版本来做，最终大概会有 **20 到 30 个核心文件**。

下面是一个比较合理的结构。

```text
fastDFS/
├─ README.md
├─ LEARNING_PLAN.md
├─ docs/
│  ├─ 01-project-overview.md
│  ├─ 02-cpp-basics.md
│  ├─ 03-http-and-api.md
│  ├─ 04-mysql-design.md
│  ├─ 05-redis-session.md
│  ├─ 06-fastdfs-integration.md
│  ├─ 07-chunk-upload.md
│  ├─ 08-deploy.md
│  └─ 09-resume-notes.md
├─ src/
│  ├─ main.cpp
│  ├─ router.cpp
│  ├─ router.h
│  ├─ http/
│  │  ├─ request.h
│  │  ├─ response.h
│  │  └─ response.cpp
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
│  ├─ storage/
│  │  ├─ db.h
│  │  ├─ db.cpp
│  │  ├─ redis_client.h
│  │  ├─ redis_client.cpp
│  │  ├─ fastdfs_client.h
│  │  └─ fastdfs_client.cpp
│  ├─ utils/
│  │  ├─ json_helper.h
│  │  ├─ md5.h
│  │  └─ md5.cpp
│  └─ models/
│     ├─ user.h
│     └─ file_info.h
├─ conf/
│  ├─ nginx.conf
│  ├─ fastcgi.conf
│  ├─ mysql.sql
│  └─ redis.conf
└─ tests/
   ├─ test_user.http
   └─ test_file.http
```

## 6. 我们实际第一阶段只写多少文件

虽然最终可能有 20 到 30 个核心文件，但第一阶段我们只做最少的一小部分，控制在 **6 到 8 个文件** 左右。

第一阶段建议文件：

```text
src/
├─ main.cpp
├─ router.h
├─ router.cpp
├─ handlers/
│  ├─ user_handler.h
│  └─ user_handler.cpp
├─ http/
│  ├─ response.h
│  └─ response.cpp
```

如果你完全零基础，我们甚至可以从最简单的 **2 个文件** 开始：

```text
src/
├─ main.cpp
└─ router.h
```

第一步只学：

- `main.cpp` 负责程序入口
- `router.h` 负责声明“有哪些接口”

等你理解了，再加：

- `router.cpp`
- `user_handler.cpp`

这样不会一下子把你压垮。

## 7. 每一步怎么学

后面我们每轮都按这个节奏来：

1. 我先告诉你这 2 个文件在整个项目里的作用。
2. 我带你写这 2 个文件。
3. 我逐行解释关键代码。
4. 你自己改一小部分，我帮你检查。
5. 你理解了，再进入下一组文件。

也就是说，我们不是“把项目一下子写完”，而是“边写边学”。

## 8. 第一阶段的详细拆分

### 第 1 步

文件：

- `src/main.cpp`
- `src/router.h`

学习目标：

- 知道 C++ 程序从哪里开始执行
- 知道路由器是什么
- 知道为什么项目不能把所有代码都写在 `main.cpp`

### 第 2 步

文件：

- `src/router.cpp`
- `src/http/response.h`

学习目标：

- 知道接口如何分发
- 知道响应对象为什么要单独封装

### 第 3 步

文件：

- `src/http/response.cpp`
- `src/handlers/user_handler.h`

学习目标：

- 知道怎么返回 JSON 风格结果
- 知道 handler 在项目中负责什么

### 第 4 步

文件：

- `src/handlers/user_handler.cpp`
- `tests/test_user.http`

学习目标：

- 实现最简单的注册和登录接口
- 学会怎么测试接口

## 9. 后面阶段的文件节奏

后续也保持“每次 2 个文件左右”：

- MySQL 阶段：`db.h` + `db.cpp`
- 用户服务阶段：`user_service.h` + `user_service.cpp`
- 文件服务阶段：`file_handler.h` + `file_handler.cpp`
- Redis 阶段：`redis_client.h` + `redis_client.cpp`
- FastDFS 阶段：`fastdfs_client.h` + `fastdfs_client.cpp`
- MD5 阶段：`md5.h` + `md5.cpp`

## 10. 简历项目应该怎么包装

当我们做完后，这个项目在简历上可以写成：

`基于 C++ / FastCGI / Nginx / FastDFS / MySQL / Redis 的分布式云盘系统`

可以突出这些亮点：

- 基于 C++ 实现用户、文件、分享等核心业务接口
- 基于 MySQL 管理用户信息与文件元数据
- 基于 Redis 实现 Session 与热点数据缓存
- 基于 FastDFS 完成分布式文件存储
- 实现文件秒传、分片上传、分享与转存
- 使用 Nginx + FastCGI 部署并支持高并发访问

## 11. 你现在最应该做什么

你现在不要急着装 FastDFS，也不要急着学 Redis。

第一步只做一件事：

**把项目骨架搭起来，先写 `src/main.cpp` 和 `src/router.h`。**

这是最适合零基础的起点。

## 12. 我们接下来怎么配合

后面你只需要说一句：

`开始第 1 步`

我就会带你做：

- 建目录
- 写 `main.cpp`
- 写 `router.h`
- 逐行解释
- 告诉你每一行为什么这么写

我们就按这个节奏，一步一步把整个项目做完。
