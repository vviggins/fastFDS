# 第 10 步

- 做什么：把结果从字符串继续提升为对象思维。
- 用什么：`src/models/user.h`、`src/models/file_info.h`、对应 service 和 handler。
- 怎么做：service 返回模型对象，handler 负责把对象转成响应内容。
- 为什么：后面接数据库、缓存、文件系统时，数据对象会比裸字符串更稳定。

