// ============================================================
// 第10章 · STL 容器
// ============================================================
// 学习要点:
//   1. 序列容器: vector, deque, list
//   2. 关联容器: set, map（有序，红黑树）
//   3. 无序容器: unordered_set, unordered_map（哈希表）
//   4. 容器适配器: stack, queue, priority_queue
//   5. 如何选择容器
// ============================================================

#include <iostream>
#include <vector>
#include <deque>
#include <list>
#include <set>
#include <map>
#include <unordered_map>
#include <stack>
#include <queue>
#include <string>

int main() {
    // ==== 1. vector：连续内存，随机访问 O(1)，尾部插入 O(1) ====
    std::cout << "=== vector ===\n";
    std::vector<int> vec = {3, 1, 4, 1, 5};
    vec.push_back(9);
    vec.emplace_back(2);   // 原地构造，避免临时对象
    for (int x : vec) std::cout << x << " ";
    std::cout << "  (size=" << vec.size() << ")\n";

    // ==== 2. deque：双端队列，头尾插入 O(1) ====
    std::cout << "\n=== deque ===\n";
    std::deque<int> dq = {2, 3, 4};
    dq.push_front(1);    // vector 做不到
    dq.push_back(5);
    for (int x : dq) std::cout << x << " ";
    std::cout << "\n";

    // ==== 3. list：双向链表，任意位置插入 O(1) ====
    std::cout << "\n=== list ===\n";
    std::list<std::string> names = {"Alice", "Charlie", "Bob"};
    names.sort();  // list 有自己的 sort（链表排序）
    for (const auto& n : names) std::cout << n << " ";
    std::cout << "\n";

    // ==== 4. set：有序集合，自动去重 ====
    std::cout << "\n=== set ===\n";
    std::set<int> s = {5, 3, 1, 4, 1, 5};  // 重复元素被忽略
    for (int x : s) std::cout << x << " ";  // 输出: 1 3 4 5
    std::cout << "\n查找 3: " << (s.count(3) ? "存在" : "不存在") << "\n";

    // ==== 5. map：有序键值对 ====
    std::cout << "\n=== map ===\n";
    std::map<std::string, int> ages = {
        {"小明", 20}, {"小红", 22}, {"小刚", 21}
    };
    ages["小华"] = 19;  // 插入
    for (const auto& [name, age] : ages) {  // C++17 结构化绑定
        std::cout << name << ": " << age << "\n";
    }

    // map 的安全查找
    if (auto it = ages.find("小明"); it != ages.end()) {
        std::cout << "找到了: " << it->first << " = " << it->second << "\n";
    }

    // ==== 6. unordered_map：哈希表，平均 O(1) 查找 ====
    std::cout << "\n=== unordered_map ===\n";
    std::unordered_map<std::string, int> wordCount;
    for (const auto& word : {"hello", "world", "hello", "cpp", "hello"}) {
        wordCount[word]++;
    }
    for (const auto& [word, count] : wordCount) {
        std::cout << word << ": " << count << "\n";
    }

    // ==== 7. 容器适配器 ====
    std::cout << "\n=== stack (LIFO) ===\n";
    std::stack<int> stk;
    stk.push(1); stk.push(2); stk.push(3);
    while (!stk.empty()) {
        std::cout << stk.top() << " ";
        stk.pop();  // 输出: 3 2 1
    }
    std::cout << "\n";

    std::cout << "\n=== priority_queue (最大堆) ===\n";
    std::priority_queue<int> pq;
    for (int x : {3, 1, 4, 1, 5, 9}) pq.push(x);
    while (!pq.empty()) {
        std::cout << pq.top() << " ";
        pq.pop();  // 输出: 9 5 4 3 1 1
    }
    std::cout << "\n";

    // ==== 选择建议 ====
    std::cout << "\n=== 容器选择速查 ===\n";
    std::cout << "需要随机访问 → vector\n";
    std::cout << "频繁头部插入 → deque\n";
    std::cout << "频繁中间插入删除 → list\n";
    std::cout << "需要有序+去重 → set / map\n";
    std::cout << "最快查找(不关心顺序) → unordered_set / unordered_map\n";
    std::cout << "默认首选 → vector（缓存友好，性能通常最好）\n";

    return 0;
}
