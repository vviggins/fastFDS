# 第 3 步

- 做什么：把注册和登录的业务入口单独拆出来。
- 用什么：`src/handlers/user_handler.h`、`src/handlers/user_handler.cpp`。
- 怎么做：新增 `UserHandler`，里面先放 `registerUser()` 和 `loginUser()`。
- 为什么：路由负责分发，handler 负责业务，这样后面接数据库和校验逻辑时结构清楚。

