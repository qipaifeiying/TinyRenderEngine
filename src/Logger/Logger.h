#pragma once
//#include <memory>
#include <string>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <filesystem>

//懒汉式，使用时创建

class Logger {
public:
    static void Init(const std::string& filename = "engine.log");
    static std::shared_ptr<spdlog::logger>& Get();
private:
    Logger() = default;  // 禁止外部构造
    static std::shared_ptr<spdlog::logger> instance;
};

// 日期宏__DATE__ 时间宏 __TIME__  完整参数 "[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__)
//宏简化接口（建议直接写在头文件里）
#define LOG_TRACE(...) ::Logger::Get()->trace("[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__))
#define LOG_DEBUG(...) ::Logger::Get()->debug("[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__))
#define LOG_INFO(...)  ::Logger::Get()->info("[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__))
#define LOG_WARN(...)  ::Logger::Get()->warn("[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__))
#define LOG_ERROR(...) ::Logger::Get()->error("[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__))
#define LOG_CRITICAL(...) ::Logger::Get()->critical("[{}:{}:{}:{}:{}] {}", __DATE__,__TIME__,__FILE__,__LINE__,__func__,fmt::format(__VA_ARGS__))

//// 懒汉式
//class Logger {
//private:
//    // 私有构造函数，防止外部实例化
//    Logger() = default;
//
//    // 禁用拷贝构造和赋值运算符
//    Logger(const Logger&) = delete;
//    Logger& operator=(const Logger&) = delete;
//
//    // 静态实例（类加载时初始化）
//    static Logger instance;
//
//public:
//
//    // 全局访问点
//    static Logger& getInstance() {
//        return instance;
//    }
//};
//
//// 类外初始化静态成员
//Logger Logger::instance;


// 饿汉式
//class Logger {
//private:
//    Logger() = default;
//    Logger(const Logger&) = delete;
//    Logger& operator=(const Logger&) = delete;
//
//    static Logger* instance;
//    static std::mutex mtx; // 互斥锁
//
//public:
//    static Logger& getInstance() {
//        std::lock_guard<std::mutex> lock(mtx); // 加锁，保证线程安全
//        if (instance == nullptr) {
//            instance = new Logger();
//        }
//        return *instance;
//    }
//};
//
//Logger* Logger::instance = nullptr;
//std::mutex Logger::mtx;