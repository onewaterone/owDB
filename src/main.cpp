//
// Created by Admin on 2026/12/31.
//
#include "lib/Core.cpp"
#include "lib/httplib.h"
#include "lib/json.hpp"
int main(){
    createDatabase("test");
    createIndex("test","a","{213123}\n{213123}");
    createIndex("test","a1","{21sasd3123}\n{213123}");
    vector<string> file=readIndex("test","a");
    vector<string> file2=readIndex("test","a1");
    for (int i=0;i<file.size();i++) {
        info(file[i]);
    }
    for (int i=0;i<file2.size();i++) {
        info(file2[i]);
    }
    readIndex("test","a");
    removeIndex("test","a1");
}