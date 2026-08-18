// ============================================================
// 第5章 · 数组与字符串
// ============================================================
// 学习要点:
//   1. C 风格数组（固定大小，了解即可）
//   2. std::array（推荐：固定大小 + 边界检查）
//   3. std::vector（推荐：动态大小，日常首选）
//   4. std::string 常用操作
//   5. 多维数组
// ============================================================

#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <algorithm>

int main() {
    // ==== 1. C 风格数组（不推荐，了解即可） ====
    int c_arr[5] = {10, 20, 30, 40, 50};
    // 没有边界检查，越界访问是未定义行为！
    // 没有 .size()，需要手动记长度
    std::cout << "C 数组: ";
    for (int i = 0; i < 5; ++i) std::cout << c_arr[i] << " ";
    std::cout << "\n";

    // ==== 2. std::array（C++11，固定大小） ====
    std::array<int, 5> arr = {1, 2, 3, 4, 5};
    std::cout << "std::array 大小: " << arr.size() << "\n";
    std::cout << "第一个: " << arr.front() << ", 最后一个: " << arr.back() << "\n";
    // arr.at(i) 会做边界检查，越界抛 std::out_of_range
    try {
        arr.at(10);  // 越界！
    } catch (const std::out_of_range& e) {
        std::cout << "捕获异常: " << e.what() << "\n";
    }

    // ==== 3. std::vector（动态数组，日常首选） ====
    std::vector<int> vec = {5, 3, 1, 4, 2};
    vec.push_back(6);         // 尾部添加
    vec.emplace_back(7);      // 原地构造，效率更高

    std::cout << "\nvector 排序前: ";
    for (int x : vec) std::cout << x << " ";
    std::cout << "\n";

    std::sort(vec.begin(), vec.end());  // 排序

    std::cout << "vector 排序后: ";
    for (int x : vec) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "size = " << vec.size()
              << ", capacity = " << vec.capacity() << "\n";

    // ==== 4. std::string ====
    std::string s = "Hello, C++!";
    std::cout << "\n字符串: " << s << "\n";
    std::cout << "长度: " << s.length() << "\n";
    std::cout << "子串: " << s.substr(0, 5) << "\n";         // "Hello"
    std::cout << "查找 'C++': 位置 " << s.find("C++") << "\n";

    // 字符串拼接
    std::string greeting = "你好" + std::string("，世界！");
    std::cout << greeting << "\n";

    // 字符串与数字互转（C++11）
    int num = std::stoi("42");             // string → int
    std::string numStr = std::to_string(3.14);  // double → string
    std::cout << "stoi(\"42\") = " << num << "\n";
    std::cout << "to_string(3.14) = " << numStr << "\n";

    // ==== 5. 二维 vector（动态矩阵） ====
    int rows = 3, cols = 4;
    std::vector<std::vector<int>> matrix(rows, std::vector<int>(cols, 0));
    // 填充
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            matrix[i][j] = i * cols + j;

    std::cout << "\n3x4 矩阵:\n";
    for (const auto& row : matrix) {
        for (int val : row) std::cout << val << "\t";
        std::cout << "\n";
    }

    return 0;
}