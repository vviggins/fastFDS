# 第三、第四阶段完成说明

## 第三阶段已完成的代码能力

- 登录生成 token
- Session 写入 Redis 客户端抽象
- 文件接口按 token 校验用户身份

## 第四阶段已完成的代码能力

- 文件上传走 FastDFS 客户端抽象
- 先按 MD5 查重，命中则走秒传逻辑
- 文件元数据落到 MySQL
- 用户文件关系写入 `user_files`
- 按当前用户查询自己的文件列表

## 当前哪些部分还是配置位

- Redis 真实连接参数：`conf/redis.conf`
- FastDFS 真实连接参数：`conf/fastdfs.conf`

## 当前哪些代码是可替换的底层实现

- `src/storage/redis_client.cpp`
- `src/storage/fastdfs_client.cpp`

也就是说，后续你只需要改配置和底层客户端实现，不需要再重写业务层。

