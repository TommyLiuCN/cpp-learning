// ============================================================
// 第12章 · 内存管理
// ============================================================
// 学习要点:
//   1. 栈 vs 堆
//   2. new / delete（手动管理，了解即可）
//   3. 智能指针（C++11，日常首选）
//      - unique_ptr：独占所有权
//      - shared_ptr：共享所有权
//      - weak_ptr：打破循环引用
//   4. RAII 原则
//   5. 移动语义简介
// ============================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Resource {
    std::string name_;
public:
    Resource(const std::string& name) : name_(name) {
        std::cout << "  [分配] " << name_ << "\n";
    }
    ~Resource() {
        std::cout << "  [释放] " << name_ << "\n";
    }
    const std::string& name() const { return name_; }
};

void rawPointerDemo() {
    std::cout << "=== new / delete（不推荐） ===\n";
    Resource* p = new Resource("手动管理");
    // 必须手动 delete，忘记就泄漏，异常时也会泄漏
    delete p;
    // delete p;  // double-free，未定义行为
    // 忘了写 delete p; → 内存泄漏
}

void uniquePtrDemo() {
    std::cout << "\n=== unique_ptr（独占所有权，推荐） ===\n";
    auto p1 = std::make_unique<Resource>("unique_ptr");
    std::cout << "  名称: " << p1->name() << "\n";

    // 不能拷贝，只能移动
    auto p2 = std::move(p1);  // p1 变为 nullptr
    // auto p3 = p1;  // 编译错误！unique_ptr 不可拷贝
    std::cout << "  移动后 p1 " << (p1 ? "有效" : "为空") << "\n";
    std::cout << "  移动后 p2 名称: " << p2->name() << "\n";
    // p2 离开作用域时自动释放资源
}

void sharedPtrDemo() {
    std::cout << "\n=== shared_ptr（共享所有权） ===\n";
    auto p1 = std::make_shared<Resource>("shared_ptr");
    std::cout << "  引用计数: " << p1.use_count() << "\n";  // 1

    {
        auto p2 = p1;  // 拷贝，引用计数 +1
        std::cout << "  拷贝后引用计数: " << p1.use_count() << "\n";  // 2
    }  // p2 离开作用域，引用计数 -1

    std::cout << "  p2 销毁后引用计数: " << p1.use_count() << "\n";  // 1
    // 最后一个 shared_ptr 销毁时释放资源
}

// 循环引用问题演示
struct Node {
    std::string name;
    std::shared_ptr<Node> next;  // 如果互相用 shared_ptr → 循环引用 → 内存泄漏
    // 解决：一个方向用 weak_ptr
    std::weak_ptr<Node> parent;  // weak_ptr 不增加引用计数

    Node(const std::string& n) : name(n) {
        std::cout << "  创建节点: " << name << "\n";
    }
    ~Node() {
        std::cout << "  销毁节点: " << name << "\n";
    }
};

void weakPtrDemo() {
    std::cout << "\n=== weak_ptr（打破循环引用） ===\n";
    auto parent = std::make_shared<Node>("父节点");
    auto child = std::make_shared<Node>("子节点");

    parent->next = child;     // parent 拥有 child
    child->parent = parent;   // child 用 weak_ptr 指向 parent（不拥有）

    // 通过 weak_ptr 访问：必须先 lock()
    if (auto p = child->parent.lock()) {
        std::cout << "  子节点的父: " << p->name << "\n";
    }
}

// RAII 示例：文件或资源的自动管理
class FileGuard {
    std::string filename_;
public:
    explicit FileGuard(const std::string& name) : filename_(name) {
        std::cout << "  打开文件: " << filename_ << "\n";
    }
    ~FileGuard() {
        std::cout << "  关闭文件: " << filename_ << "\n";  // 无论是否异常都会执行
    }
};

int main() {
    rawPointerDemo();
    uniquePtrDemo();
    sharedPtrDemo();
    weakPtrDemo();

    std::cout << "\n=== RAII ===\n";
    {
        FileGuard fg("data.txt");
        // 即使这里抛异常，fg 的析构函数也会被调用 → 文件一定被关闭
        std::cout << "  使用文件...\n";
    }  // fg 析构 → 自动关闭

    std::cout << "\n=== 总结 ===\n";
    std::cout << "优先用 unique_ptr，需要共享时用 shared_ptr\n";
    std::cout << "几乎永远不要用 new/delete，用智能指针 + make_unique/make_shared\n";

    return 0;
}
