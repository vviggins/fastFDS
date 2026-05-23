# 第 5 步

- 做什么：把文件相关业务入口加进项目。
- 用什么：`src/handlers/file_handler.h`、`src/handlers/file_handler.cpp`、`src/router.h`、`src/router.cpp`。
- 怎么做：新增 `FileHandler`，让 `/files` 的 `GET` 和 `POST` 分别对应查看和上传。
- 为什么：项目不只是用户系统，还必须有文件系统入口，才能继续往云盘方向发展。

