// ============================================================
// 第6章 · 指针与引用
// ============================================================
// 学习要点:
//   1. 指针基础：取地址 &  解引用 *
//   2. nullptr（C++11 替代 NULL）
//   3. 引用：变量的别名
//   4. 指针 vs 引用的区别
//   5. 指针算术
//   6. 函数指针（简介）
// ============================================================

#include <iostream>
#include <string>

void swapByPointer(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void swapByRef(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}

int main() {
    // ==== 1. 指针基础 ====
    int x = 42;
    int* ptr = &x;             // ptr 存储 x 的地址
    std::cout << "x 的值:     " << x   << "\n";
    std::cout << "x 的地址:   " << &x  << "\n";
    std::cout << "ptr 的值:   " << ptr  << "\n";
    std::cout << "*ptr 解引用: " << *ptr << "\n";  // 通过指针访问值

    *ptr = 100;                // 通过指针修改 x
    std::cout << "修改后 x = " << x << "\n";        // 100

    // ==== 2. nullptr（C++11） ====
    int* p = nullptr;          // 空指针，明确表示"不指向任何对象"
    // int* bad = NULL;        // 避免用 NULL（它本质是 0，类型不安全）
    if (p == nullptr) {
        std::cout << "\np 是空指针\n";
    }

    // 使用指针前必须检查是否为空
    // *p = 1;  // 未定义行为！解引用空指针

    // ==== 3. 引用 ====
    int a = 10;
    int& ref = a;              // ref 是 a 的别名，必须在声明时初始化
    ref = 20;                  // 通过引用修改 a
    std::cout << "\na = " << a << ", ref = " << ref << "\n";  // 都是 20

    // 引用一旦绑定不能改绑（和指针不同）
    int b = 30;
    // &ref = b;  // 编译错误！引用不能重新绑定

    // ==== 4. 指针 vs 引用 ====
    // 指针: 可以为空，可以改变指向，需要解引用，可以有指针算术
    // 引用: 不能为空，不能改绑，直接使用，语法更安全
    // 日常建议: 优先用引用，需要"可能为空"或"改变指向"时用指针

    // ==== 5. 两种 swap 的对比 ====
    int m = 1, n = 2;
    std::cout << "\nswap 前: m=" << m << ", n=" << n << "\n";
    swapByPointer(&m, &n);     // 传地址
    std::cout << "指针 swap 后: m=" << m << ", n=" << n << "\n";
    swapByRef(m, n);           // 传引用（语法更干净）
    std::cout << "引用 swap 后: m=" << m << ", n=" << n << "\n";

    // ==== 6. const 指针 ====
    int val = 100;
    const int* p1 = &val;       // 指向 const int：不能通过 p1 改值
    int* const p2 = &val;       // const 指针：不能改指向
    const int* const p3 = &val; // 既不能改值也不能改指向
    // *p1 = 200;  // 错误
    // p2 = nullptr;  // 错误
    std::cout << "\nconst 指针: *p1=" << *p1 << ", *p2=" << *p2 << ", *p3=" << *p3 << "\n";

    // ==== 7. 指针算术（主要用于 C 风格数组遍历） ====
    int arr[] = {10, 20, 30, 40, 50};
    int* ap = arr;  // 数组名退化为首元素指针
    std::cout << "\n指针遍历数组: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << *(ap + i) << " ";  // 等价于 arr[i]
    }
    std::cout << "\n";

    return 0;
}