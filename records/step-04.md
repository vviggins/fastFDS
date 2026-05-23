# 第 4 步

- 做什么：把路由和注册/登录业务真正连起来。
- 用什么：`src/router.h`、`src/router.cpp`、`src/main.cpp`。
- 怎么做：在 `Router` 里新增 `handle()`，根据路径和方法调用 `UserHandler`。
- 为什么：请求进来后必须有人分发到具体业务，不然路由只是摆设。

