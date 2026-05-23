# 第 9 步

- 做什么：把业务结果从字符串升级成数据模型。
- 用什么：`src/models/user.h`、`src/models/file_info.h`，以及对应 service 和 handler。
- 怎么做：service 返回 `User` 和 `FileInfo`，handler 再把对象转成响应内容。
- 为什么：后面接数据库时，本来就应该围绕对象读写，不该一直传裸字符串。

