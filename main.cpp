#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <string>
#include <format>

// Errors define
#include "ThrowType.h"
#include "UsefulFuncation.h"
//SCHOOL: School clear high online option list

//库
using namespace std;
// g_DATABASE_PATH -> 数据库的存储位置
// g_DATABASE_PATH -> const string
const string g_DATABASE_PATH="./database";
const string g_DB_INFO="./.info";
bool g_funFlag;

//TODO:添加元信息记录，包括权限管理。

//  makeInfo()
//  生成对应格式的字符串
//  [参数]
//  bool isIndex            是否为项
//  string userId           TODO:用户id
//  string databaseName     数据库名
//  string databaseIndex    项名 *当isIndex=true时该项应为“.”
//  [格式]
// *format: databaseAddress-userId-time 格式
string makeInfo(
    bool isIndex,   //是否为项
    string userId,
    string databaseName,    //
    string databaseIndex=".")
{
    filesystem::path fileName=g_DATABASE_PATH;
    fileName.append(databaseName);
    string databaseAddress="*";
    if (!filesystem::exists(fileName)) {throw NotFoundDatabase();}
    if (isIndex) {
        if (databaseIndex!=".") {
            fileName.append(databaseIndex);
            if (filesystem::exists(fileName)) {throw NotFoundIndex() ;}
            databaseAddress=format("{}-{}-{}",fileName.string(),userId,getNowTime());
        }else {
            throw IllegalData();
        }
    }else {
        databaseAddress=format("{}-{}-{}",fileName.string(),userId,getNowTime());
    }
    if (databaseAddress=="*"){throw UnknowError();}
    return databaseAddress;
}

//  infoWrite
//  写入元数据
//  string info makeInfo()返回的值
void infoWrite(string info) {
    filesystem::path fileName=g_DB_INFO;
    ofstream userInfo(fileName.c_str(),ios::app);
    userInfo<<info;
    userInfo.close();
}
void infoRemove(string info) {
    filesystem::path fileName=g_DB_INFO;
    ofstream userInfo(fileName.c_str(),ios::app);
    userInfo<<info;
    userInfo.close();
}

//databaseName (string) -> createDatabase() -> bool
//创建一个数据库
//databaseName为数据库名称
void createDatabase(string databaseName) {
    filesystem::path fileName=g_DATABASE_PATH;;
    fileName.append(databaseName);
    bool exisitFile=filesystem::exists(fileName);
    if (exisitFile) {throw ExisitDatabase();}
    filesystem::create_directories(fileName);
    infoWrite(makeInfo(true,'root',databaseName));
}

//databaseName (string) -> removeDatabase() -> bool
//移除一个数据库
//databaseName为数据库名称
int removeDatabase(string databaseName) {
    filesystem::path fileName=g_DATABASE_PATH;
    fileName.append(databaseName);
    int removeIndex = filesystem::remove_all(fileName);
    filesystem::remove(fileName);
    return removeIndex;
}

// string(databaseName ,indexName ,indexValue),bool(onlyWrite) -> createIndex() -> int
// 新建一个项
//* 当使用readIndex()时 ：
//indexValue="k\nk2" 则readIndex()->['k','k2']
void createIndex(string databaseName,string indexName,string indexValue/*, string user */,bool writeLock=false) {
    filesystem::path fileName=g_DATABASE_PATH;
    filesystem::path userFile=g_DB_INFO;
    fileName.append(databaseName);
    if (!filesystem::exists(fileName)) {throw NotFoundDatabase();}
    fileName.append(indexName);
    if (filesystem::exists(fileName) && !writeLock) {throw WriteLock() ;}
    ofstream fn(fileName.c_str());
    //ofstream uf(userFile.c_str(),ios::app);
    //auto index = fstream(fileName);
    fn << indexValue;//多行合一
    //uf << user
    fn.close();
}

bool g_flag=false;

//读取一个项的值
//readIndex()-> vector<string>
vector<string> readIndex(string databaseName,string indexName) {
    filesystem::path fileName=g_DATABASE_PATH;
    fileName.append(databaseName);
    fileName.append(indexName);
    if (!filesystem::exists(fileName)) {throw NotFoundIndex();}
    fstream fls(fileName.c_str());
    vector<string> file;
    for (std::string line; std::getline(fls, line); ) {
        file.push_back(std::move(line));   // move 避免拷贝
    }
    return file;
}

//  string(databaseName ,indexName) -> removeIndex
//  删除数据库中的一项
//  databaseName为数据库名
//  indexName为项名
void removeIndex(string databaseName,string indexName) {
    filesystem::path fileName=g_DATABASE_PATH;
    fileName.append(databaseName);
    fileName.append(indexName);
    remove(fileName);
}

int main(){
    /*createDatabase("test");
    createIndex("test","a","{213123}\n{213123}");
    createIndex("test","a1","{21sasd3123}\n{213123}");
    vector<string> file=readIndex("test","a");
    vector<string> file2=readIndex("test","a1");
    for (int i=0;i<file.size();i++) {
        cout<<file[i]<<endl;
    }
    for (int i=0;i<file2.size();i++) {
        cout<<file2[i]<<endl;
    }
    readIndex("test","a");
    */
}