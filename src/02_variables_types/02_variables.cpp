// ============================================================
// 第2章 · 变量与数据类型
// ============================================================
// 学习要点:
//   1. 基本内置类型: int, double, char, bool
//   2. auto 类型推导
//   3. sizeof 运算符
//   4. 类型转换: static_cast
//   5. 常量 const / constexpr
// ============================================================

#include <iostream>
#include <string>

int main() {
    // ---- 1. 基本类型 ----
    int    i = 42;            // 整数（通常 4 字节）
    double d = 3.14;          // 双精度浮点
    float  f = 2.5f;          // 单精度浮点（注意 f 后缀）
    char   c = 'A';           // 单个字符
    bool   b = true;          // 布尔值: true / false
    std::string s = "Hello";  // 字符串（STL，非内置类型）

    std::cout << "int:    " << i << "  sizeof = " << sizeof(int)    << " 字节\n";
    std::cout << "double: " << d << "  sizeof = " << sizeof(double) << " 字节\n";
    std::cout << "float:  " << f << "  sizeof = " << sizeof(float)  << " 字节\n";
    std::cout << "char:   " << c << "  sizeof = " << sizeof(char)   << " 字节\n";
    std::cout << "bool:   " << b << "  sizeof = " << sizeof(bool)   << " 字节\n";

    // ---- 2. auto 类型推导（C++11） ----
    auto x = 100;       // 推导为 int
    auto pi = 3.14159;  // 推导为 double
    auto msg = "OK";    // 推导为 const char*
    std::cout << "\nauto x = " << x << ", pi = " << pi << ", msg = " << msg << "\n";

    // ---- 3. 类型转换 ----
    int a = 7, bb = 2;
    // 错误示范: double result = a / bb;  // 整数除法，结果是 3 不是 3.5
    double result = static_cast<double>(a) / bb;  // 正确：先转再除
    std::cout << "\n7 / 2 = " << result << "\n";

    // ---- 4. 常量 ----
    const int MAX = 100;           // 运行时常量，不可修改
    constexpr int LIMIT = 200;    // 编译时常量（优先用这个）
    // MAX = 101;  // 编译错误：不能修改 const

    std::cout << "MAX = " << MAX << ", LIMIT = " << LIMIT << "\n";

    // ---- 5. 变量命名建议 ----
    // 推荐: camelCase (studentName) 或 snake_case (student_name)
    // 避免: 单字母（循环变量除外）、数字开头、含糊缩写

    return 0;
}