#pragma once
#include <filesystem>
#include <iostream>
namespace fs =  std::filesystem;
// 提取包含扩展名的文件名
std::string getFilenameWithExtension(const std::string& path);
// 提取文件名扩展名
std::string getFileExtension(const std::string & path);
// 提取不包含扩展名的文件名
std::string getFilenameWithoutExtension(const std::string& path);
// 计算绝对路径
std::string getAbsolutePath(const std::string& relativePath);
//统一分隔符
std::string normalizePath(const std::string& path);

// 计算从base_path到target_path的相对路径
std::string getRelativePath(const std::string& base_path, const std::string& target_path=std::string(PROJECT_ROOT_DIR));
//获取父路径
std::string getParentPath(const std::string& path);
//获取当前路径
std::string getCurrentPath();