#pragma once
#include <filesystem>
namespace fs =  std::filesystem;
// 提取包含扩展名的文件名
std::string getFilenameWithExtension(const std::string& path);

// 提取不包含扩展名的文件名
std::string getFilenameWithoutExtension(const std::string& path);
// 计算绝对路径
std::string getAbsolutePath(const std::string& relativePath);
//统一分隔符
std::string normalizePath(const std::string& path);