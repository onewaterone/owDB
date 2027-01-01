//
// Created by Admin on 2026/12/31.
//
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "lib/Core.cpp"
#include "lib/httplib.h"
#include "lib/json.hpp"
std::atomic<bool> g_running{true};
const std::string token="123456";
int main(){
    httplib::Server server;
    server.Post("/api/cdb",[](const httplib::Request& req, httplib::Response& res) {
        info("/api/cdb");
        auto json = nlohmann::json::parse(req.body);
        std::string name = json["name"];
        bool ok=true;
        try {createDatabase(name);}catch (ExisitDatabase()){ok=false;}
        if (ok) {
            info("status:ok");
            res.set_content(R"({"status":"ok"})", "application/json");
        }else {
            warn("status:failed");
            res.set_content(R"({"status":"failed"})", "application/json");
        }
    });

    server.Post("/api/stop", [](const httplib::Request&, httplib::Response& res) {
        info("/api/stop");
        g_running = false;
        res.set_content(R"({"status":"stopping"})", "application/json");
    });

    std::thread control_loop([]{
        while (g_running) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    server.listen("0.0.0.0", 8080); // 阻塞，直到服务停止
    control_loop.join();
}