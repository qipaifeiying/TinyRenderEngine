#pragma once
#include <filesystem>
namespace fs =  std::filesystem;
// 提取包含扩展名的文件名
std::string getFilenameWithExtension(const std::string& path);

// 提取不包含扩展名的文件名
std::string getFilenameWithoutExtension(const std::string& path);