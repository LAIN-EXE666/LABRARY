#pragma once
#include<iostream>
#include<fstream>
#include<map>
#include<string>
#include<sstream>
#include<iomanip>
#include<vector>
#include<cstdlib>
#include<random>

#include<openssl/sha.h>
#include<openssl/rand.h>
#include<openssl/evp.h>

#include<sqlite3.h>

class LogSystem {
    private:
        sqlite3* db; // SQLite数据库指针
        sqlite3* logdb; // 日志数据库指针
        sqlite3* userdb; // 用户数据库指针
        std::string currentUser; // 当前登录用户名

        bool initializeDatabase(); // 初始化数据库
        bool executeSQL(const std::string& sql, sqlite3* targetDB = nullptr); // 执行SQL语句

        //加密方法
        std::string generateSalt();// 生成随机盐值
        std::string hashPassword(const std::string& password, const std::string& salt);// 哈希密码
        std::string bytesToHexString(const unsigned char* bytes, size_t length);// 字节数组转十六进制字符串

        std::string generateUserID(); //生成用户ID

    public:
        LogSystem(); // 构造函数，初始化并加载用户数据
        ~LogSystem(); // 析构函数，保存用户数据

        bool registerUser(const std::string& username, const std::string& password); // 注册新用户
        bool loginUser(const std::string& username, const std::string& password); // 用户登录
        bool logoutUser(const char * username); // 用户登出
        bool changePassword(const std::string& oldPassword, const std::string& newPassword); // 修改用户密码
        bool deleteUser(const std::string& password); // 删除用户
        bool userExists(const std::string& username); // 检查用户是否存在
     
        bool isLoggedIn() const; // 检查是否有用户登录
        const char * getLoggedInUser() const; // 获取当前登录用户名

        void listUsers(); // 列出所有注册用户
};
