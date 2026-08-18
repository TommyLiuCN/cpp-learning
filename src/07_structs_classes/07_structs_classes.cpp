// ============================================================
// 第7章 · 结构体与类
// ============================================================
// 学习要点:
//   1. struct（默认 public）
//   2. class（默认 private）+ 封装
//   3. 构造函数 / 析构函数
//   4. 初始化列表
//   5. this 指针
//   6. 运算符重载
//   7. 友元（friend）简介
// ============================================================

#include <iostream>
#include <string>
#include <cmath>

// ---- struct：所有成员默认 public ----
struct Point {
    double x = 0.0;   // C++11 默认初始化
    double y = 0.0;

    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

// ---- class：封装 + 构造/析构 ----
class BankAccount {
private:
    std::string owner_;
    double balance_;

public:
    // 构造函数（初始化列表，效率更高）
    BankAccount(const std::string& owner, double initial = 0.0)
        : owner_(owner), balance_(initial)
    {
        std::cout << "[构造] " << owner_ << " 的账户创建，余额: " << balance_ << "\n";
    }

    // 析构函数（对象销毁时调用，用于释放资源）
    ~BankAccount() {
        std::cout << "[析构] " << owner_ << " 的账户已关闭\n";
    }

    // getter（const 成员函数：承诺不修改对象状态）
    const std::string& owner() const { return owner_; }
    double balance() const { return balance_; }

    // 存款
    void deposit(double amount) {
        if (amount <= 0) {
            std::cout << "存款金额必须为正\n";
            return;
        }
        balance_ += amount;
        std::cout << "存入 " << amount << "，余额: " << balance_ << "\n";
    }

    // 取款
    bool withdraw(double amount) {
        if (amount > balance_) {
            std::cout << "余额不足！当前余额: " << balance_ << "\n";
            return false;
        }
        balance_ -= amount;
        std::cout << "取出 " << amount << "，余额: " << balance_ << "\n";
        return true;
    }

    // 运算符重载: +=
    BankAccount& operator+=(double amount) {
        deposit(amount);
        return *this;
    }

    // 运算符重载: 输出
    friend std::ostream& operator<<(std::ostream& os, const BankAccount& acc) {
        os << "[账户] " << acc.owner_ << " 余额: " << acc.balance_;
        return os;
    }
};

int main() {
    // ==== struct 使用 ====
    std::cout << "=== Point 结构体 ===\n";
    Point p1{3.0, 4.0};   // 聚合初始化
    Point p2{0.0, 0.0};
    std::cout << "p1 到 p2 的距离: " << p1.distanceTo(p2) << "\n\n";

    // ==== class 使用 ====
    std::cout << "=== BankAccount 类 ===\n";
    {
        BankAccount acc("小明", 1000.0);  // 构造函数
        acc.deposit(500.0);
        acc.withdraw(200.0);
        acc += 300.0;                     // 运算符重载
        std::cout << acc << "\n";         // operator<<
    }  // acc 在这里析构

    std::cout << "\n作用域结束，析构函数已调用\n";

    // ==== const 对象 ====
    std::cout << "\n=== const 对象 ===\n";
    const Point origin{0.0, 0.0};
    // origin.x = 1.0;  // 错误：const 对象不能修改
    std::cout << "origin: (" << origin.x << ", " << origin.y << ")\n";

    return 0;
}