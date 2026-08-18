// ============================================================
// 第13章 · 现代 C++ 特性（C++11/14/17/20 精选）
// ============================================================
// 学习要点:
//   1. Lambda 表达式
//   2. 结构化绑定（C++17）
//   3. std::optional（C++17）
//   4. std::variant（C++17）
//   5. std::string_view（C++17）
//   6. 移动语义与右值引用
//   7. constexpr / consteval（C++20）
//   8. 三路比较 <=>（C++20 简介）
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <optional>
#include <variant>
#include <string_view>
#include <tuple>
#include <map>

// ==== 1. Lambda 表达式 ====
void lambdaDemo() {
    std::cout << "=== Lambda ===\n";
    // 基本语法: [捕获](参数) -> 返回类型 { 函数体 }
    auto add = [](int a, int b) { return a + b; };
    std::cout << "add(3, 4) = " << add(3, 4) << "\n";

    // 捕获外部变量
    int factor = 10;
    auto multiply = [factor](int x) { return x * factor; };  // 值捕获
    std::cout << "multiply(5) = " << multiply(5) << "\n";

    auto increment = [&factor](int x) { factor += x; };  // 引用捕获
    increment(5);
    std::cout << "factor = " << factor << "\n";

    // lambda + 算法
    std::vector<int> nums = {5, 2, 8, 1, 9, 3};
    std::sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });
    std::cout << "降序: ";
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";

    // 泛型 lambda（C++14）
    auto print = [](const auto& val) { std::cout << val << " "; };
    print(42); print(3.14); print("hello");
    std::cout << "\n";
}

// ==== 2. 结构化绑定（C++17） ====
void structuredBindingDemo() {
    std::cout << "\n=== 结构化绑定 ===\n";

    // 解构 pair/tuple
    auto [name, age] = std::make_pair(std::string("小明"), 20);
    std::cout << name << " 今年 " << age << " 岁\n";

    // 解构 map
    std::map<std::string, int> scores = {{"数学", 95}, {"英语", 88}};
    for (const auto& [subject, score] : scores) {
        std::cout << subject << ": " << score << "\n";
    }

    // 解构 struct
    struct Point { double x, y; };
    Point p{3.0, 4.0};
    auto [x, y] = p;
    std::cout << "点: (" << x << ", " << y << ")\n";
}

// ==== 3. std::optional（C++17）—— 优雅处理"可能没有值" ====
std::optional<int> findIndex(const std::vector<int>& v, int target) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i] == target) return static_cast<int>(i);
    }
    return std::nullopt;  // 没找到
}

void optionalDemo() {
    std::cout << "\n=== std::optional ===\n";
    std::vector<int> data = {10, 20, 30, 40};

    if (auto idx = findIndex(data, 30); idx.has_value()) {
        std::cout << "找到 30，在位置 " << idx.value() << "\n";
    }
    if (auto idx = findIndex(data, 99); !idx) {
        std::cout << "没找到 99\n";
    }
}

// ==== 4. std::variant（C++17）—— 类型安全的 union ====
void variantDemo() {
    std::cout << "\n=== std::variant ===\n";
    std::variant<int, double, std::string> val;

    val = 42;
    std::cout << "int: " << std::get<int>(val) << "\n";

    val = 3.14;
    std::cout << "double: " << std::get<double>(val) << "\n";

    val = "hello";
    std::cout << "string: " << std::get<std::string>(val) << "\n";

    // 用 visit 处理所有可能的类型
    std::visit([](const auto& v) {
        std::cout << "当前值: " << v << "\n";
    }, val);
}

// ==== 5. std::string_view（C++17）—— 只读视图，零拷贝 ====
void processSV(std::string_view sv) {  // 不拷贝字符串
    std::cout << "string_view: " << sv << " (长度=" << sv.length() << ")\n";
}

void stringViewDemo() {
    std::cout << "\n=== std::string_view ===\n";
    processSV("C 风格字符串");           // const char* 直接用
    std::string s = "std::string";
    processSV(s);                        // string 也能用
    processSV(s.substr(0, 10));          // 子串也行
}

// ==== 6. 移动语义简介 ====
class Buffer {
    int* data_;
    std::size_t size_;
public:
    explicit Buffer(std::size_t n) : size_(n), data_(new int[n]()) {
        std::cout << "  构造 Buffer(" << n << ")\n";
    }
    ~Buffer() { delete[] data_; }

    // 移动构造函数：窃取资源，不拷贝
    Buffer(Buffer&& other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
        std::cout << "  移动构造\n";
    }

    // 移动赋值
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    // 禁止拷贝（大对象拷贝太昂贵）
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    std::size_t size() const { return size_; }
};

void moveDemo() {
    std::cout << "\n=== 移动语义 ===\n";
    Buffer b1(1000);
    Buffer b2 = std::move(b1);  // 移动，不是拷贝
    std::cout << "  b1.size() = " << b1.size() << " (已被掏空)\n";
    std::cout << "  b2.size() = " << b2.size() << " (获得了资源)\n";
}

int main() {
    lambdaDemo();
    structuredBindingDemo();
    optionalDemo();
    variantDemo();
    stringViewDemo();
    moveDemo();

    std::cout << "\n=== 一句话总结 ===\n";
    std::cout << "lambda 代替函数对象，optional 代替哨兵值\n";
    std::cout << "string_view 避免不必要的字符串拷贝\n";
    std::cout << "移动语义让大对象传递零开销\n";

    return 0;
}
