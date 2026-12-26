#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <string>
#include <cstdio>

//库
using namespace std;
const string DATABASE_PATH="./database";
bool fun_flag;


bool creat_data_base(string file_name_t) {
    filesystem::path file_name=DATABASE_PATH;;
    file_name.append(file_name_t);
    bool exisitFile=filesystem::exists(file_name);
    if (exisitFile) {
        return false;
    }else {
        filesystem::create_directories(file_name);
        return true;
    }
}

int remove_data_base(string file_name_t) {
    filesystem::path file_name=DATABASE_PATH;
    file_name.append(file_name_t);
    int remove_index = filesystem::remove_all(file_name);
    filesystem::remove(file_name);
    return remove_index;
}

int creat_index(string file_name_t,string index_name,string index_value,bool _only_write=false) {
    filesystem::path file_name=DATABASE_PATH;
    file_name.append(file_name_t);
    if (!filesystem::exists(file_name)) {return 1;}
    file_name.append(index_name);
    if (filesystem::exists(file_name) && _only_write) {return 2;}
    ofstream fls(file_name.c_str());
    //auto index = fstream(file_name);
    fls << index_value;
    fls.close();
    return 0;
}

bool flag=false;
vector<string> read_index(string file_name_t,string index_name) {
    filesystem::path file_name=DATABASE_PATH;
    file_name.append(file_name_t);
    file_name.append(index_name);
    if (!filesystem::exists(file_name)) {flag=true;}
    fstream fls(file_name.c_str());
    vector<string> file;
    for (std::string line; std::getline(fls, line); ) {
        file.push_back(std::move(line));   // move 避免拷贝
    }
    return file;
}

bool remove_index(string file_name_t,string index_name) {
    filesystem::path file_name=DATABASE_PATH;
    file_name.append(file_name_t);
    file_name.append(index_name);
    remove(file_name);
    return true;
}

int main(){
    creat_data_base("test");
    creat_index("test","a","{213123}\n{213123}");
    creat_index("test","a1","{21sasd3123}\n{213123}");
    vector<string> file=read_index("test","a");
    vector<string> file2=read_index("test","a1");
    for (int i=0;i<file.size();i++) {
        cout<<file[i]<<endl;
    }
    for (int i=0;i<file2.size();i++) {
        cout<<file2[i]<<endl;
    }
    read_index("test","a");
}