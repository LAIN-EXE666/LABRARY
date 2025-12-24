#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <string>
#include <filesystem>
#include <iostream>

class ResourceManager {
private:
    std::string base_path;
    static ResourceManager* instance;

public:
    static ResourceManager& getInstance();

    // 初始化资源路径
    void initialize();

    // 获取数据库文件路径
    std::string getDatabasePath(const std::string& filename);

    // 获取资源文件路径
    std::string getResourcePath(const std::string& category, const std::string& filename);

    // 便捷方法
    std::string getFontPath(const std::string& filename);
    std::string getArtPath(const std::string& filename);
    std::string getDatePath(const std::string& filename);

    // 确保目录存在
    void ensureDirectoryExists(const std::string& path);

    // 测试文件是否可以创建
    bool canCreateFile(const std::string& filepath);

private:
    ResourceManager() = default;
    std::string findExecutablePath();
    std::string combinePaths(const std::string& base, const std::string& relative);
};

#endif // RESOURCE_MANAGER_H