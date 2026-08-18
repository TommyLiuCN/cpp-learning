// ============================================================
// 第9章 · 模板（Templates）
// ============================================================
// 学习要点:
//   1. 函数模板
//   2. 类模板
//   3. 模板特化
//   4. 可变参数模板（C++11）
//   5. concepts 约束（C++20 简介）
// ============================================================

#include <iostream>
#include <string>
#include <vector>

// ---- 1. 函数模板：一份代码适用于多种类型 ----
template <typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

// ---- 2. 类模板 ----
template <typename T>
class Stack {
    std::vector<T> data_;

public:
    void push(const T& item) { data_.push_back(item); }
    void push(T&& item)      { data_.push_back(std::move(item)); }

    T pop() {
        if (data_.empty()) throw std::runtime_error("栈为空");
        T top = std::move(data_.back());
        data_.pop_back();
        return top;
    }

    const T& peek() const {
        if (data_.empty()) throw std::runtime_error("栈为空");
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }
};

// ---- 3. 模板特化：为特定类型提供定制实现 ----
template <>
class Stack<bool> {
    // 用 bitset 优化存储（示例简化为普通 vector）
    std::vector<bool> data_;
public:
    void push(bool b) { data_.push_back(b); }
    bool pop() {
        bool val = data_.back();
        data_.pop_back();
        return val;
    }
    bool empty() const { return data_.empty(); }
};

// ---- 4. 多类型参数模板 ----
template <typename Key, typename Value>
struct Pair {
    Key first;
    Value second;
    void print() const {
        std::cout << "(" << first << ", " << second << ")";
    }
};

// ---- 5. 可变参数模板（C++11） ----
// 递归终止
void printAll() { std::cout << "\n"; }

template <typename T, typename... Args>
void printAll(const T& first, const Args&... rest) {
    std::cout << first;
    if constexpr (sizeof...(rest) > 0) std::cout << ", ";
    printAll(rest...);
}

int main() {
    // 函数模板：编译器自动推导类型
    std::cout << "maximum(3, 7)      = " << maximum(3, 7) << "\n";
    std::cout << "maximum(3.14, 2.71) = " << maximum(3.14, 2.71) << "\n";
    std::cout << "maximum(\"abc\",\"xyz\") = " << maximum(std::string("abc"), std::string("xyz")) << "\n";

    // 类模板
    std::cout << "\n=== Stack<int> ===\n";
    Stack<int> intStack;
    intStack.push(10);
    intStack.push(20);
    intStack.push(30);
    std::cout << "peek: " << intStack.peek() << "\n";
    std::cout << "pop:  " << intStack.pop() << "\n";
    std::cout << "pop:  " << intStack.pop() << "\n";

    std::cout << "\n=== Stack<string> ===\n";
    Stack<std::string> strStack;
    strStack.push("Hello");
    strStack.push("World");
    std::cout << "pop: " << strStack.pop() << "\n";

    // 多类型参数
    std::cout << "\n=== Pair ===\n";
    Pair<std::string, int> p{"年龄", 25};
    p.print(); std::cout << "\n";

    // 可变参数模板
    std::cout << "\n=== 可变参数模板 ===\n";
    printAll(1, "hello", 3.14, true);

    return 0;
}
