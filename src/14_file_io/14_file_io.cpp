// ============================================================
// 第14章 · 文件 I/O
// ============================================================
// 学习要点:
//   1. 文件读写: ifstream / ofstream / fstream
//   2. 文本文件逐行读取
//   3. 二进制文件读写
//   4. stringstream：字符串当作流来处理
//   5. 文件系统库（C++17）简介
// ============================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <filesystem>  // C++17

namespace fs = std::filesystem;

// ==== 1. 写入文本文件 ====
void writeTextFile(const std::string& filename) {
    std::ofstream ofs(filename);
    if (!ofs) {
        std::cerr << "无法打开文件: " << filename << "\n";
        return;
    }
    ofs << "姓名,年龄,城市\n";
    ofs << "小明,20,北京\n";
    ofs << "小红,22,上海\n";
    ofs << "小刚,21,广州\n";
    std::cout << "写入完成: " << filename << "\n";
}

// ==== 2. 逐行读取文本文件 ====
void readTextFile(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs) {
        std::cerr << "无法打开文件: " << filename << "\n";
        return;
    }

    std::cout << "\n逐行读取:\n";
    std::string line;
    while (std::getline(ifs, line)) {
        std::cout << "  " << line << "\n";
    }
}

// ==== 3. 解析 CSV ====
struct Record {
    std::string name;
    int age;
    std::string city;
};

std::vector<Record> parseCSV(const std::string& filename) {
    std::ifstream ifs(filename);
    std::vector<Record> records;
    std::string line;

    // 跳过表头
    std::getline(ifs, line);

    while (std::getline(ifs, line)) {
        std::istringstream ss(line);  // 把一行当作流来解析
        Record r;
        std::getline(ss, r.name, ',');
        std::string ageStr;
        std::getline(ss, ageStr, ',');
        r.age = std::stoi(ageStr);
        std::getline(ss, r.city, ',');
        records.push_back(std::move(r));
    }
    return records;
}

// ==== 4. 二进制文件 ====
void binaryFileDemo(const std::string& filename) {
    // 写入二进制
    {
        std::ofstream ofs(filename, std::ios::binary);
        double values[] = {3.14, 2.71, 1.41, 1.73};
        ofs.write(reinterpret_cast<const char*>(values), sizeof(values));
        std::cout << "\n二进制写入 " << sizeof(values) << " 字节\n";
    }

    // 读取二进制
    {
        std::ifstream ifs(filename, std::ios::binary);
        double values[4];
        ifs.read(reinterpret_cast<char*>(values), sizeof(values));
        std::cout << "二进制读取: ";
        for (double v : values) std::cout << v << " ";
        std::cout << "\n";
    }
}

// ==== 5. stringstream：把字符串当流 ====
void stringStreamDemo() {
    std::cout << "\n=== stringstream ===\n";

    // 数字 → 字符串
    std::ostringstream oss;
    oss << "结果: " << 42 << " / " << 7.0 << " = " << (42 / 7.0);
    std::cout << oss.str() << "\n";

    // 字符串 → 数字
    std::istringstream iss("100 3.14 hello");
    int n; double d; std::string s;
    iss >> n >> d >> s;
    std::cout << "解析: n=" << n << ", d=" << d << ", s=" << s << "\n";
}

// ==== 6. C++17 文件系统 ====
void filesystemDemo() {
    std::cout << "\n=== C++17 filesystem ===\n";

    fs::path current = fs::current_path();
    std::cout << "当前目录: " << current << "\n";

    // 遍历当前目录
    std::cout << "文件列表:\n";
    for (const auto& entry : fs::directory_iterator(current)) {
        std::cout << "  " << (entry.is_directory() ? "[DIR] " : "[FILE]")
                  << entry.path().filename().string() << "\n";
    }
}

int main() {
    const std::string filename = "test_data.csv";
    const std::string binFile  = "test_data.bin";

    // 文本文件
    writeTextFile(filename);
    readTextFile(filename);

    // CSV 解析
    auto records = parseCSV(filename);
    std::cout << "\n解析结果:\n";
    for (const auto& r : records) {
        std::cout << "  " << r.name << ", " << r.age << "岁, " << r.city << "\n";
    }

    // 二进制文件
    binaryFileDemo(binFile);

    // stringstream
    stringStreamDemo();

    // filesystem
    filesystemDemo();

    // 清理临时文件
    fs::remove(filename);
    fs::remove(binFile);

    return 0;
}
