# 第 7 步

- 做什么：把 VSCode 编译配置改成可直接使用的 `g++` 方案。
- 用什么：`.vscode/tasks.json`、`.vscode/launch.json`。
- 怎么做：让编译任务直接调用 `g++.exe`，生成 `fastdfs_demo.exe`。
- 为什么：当前机器没有 `cmake`，先用已有工具链把项目跑起来最稳。

