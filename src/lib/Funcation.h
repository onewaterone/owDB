//  添加关键函数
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
#include <iostream>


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


//Log日志

//log format: [time][ERROR](ModleName):msg
//msg 消息
//modleName 模块信息 默认为"Undefine"
void info(std::string msg,std::string modleName="Undefine") {
    std::cout<<std::format("[{}][INFO]({}):{}",getNowTime(),modleName,msg)<< std::endl;
}

//msg 消息
//modleName 模块信息 默认为"Undefine"
void warn(std::string msg,std::string modleName="Undefine") {
    std::cout<<std::format("[{}][WARN]({}):{}",getNowTime(),modleName,msg)<<std::endl;
}

//msg 消息
//modleName 模块信息 默认为"Undefine"
void error(std::string msg,std::string modleName="Undefine") {
    std::cout<<std::format("[{}][ERROR]({}):{}",getNowTime(),modleName,msg)<<std::endl;
}

//file system文件操作

//列出目录下的所有文件
//dir 目录位置
// recursive 是否启用递归
std::vector<std::filesystem::path> listFiles(std::filesystem::path dir, bool recursive = false) {
    std::vector<std::filesystem::path> result;
    if (!std::filesystem::exists(dir) || !std::filesystem::is_directory(dir)) return result;

    if (recursive) {
        for (const auto& e : std::filesystem::recursive_directory_iterator(dir))
            if (e.is_regular_file()) result.push_back(e.path());
    } else {
        for (const auto& e : std::filesystem::directory_iterator(dir))
            if (e.is_regular_file()) result.push_back(e.path());
    }
    return result;
}

//遍历某个目录并过滤出匹配项
std::vector<std::string> getFiles(std::filesystem::path sourcePath,std::string databaseAddress) {
    std::replace(databaseAddress.begin(), databaseAddress.end(), '/', '.');
    std::vector<std::filesystem::path> listFile=listFiles(sourcePath);
    std::string infoName=std::format("{}/[{}]",sourcePath.generic_string(),databaseAddress);
    //info(infoName,"getFiles");
    uint8_t infoNameLength=infoName.size();
    std::vector<std::string> returnFileName;
    for (int i=0;i<listFile.size();i++) {
        std::string fileName=listFile[i].generic_string();
        info(infoName,"getFiles:infoName");
        info(fileName,"getFiles:fileName");
        info(fileName.substr(0,infoNameLength),"getFiles:if");
        if (fileName.substr(0,infoNameLength)==infoName) {
            returnFileName.push_back(fileName);
        }
    }
    return returnFileName;
}