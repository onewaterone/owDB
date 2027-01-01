//
// Created by Admin on 2027/1/1.
//
#include "../lib/httplib.h"
#include "../lib/json.hpp"
#include <iostream>
#include <string>


void modFun(std::string url,std::string mod) {
    httplib::Client client(url);
    if (mod=="stop"){client.Post("/api/stop");}
}

int main() {
    std::string url;
    std::string mod;
    while (1){
        std::cout<<"url>";
        std::cin>>url;
        std::cout<< std::endl;
        std::cout<<"mod>";
        std::cin>>mod;
        std::cout<< std::endl;
        modFun(url,mod);

    }
}