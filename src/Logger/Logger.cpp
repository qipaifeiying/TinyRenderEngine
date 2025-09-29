#include "Logger.h"
// 静态成员定义
std::shared_ptr<spdlog::logger> Logger::instance = nullptr;

void Logger::Init(const std::string& filename) {
    if (instance) return; // 避免重复初始化

    //设置输出到控制台
    std::vector<spdlog::sink_ptr> sinks;
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    console_sink->set_pattern("[%T] [%^%l%$] %v");
    sinks.push_back(console_sink);

    //设置输出到文件
    std::string path = std::filesystem::path(std::string(PROJECT_ROOT_DIR) + "\\logs\\" + filename).string();
    // true 追加 false 重写
    auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path, false);
    file_sink->set_pattern("[%Y-%m-%d %T] [%l] %v");
    sinks.push_back(file_sink);

    instance = std::make_shared<spdlog::logger>("ENGINE", sinks.begin(), sinks.end());
    spdlog::register_logger(instance);
    spdlog::set_default_logger(instance);

    //设置日志等级
    instance->set_level(spdlog::level::trace);
    // 高于warn的日志等级会触发刷新缓冲
    instance->flush_on(spdlog::level::warn);
    instance->info("Init Logger {}", filename);
    instance->info("Log file is : {}", path);
}

std::shared_ptr<spdlog::logger>& Logger::Get() {
    return instance;
}