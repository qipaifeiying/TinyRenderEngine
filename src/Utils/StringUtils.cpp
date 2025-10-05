#include "StringUtils.h"

// 提取包含扩展名的文件名
std::string getFilenameWithExtension(const std::string& path) {
    return fs::path(path).filename().string();
}
std::string getFileExtension(const std::string& path) {
    return fs::path(path).extension().string();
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
// 计算从base_path到target_path的相对路径
std::string getRelativePath(const std::string& base_path, const std::string& target_path) {
    try {
        // 将字符串路径转换为filesystem::path对象
        fs::path base{ base_path };
        fs::path target{ target_path };

        // 确保路径是绝对路径
        if (!base.is_absolute()) {
            throw std::invalid_argument("base_path must be an absolute path");
        }
        if (!target.is_absolute()) {
            throw std::invalid_argument("target_path must be an absolute path");
        }

        // 计算相对路径
        fs::path relative = fs::relative(target, base);

        // 转换为字符串并返回
        return relative.string();
    }
    catch (const std::exception& e) {
        std::cerr << "Error calculating relative path: " << e.what() << std::endl;
        return "";
    }
}
std::string getParentPath(const std::string& path) {
    // 检查是否有父路径
    fs::path patht = path;
    fs::path parent_path;
    if (patht.has_parent_path()) {
        // 获取父路径
        parent_path = patht.parent_path();
        //std::cout << "父路径: " << parent_path << std::endl;
    }
    else {
        std::cout << "当前路径没有父路径（可能是根目录）" << std::endl;
    }
    return parent_path.string();
}
std::string getCurrentPath() {
    return fs::current_path().string();
}