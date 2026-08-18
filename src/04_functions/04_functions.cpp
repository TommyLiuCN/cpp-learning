// ============================================================
// 第4章 · 函数
// ============================================================
// 学习要点:
//   1. 函数定义与调用
//   2. 值传递 vs 引用传递 vs const 引用
//   3. 函数重载（overload）
//   4. 默认参数
//   5. 内联函数（inline）
//   6. 递归
// ============================================================

#include <iostream>
#include <string>
#include <vector>

// ---- 1. 基本函数 ----
void greet(const std::string& name) {
    std::cout << "你好，" << name << "！\n";
}

// ---- 2. 值传递（拷贝）vs 引用传递（直接操作原变量） ----
void byValue(int x)    { x = 999; }          // 改的是副本
void byRef(int& x)     { x = 999; }          // 改的是原变量
void byConstRef(const std::string& s) {      // 只读引用，避免拷贝大对象
    std::cout << "const ref: " << s << "\n";
    // s = "new";  // 编译错误：不能通过 const 引用修改
}

// ---- 3. 函数重载：同名不同参数列表 ----
int    add(int a, int b)        { return a + b; }
double add(double a, double b)  { return a + b; }
std::string add(const std::string& a, const std::string& b) { return a + b; }

// ---- 4. 默认参数 ----
void printRepeat(const std::string& text, int times = 3) {
    for (int i = 0; i < times; ++i) {
        std::cout << text << " ";
    }
    std::cout << "\n";
}

// ---- 5. 内联函数（适合短小频繁调用的函数） ----
inline int square(int x) { return x * x; }

// ---- 6. 递归 ----
int factorial(int n) {
    if (n <= 1) return 1;        // 基准条件
    return n * factorial(n - 1);  // 递归调用
}

// ---- 7. 返回多个值：用结构化绑定（C++17） ----
std::pair<int, int> minMax(const std::vector<int>& v) {
    int lo = v[0], hi = v[0];
    for (int x : v) {
        if (x < lo) lo = x;
        if (x > hi) hi = x;
    }
    return {lo, hi};
}

int main() {
    greet("小明");

    // 值传递 vs 引用传递
    int val = 1;
    byValue(val);
    std::cout << "byValue 后 val = " << val << "\n";  // 还是 1
    byRef(val);
    std::cout << "byRef 后  val = " << val << "\n";    // 变成 999

    // 重载
    std::cout << "add(3, 4)      = " << add(3, 4) << "\n";
    std::cout << "add(1.5, 2.5)  = " << add(1.5, 2.5) << "\n";
    std::cout << "add(\"Hi\",\" C++\") = " << add(std::string("Hi"), std::string(" C++")) << "\n";

    // 默认参数
    printRepeat("Ha");       // 3 次
    printRepeat("Yo", 5);   // 5 次

    // 内联
    std::cout << "square(7) = " << square(7) << "\n";

    // 递归
    std::cout << "5! = " << factorial(5) << "\n";

    // 结构化绑定
    std::vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6};
    auto [lo, hi] = minMax(nums);
    std::cout << "min = " << lo << ", max = " << hi << "\n";

    return 0;
}