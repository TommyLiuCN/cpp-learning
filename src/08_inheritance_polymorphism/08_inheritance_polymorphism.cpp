// ============================================================
// 第8章 · 继承与多态
// ============================================================
// 学习要点:
//   1. 基类与派生类
//   2. 虚函数（virtual）与多态
//   3. override / final（C++11）
//   4. 纯虚函数与抽象类
//   5. 虚析构函数（重要！）
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// ---- 基类 ----
class Shape {
protected:
    std::string name_;

public:
    explicit Shape(const std::string& name) : name_(name) {}
    virtual ~Shape() = default;  // 虚析构：通过基类指针删除派生类对象时必须有

    const std::string& name() const { return name_; }

    // 纯虚函数：派生类必须实现，Shape 变成抽象类，不能实例化
    virtual double area() const = 0;
    virtual double perimeter() const = 0;

    // 普通虚函数：派生类可以覆盖
    virtual void describe() const {
        std::cout << name_ << "  面积=" << area() << "  周长=" << perimeter() << "\n";
    }
};

// ---- 派生类: Circle ----
class Circle : public Shape {
    double radius_;

public:
    Circle(double r) : Shape("圆形"), radius_(r) {}

    double area() const override { return 3.14159 * radius_ * radius_; }
    double perimeter() const override { return 2 * 3.14159 * radius_; }

    // override 关键字：确保你确实覆盖了基类的虚函数
    // 如果函数签名写错，编译器会报错而不是悄悄变成新的函数
};

// ---- 派生类: Rectangle ----
class Rectangle : public Shape {
    double w_, h_;

public:
    Rectangle(double w, double h) : Shape("矩形"), w_(w), h_(h) {}

    double area() const override { return w_ * h_; }
    double perimeter() const override { return 2 * (w_ + h_); }
};

// ---- final: 禁止再被继承 ----
class Square final : public Rectangle {
public:
    Square(double side) : Rectangle(side, side) {
        name_ = "正方形";
    }
};
// class BigSquare : public Square {};  // 编译错误：Square 是 final 的

int main() {
    // 多态：通过基类指针/引用调用派生类的实现
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(5.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(std::make_unique<Square>(6.0));

    std::cout << "=== 多态演示 ===\n";
    for (const auto& shape : shapes) {
        shape->describe();  // 运行时根据实际类型调用正确的 area()/perimeter()
    }

    // 没有虚函数的后果（对比）
    std::cout << "\n=== 关键提醒 ===\n";
    std::cout << "1. 基类析构函数必须是 virtual，否则通过基类指针 delete 会导致内存泄漏\n";
    std::cout << "2. 派生类覆盖虚函数时加 override，防止签名写错\n";
    std::cout << "3. 纯虚函数(=0)使类成为抽象类，不能直接实例化\n";

    return 0;
}
