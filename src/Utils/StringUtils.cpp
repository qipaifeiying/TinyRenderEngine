#include "StringUtils.h"

// 提取包含扩展名的文件名
std::string getFilenameWithExtension(const std::string& path) {
    return fs::path(path).filename().string();
}

// 提取不包含扩展名的文件名
std::string getFilenameWithoutExtension(const std::string& path) {
    return fs::path(path).stem().string();
}
std::string getAbsolutePath(const std::string& relativePath) {
	return fs::absolute(fs::path(relativePath)).string();
}
//统一分隔符
std::string normalizePath(const std::string& path) {
    return fs::path(path).string();
}