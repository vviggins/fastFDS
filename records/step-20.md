# 第 20 步

- 做什么：修复 VSCode 里大量波浪号和伪报错。
- 用什么：`.vscode/c_cpp_properties.json`、`compile_flags.txt`。
- 怎么做：告诉 IntelliSense 当前编译器、C++ 标准、MSYS2 标准库头文件路径和 MySQL 头文件路径。
- 为什么：代码能编译不代表编辑器知道怎么解析，缺 IntelliSense 配置时就会出现很多假报错。

