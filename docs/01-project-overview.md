# 第一阶段总览

## 目标

先做一个最小可运行的 C++ 后端骨架，理解项目分层和请求流转。

## 已完成内容

- `main.cpp` 作为程序入口
- `Router` 作为路由分发器
- `UserHandler` 处理注册和登录
- `FileHandler` 处理文件列表和上传
- `UserService` 和 `FileService` 承担业务逻辑
- `User` 和 `FileInfo` 作为数据模型

## 当前运行方式

- 编译：`Ctrl + Shift + B`
- 调试：`F5`
- 直接运行：`.\fastdfs_demo.exe`

## 第一阶段学完后你应该明白

- 程序从哪里开始
- 请求如何被分发
- handler 和 service 各自做什么
- 为什么要有模型层
- 为什么后面接数据库时不用推倒重来

