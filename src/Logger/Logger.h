#include <spdlog/spdlog.h>

#include <mutex>

// 懒汉式
class Logger {
private:
    // 私有构造函数，防止外部实例化
    Logger() = default;

    // 禁用拷贝构造和赋值运算符
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // 静态实例（类加载时初始化）
    static Logger instance;

public:
    // 全局访问点
    static Logger& getInstance() {
        return instance;
    }
};

// 类外初始化静态成员
Logger Logger::instance;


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