# 第 22 步

- 做什么：完成第三、第四阶段的核心代码链路。
- 用什么：`request`、`redis_client`、`fastdfs_client`、`auth_result`、`upload_result`，以及重构后的 handler/service/db。
- 怎么做：登录生成 token，文件接口按 token 鉴权；上传先查 MD5，命中则秒传，否则走 FastDFS 客户端并落库，再绑定用户文件关系。
- 为什么：这样第三阶段的 Session 和第四阶段的上传/秒传/文件归属关系才真正落到代码链路里。

