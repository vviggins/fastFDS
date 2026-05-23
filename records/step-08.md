# 第 8 步

- 做什么：把业务逻辑从 handler 再拆到 service。
- 用什么：`src/services/user_service.h/.cpp`、`src/services/file_service.h/.cpp`，以及对应 handler。
- 怎么做：让 handler 只负责接请求和返回结果，真正的业务内容交给 service。
- 为什么：后面接数据库、缓存、文件存储时，service 才是合适的位置，结构会更稳。

