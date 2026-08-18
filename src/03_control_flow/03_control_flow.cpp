// ============================================================
// 第3章 · 控制流 —— if / switch / 循环
// ============================================================
// 学习要点:
//   1. if / else if / else
//   2. switch-case（注意 break）
//   3. for / while / do-while 循环
//   4. break / continue
//   5. 范围 for（range-based for）
// ============================================================

#include <iostream>
#include <vector>

int main() {
    // ==== if / else ====
    int score = 85;
    if (score >= 90) {
        std::cout << "优秀\n";
    } else if (score >= 80) {
        std::cout << "良好\n";
    } else if (score >= 60) {
        std::cout << "及格\n";
    } else {
        std::cout << "不及格\n";
    }

    // C++17 init-statement: 在 if 里初始化变量，作用域限制在 if 块内
    if (int val = 42; val > 0) {
        std::cout << "val = " << val << " 是正数\n";
    }
    // val 在这里不可用

    // ==== switch ====
    int day = 3;
    switch (day) {
        case 1: std::cout << "周一\n"; break;
        case 2: std::cout << "周二\n"; break;
        case 3: std::cout << "周三\n"; break;
        case 4: std::cout << "周四\n"; break;
        case 5: std::cout << "周五\n"; break;
        default: std::cout << "周末\n"; break;
        // 忘记 break 会导致"贯穿"（fall-through），这是常见 bug
    }

    // ==== for 循环 ====
    std::cout << "\nfor 循环: ";
    for (int i = 0; i < 5; ++i) {   // 推荐 ++i 而非 i++
        std::cout << i << " ";
    }
    std::cout << "\n";

    // ==== while 循环 ====
    std::cout << "while 循环: ";
    int n = 5;
    while (n > 0) {
        std::cout << n << " ";
        --n;
    }
    std::cout << "\n";

    // ==== do-while（至少执行一次） ====
    int attempts = 0;
    do {
        ++attempts;
    } while (attempts < 3);
    std::cout << "do-while 执行了 " << attempts << " 次\n";

    // ==== range-based for（C++11） ====
    std::vector<int> nums = {10, 20, 30, 40, 50};
    std::cout << "\n范围 for: ";
    for (const auto& num : nums) {   // const auto& 避免拷贝且不可修改
        std::cout << num << " ";
    }
    std::cout << "\n";

    // ==== break & continue ====
    std::cout << "跳过偶数: ";
    for (int i = 1; i <= 10; ++i) {
        if (i % 2 == 0) continue;   // 跳过本次迭代
        if (i > 7) break;            // 终止整个循环
        std::cout << i << " ";
    }
    std::cout << "\n";

    return 0;
}