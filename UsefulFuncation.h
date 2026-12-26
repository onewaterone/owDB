//  添加一些关于字符串的操作函数
// Created by Admin on 2026/12/26.
//
#include <string>
#include <vector>
#include <format>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <iterator>
#include <filesystem>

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

//获取当前时间并以[%Y/%m/%d|%H:%M:%S]输出
std::string getNowTime() {
    auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    auto local_now = std::chrono::zoned_time{std::chrono::current_zone(), now};
    std::string s = std::format("[{:%Y_%m_%d %H_%M_%S}]", local_now);
    return s;
}

//遍历某个目录并过滤出匹配项
std::vector<std::filesystem::path> getFiles(std::filesystem::path sourcePath,std::string databaseAddress) {
    auto fileNameString = databaseAddress;
    // if (filesystem::exists(fileName)) {throw NotFoundIndex() ;}
    std::replace(fileNameString.begin(), fileNameString.end(), '\\', '.');
    std::vector<std::filesystem::path> matched;
    for (const auto& entry : std::filesystem::directory_iterator(sourcePath)) {
        const std::string name = entry.path().filename().string();
        if (name.rfind(fileNameString, 0) == 0) {   // 判断是否以 prefix 开头
            matched.push_back(entry.path());
        }
    }
    return matched;
}