#pragma once

#include <string>
#include <vector>
#include <sqlite3.h>
#include "logsystem.h"

struct book
{   
    std::string bookid;
    std::string title;
    std::string author;
    std::string isbn;
    std::string tag;
    std::string description;
    std::string publish_date;
    std::string publisher;
    int total;
    int pages;
};

struct searchresult
{
    int id;
    std::string title;
    std::string author;
    std::string tag;
    std::string publisher;
    int total;
    double relevance; // 相关性评分
};

class BookManage {
private:
    sqlite3* logdb;
    sqlite3* searchdb;
    LogSystem* logSystem;
    
public:
    sqlite3* db;
    BookManage(LogSystem& logSystem); // 构造函数，初始化并加载图书数据
    ~BookManage(); // 析构函数，保存图书数据

    bool initializeDatabase(); // 初始化数据库

    std::vector<std::string> splitsql(const std::string& SQL); // 分割SQL语句

    // int generateBookID(); // 生成图书ID
    bool addbook(const book& newbook); // 添加新图书
    bool deletebook(const int bokid); // 删除图书
    bool updatebook(const book& updatedbook); // 更新图书信息
    bool listbooks(); // 列出所有图书

    std::vector<searchresult> searchbook(const std::string& keyword); // 按关键词搜索图书
    std::vector<searchresult> searchbookByTag(const std::string& tag); // 按标签索图书

    bool logaction(const std::string& action,const std::string& user); // 记录用户操作日志

    bool printresult(const std::vector<searchresult>& books); // 打印查询结果
    bool printlogs(); // 打印日志
   
 std::string getCurrentUser() const { return logSystem->getLoggedInUser(); }
};