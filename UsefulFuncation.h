//  添加一些关于字符串的操作函数
// Created by Admin on 2026/12/26.
//
#include <string>
#include  <vector>
#include <format>
#include <chrono>
#include <fstream>
#include <string>
#include <iterator>

// split()
// 分割字符串 rootString是输入字符串，splitSymbol是分割符号
// 如rootString="12 23 34",splitSymbol=" " -> split() -> "12","23","34"
std::vector<std::string> split(std::string rootSring,std::string splitSymbol) {
    std::vector<std::string> result;
    if (splitSymbol.empty()) {
        result.push_back(rootSring);
        return result;
    }
    size_t start = 0;
    size_t pos;
    while ((pos = rootSring.find(splitSymbol, start)) != std::string::npos) {
        result.push_back(rootSring.substr(start, pos - start));
        start = pos + splitSymbol.length();
    }
    result.push_back(rootSring.substr(start));
    return result;
}
std::string getNowTime() {
    auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    auto local_now = std::chrono::zoned_time{std::chrono::current_zone(), now};
    std::string s = std::format("[{:%Y/%m/%d|%H:%M:%S}]", local_now);
    return s;
}
//未验证
void replace_in_file(const std::string& path,
                     const std::string& from,
                     const std::string& to) {
    // 1. 读取整个文件
    std::ifstream in(path);
    std::string content((std::istreambuf_iterator<char>(in)),
                         std::istreambuf_iterator<char>());
    in.close();

    // 2. 在内存中循环替换所有匹配项
    size_t pos = 0;
    while ((pos = content.find(from, pos)) != std::string::npos) {
        content.replace(pos, from.length(), to);
        pos += to.length();   // 避免重复替换同一位置
    }

    // 3. 写回文件
    std::ofstream out(path);
    out << content;
}