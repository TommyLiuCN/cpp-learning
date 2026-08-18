# C++ 学习项目

按章节组织的 C++ 学习练习，从基础到进阶，每章独立可运行。

## 项目结构

```
src/
├── 01_hello/                    # Hello World、输入输出
├── 02_variables_types/          # 变量、数据类型、类型转换
├── 03_control_flow/             # if/switch/循环
├── 04_functions/                # 函数、重载、递归、引用传参
├── 05_arrays_strings/           # 数组、vector、string
├── 06_pointers_references/      # 指针与引用
├── 07_structs_classes/          # 结构体、类、构造/析构、运算符重载
├── 08_inheritance_polymorphism/ # 继承、虚函数、多态
├── 09_templates/                # 函数模板、类模板、可变参数模板
├── 10_stl_containers/           # vector/map/set/deque 等容器
├── 11_stl_algorithms/           # sort/find/accumulate 等算法
├── 12_memory_management/        # 智能指针、RAII、移动语义
├── 13_modern_cpp/               # Lambda、optional、variant、string_view
└── 14_file_io/                  # 文件读写、stringstream、filesystem
```

## 快速开始

### 前置条件

- **CMake 3.20+**
- **Visual Studio 2022**（含 C++ 桌面开发工作负载）

### 构建并运行

1. 在 VS Code 中打开项目文件夹
2. 按 `Ctrl+Shift+P` → **CMake: Configure**（选择 "默认配置" preset）
3. 打开你想学习的 `.cpp` 文件，按 `Ctrl+Shift+B` 即可编译并运行

### 手动构建（命令行）

```bash
cmake --preset default
cmake --build build --config Debug
# 运行某个练习
build/bin/01_hello/01_hello_world.exe
```

## 学习路线建议

| 阶段 | 章节 | 说明 |
|------|------|------|
| **入门** | 01-05 | 语法基础，能写简单程序 |
| **核心** | 06-08 | 指针、类、继承——C++ 的灵魂 |
| **进阶** | 09-12 | 模板、STL、内存管理 |
| **现代** | 13-14 | C++11/17/20 新特性，写出现代风格的代码 |

## 练习建议

每个文件顶部都有「学习要点」注释。建议：
1. 先通读代码和注释
2. 自己动手修改、实验
3. 试着在每个文件末尾增加自己的练习代码
4. 遇到不理解的语法，搜索 cppreference.com

## 推荐资源

- [cppreference.com](https://zh.cppreference.com/) — 最权威的 C++ 参考
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/) — 官方最佳实践
- 《C++ Primer》（第5版）— 经典教材，配合本项目食用效果更佳
