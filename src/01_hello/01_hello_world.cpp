// ============================================================
// 第1章 · Hello World —— C++ 程序的最小骨架
// ============================================================
// 编译运行: Ctrl+Shift+B（选择"构建并运行当前文件"）
// 学习要点:
//   1. #include 预处理指令
//   2. main 函数是程序入口
//   3. std::cout 输出 / std::cin 输入
//   4. std::endl 换行 vs '\n'
// ============================================================

#include <iostream> // 输入输出流头文件
#include <string>   // std::string 和 std::getline

int main()
{
    // ---- 1. 最简单的输出 ----
    std::cout << "Hello, World!" << std::endl;

    // ---- 2. 用 << 拼接多个输出 ----
    std::cout << "你好，" << "C++！" << std::endl;

    // ---- 3. 输出变量 ----
    int age = 20;
    std::cout << "我今年 " << age << " 岁" << std::endl;

    // ---- 4. 用户输入 ----
    std::cout << "请输入你的名字: ";
    std::string name;
    std::getline(std::cin, name); // 读取一整行（含空格）
    std::cout << "欢迎，" << name << "！" << std::endl;

    // ---- 5. endl vs '\n' ----
    // std::endl  会刷新缓冲区（稍慢），'\n' 只换行不刷新
    std::cout << "第一行\n第二行\n";

    return 0; // 返回 0 表示程序正常结束
}