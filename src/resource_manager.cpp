#include "resource_manager.h"
#include <sqlite3.h>
#include <fstream>
#include <iostream>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")
#else
#include <unistd.h>
#include <limits.h>
#endif

ResourceManager* ResourceManager::instance = nullptr;

ResourceManager& ResourceManager::getInstance() {
    if (instance == nullptr) {
        instance = new ResourceManager();
    }
    return *instance;
}

void ResourceManager::initialize() {
    base_path = findExecutablePath();
    std::cout << "[ResourceManager] Base path: " << base_path << std::endl;

    // 确保必要的目录存在
    ensureDirectoryExists(getDatePath(""));
    ensureDirectoryExists(getArtPath(""));
    ensureDirectoryExists(getFontPath(""));
}

std::string ResourceManager::findExecutablePath() {
#ifdef _WIN32
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);

    // 移除可执行文件名，只保留目录路径
    PathRemoveFileSpecA(path);
    return std::string(path);
#else
    char result[PATH_MAX];
    ssize_t count = readlink("/proc/self/exe", result, PATH_MAX);
    if (count != -1) {
        std::string exe_path(result, count);
        size_t last_slash = exe_path.find_last_of('/');
        if (last_slash != std::string::npos) {
            return exe_path.substr(0, last_slash);
        }
    }
    return std::string(".");
#endif
}

std::string ResourceManager::combinePaths(const std::string& base, const std::string& relative) {
    if (base.empty()) return relative;
    if (relative.empty()) return base;

    char last_char = base.back();
    if (last_char == '/' || last_char == '\\') {
        return base + relative;
    }

#ifdef _WIN32
    return base + "\\" + relative;
#else
    return base + "/" + relative;
#endif
}

std::string ResourceManager::getDatabasePath(const std::string& filename) {
    // 首先尝试当前目录下的date子目录
    std::string current_dir_date = combinePaths("date", filename);

    // 然后尝试可执行文件目录下的date子目录
    std::string exe_dir_date = combinePaths(base_path, "date");
    exe_dir_date = combinePaths(exe_dir_date, filename);

    // 最后尝试开发环境的相对路径（../date/）
    std::string dev_parent = combinePaths(base_path, "..");
    std::string dev_path = combinePaths(combinePaths(dev_parent, "date"), filename);

    // 检查哪个路径存在或可以创建
    if (std::filesystem::exists(current_dir_date) ||
        (filename.find(".db") != std::string::npos && canCreateFile(current_dir_date))) {
        return current_dir_date;
    }

    if (std::filesystem::exists(exe_dir_date) ||
        (filename.find(".db") != std::string::npos && canCreateFile(exe_dir_date))) {
        return exe_dir_date;
    }

    if (std::filesystem::exists(dev_path)) {
        return dev_path;
    }

    // 默认返回当前目录下的date子目录
    return current_dir_date;
}

std::string ResourceManager::getResourcePath(const std::string& category, const std::string& filename) {
    // 尝试多个可能的路径
    std::vector<std::string> possible_paths = {
        combinePaths(category, filename),                    // 当前目录下的category
        combinePaths(combinePaths(base_path, category), filename),  // exe目录下的category
        combinePaths(combinePaths(base_path, ".."), combinePaths(category, filename)), // 开发环境相对路径
        combinePaths("..", combinePaths(category, filename))              // 直接相对路径
    };

    for (const auto& path : possible_paths) {
        if (std::filesystem::exists(path)) {
            std::cout << "[ResourceManager] Found resource: " << path << std::endl;
            return path;
        }
    }

    // 如果都找不到，返回第一个可能的路径（让调用者处理错误）
    std::cout << "[ResourceManager] Resource not found, returning: " << possible_paths[0] << std::endl;
    return possible_paths[0];
}

std::string ResourceManager::getFontPath(const std::string& filename) {
    return getResourcePath("fonts", filename);
}

std::string ResourceManager::getArtPath(const std::string& filename) {
    return getResourcePath("artsrc", filename);
}

std::string ResourceManager::getDatePath(const std::string& filename) {
    return getDatabasePath(filename);
}

void ResourceManager::ensureDirectoryExists(const std::string& path) {
    if (!path.empty() && !std::filesystem::exists(path)) {
        try {
            std::filesystem::create_directories(path);
            std::cout << "[ResourceManager] Created directory: " << path << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "[ResourceManager] Failed to create directory " << path
                      << ": " << e.what() << std::endl;
        }
    }
}

bool ResourceManager::canCreateFile(const std::string& filepath) {
    try {
        std::filesystem::path dir = std::filesystem::path(filepath).parent_path();
        if (!std::filesystem::exists(dir)) {
            std::filesystem::create_directories(dir);
        }

        // 尝试创建一个临时文件来测试写权限
        std::string test_file = filepath + ".test";
        std::ofstream test(test_file);
        bool can_write = test.is_open();
        test.close();

        if (std::filesystem::exists(test_file)) {
            std::filesystem::remove(test_file);
        }

        return can_write;
    } catch (...) {
        return false;
    }
}