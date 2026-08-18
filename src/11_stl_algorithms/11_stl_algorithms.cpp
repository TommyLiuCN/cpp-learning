// ============================================================
// 第11章 · STL 算法与迭代器
// ============================================================
// 学习要点:
//   1. 迭代器：容器与算法之间的桥梁
//   2. 常用算法: sort, find, count, for_each, transform
//   3. 算法 + lambda（C++11）
//   4. remove-erase 惯用法
//   5. 折叠表达式 / 数值算法
// ============================================================

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <iterator>

int main() {
    std::vector<int> nums = {5, 3, 8, 1, 9, 2, 7, 4, 6};

    // ==== 1. sort ====
    std::cout << "=== sort ===\n";
    std::sort(nums.begin(), nums.end());
    std::cout << "升序: ";
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";

    std::sort(nums.begin(), nums.end(), std::greater<int>());  // 降序
    std::cout << "降序: ";
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";

    // ==== 2. find / count ====
    std::cout << "\n=== find & count ===\n";
    auto it = std::find(nums.begin(), nums.end(), 8);
    if (it != nums.end()) {
        std::cout << "找到 8，在位置 " << std::distance(nums.begin(), it) << "\n";
    }
    int cnt = std::count_if(nums.begin(), nums.end(), [](int x) { return x > 5; });
    std::cout << "大于 5 的元素: " << cnt << " 个\n";

    // ==== 3. for_each ====
    std::cout << "\n=== for_each ===\n";
    std::cout << "每个元素: ";
    std::for_each(nums.begin(), nums.end(), [](int x) {
        std::cout << x * x << " ";  // 输出平方
    });
    std::cout << "\n";

    // ==== 4. transform ====
    std::cout << "\n=== transform ===\n";
    std::vector<std::string> words = {"hello", "world", "cpp"};
    std::vector<std::string> upper;
    std::transform(words.begin(), words.end(), std::back_inserter(upper),
        [](std::string s) {
            std::transform(s.begin(), s.end(), s.begin(), ::toupper);
            return s;
        });
    for (const auto& w : upper) std::cout << w << " ";
    std::cout << "\n";

    // ==== 5. remove-erase 惯用法（删除满足条件的元素） ====
    std::cout << "\n=== remove-erase ===\n";
    std::vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8};
    // 删除偶数
    data.erase(
        std::remove_if(data.begin(), data.end(), [](int x) { return x % 2 == 0; }),
        data.end()
    );
    std::cout << "删除偶数后: ";
    for (int x : data) std::cout << x << " ";
    std::cout << "\n";

    // C++20 更简洁: std::erase_if(data, [](int x){ return x % 2 == 0; });

    // ==== 6. 数值算法 ====
    std::cout << "\n=== 数值算法 ===\n";
    std::vector<int> v = {1, 2, 3, 4, 5};
    int sum = std::accumulate(v.begin(), v.end(), 0);
    int product = std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>());
    std::cout << "sum     = " << sum << "\n";      // 15
    std::cout << "product = " << product << "\n";   // 120

    // 前缀和（partial_sum）
    std::vector<int> prefix(v.size());
    std::partial_sum(v.begin(), v.end(), prefix.begin());
    std::cout << "前缀和: ";
    for (int x : prefix) std::cout << x << " ";  // 1 3 6 10 15
    std::cout << "\n";

    // ==== 7. any_of / all_of / none_of ====
    std::cout << "\n=== 条件检查 ===\n";
    std::cout << "存在偶数? " << std::boolalpha
              << std::any_of(v.begin(), v.end(), [](int x){ return x % 2 == 0; }) << "\n";
    std::cout << "全是正数? "
              << std::all_of(v.begin(), v.end(), [](int x){ return x > 0; }) << "\n";

    return 0;
}
