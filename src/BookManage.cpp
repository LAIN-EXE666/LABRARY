#include "BookManage.h"
#include "resource_manager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>

BookManage::BookManage(LogSystem& logSys) : logSystem(&logSys)
{
    initializeDatabase();
}

BookManage::~BookManage()
{
    sqlite3_close(db);
    sqlite3_close(logdb);
    sqlite3_close(searchdb);
    db = nullptr;
    logdb = nullptr;
    searchdb = nullptr;
}

std::vector<std::string> BookManage::splitsql(const std::string& SQL)
{
    std::vector<std::string> statements;
    std::string statement;
    bool instring = false;
    char stringchar = '\0';
    
    for(char c :SQL)
    {
        if((c == '\'' || c == '"') && !instring)
        {
            instring = true;
            stringchar = c;
        }
        else if((stringchar ==c) && instring)
        {
            instring = false;
            stringchar = '\0';
        }

        if(c == ';' && !instring)
        {
            if(!statement.empty())
            {
                statements.push_back(statement);
                statement.clear();
            }
        }
        else
        {
            statement += c;
        }
    }
    if(!statement.empty())
    {
        statements.push_back(statement);
    }   
    return statements;
}

bool BookManage::initializeDatabase() {
    std::cout << "SQLite Version: " << sqlite3_libversion() << std::endl;
    char* errmsg = nullptr;
    int rc;
    
    std::string bookDbPath = ResourceManager::getInstance().getDatePath("BookManage.db");
    rc = sqlite3_open(bookDbPath.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "无法打开图书数据库: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        db = nullptr;
        return false;
    }
    
    // 设置数据库编码为 UTF-8
    sqlite3_exec(db, "PRAGMA encoding = \"UTF-8\";", nullptr, nullptr, nullptr);
 
    std::string logDbPath = ResourceManager::getInstance().getDatePath("Log.db");
    rc = sqlite3_open(logDbPath.c_str(), &logdb);
    if (rc != SQLITE_OK) {
        std::cerr << "无法打开日志数据库: " << sqlite3_errmsg(logdb) << std::endl;
        sqlite3_close(logdb);
        logdb = nullptr;
        return false;
    }
    
 
    std::string loginitsql = 
        "CREATE TABLE IF NOT EXISTS logs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT," 
        "username TEXT NOT NULL,"              
        "action TEXT NOT NULL,"
        "timestamp DATETIME DEFAULT (datetime('now', 'localtime')));"; 
    
    rc = sqlite3_exec(logdb, loginitsql.c_str(), nullptr, nullptr, &errmsg);
    if (rc != SQLITE_OK) {
        std::cerr << "创建日志表错误: " << errmsg << std::endl;
        sqlite3_free(errmsg);
        return false;
    }
 
    std::string initPath = ResourceManager::getInstance().getDatePath("initialize_book.sql");
    std::ifstream file(initPath, std::ios::binary);
    if (file.is_open()) {
        std::string sqlcont((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
        
        if (sqlcont.size() >= 3 && 
            static_cast<unsigned char>(sqlcont[0]) == 0xEF && 
            static_cast<unsigned char>(sqlcont[1]) == 0xBB && 
            static_cast<unsigned char>(sqlcont[2]) == 0xBF) {
            sqlcont = sqlcont.substr(3);
        }

        std::vector<std::string> sqlstatements = splitsql(sqlcont);
    
        for (const auto& sql : sqlstatements) {
            if (sql.empty()) continue; // 跳过空行

            rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errmsg);
            if (rc != SQLITE_OK) {
                std::cerr << "执行图书SQL语句错误: " << errmsg << std::endl;
                std::cerr << "错误的SQL: " << sql << std::endl;
                sqlite3_free(errmsg);
                return false;
            }
        }
    } else {
        std::cout << "提示: 未找到图书初始化文件 " << initPath << "，跳过。" << std::endl;
    }

    sqlite3_stmt* countStmt;
    rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM books", -1, &countStmt, nullptr);
    if (rc == SQLITE_OK) {
        if (sqlite3_step(countStmt) == SQLITE_ROW) {
            int count = sqlite3_column_int(countStmt, 0);
            std::cout << "[Debug] 当前 books 表中共有 " << count << " 本书。" << std::endl;
        }
        sqlite3_finalize(countStmt);
    }

    rc = sqlite3_open(bookDbPath.c_str(), &searchdb);
    std::cout << "数据库初始化成功！" << std::endl;
 
    return true;
}


bool BookManage::addbook(const book& newbook)
{     
    std::string currentUser = logSystem->getLoggedInUser();
    if(currentUser != "admin"){
        std::cout << "只有管理员才能添加图书\n";
        return false;
    }
    
    // 检查必填字段
    if(newbook.title.empty() || newbook.author.empty() || newbook.isbn.empty()) {
        std::cout << "书名、作者和ISBN不能为空\n";
        return false;
    }
    
    int rc;
    char* errmsg = nullptr;
    // 使用参数化查询防止SQL注入，并且不设置id（让数据库自动生成）
    std::string sql = "INSERT INTO books (title, author, isbn, tag, description, published_date, pages, publisher, total) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);";
    
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    if(rc != SQLITE_OK) {
        std::cout << "准备SQL语句错误: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    // 绑定参数
    sqlite3_bind_text(stmt, 1, newbook.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, newbook.author.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, newbook.isbn.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, newbook.tag.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, newbook.description.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, newbook.publish_date.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, newbook.pages);
    sqlite3_bind_text(stmt, 8, newbook.publisher.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 9, newbook.total);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if(rc != SQLITE_DONE)
    {
        std::cout << "添加图书错误: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    // 获取插入的ID
    int newId = (int)sqlite3_last_insert_rowid(db);
    logaction("Added book with ID " + std::to_string(newId), currentUser);
    return true;
}

bool BookManage::deletebook(const int bokid)
{
    std::string currentUser = logSystem->getLoggedInUser();
    if(currentUser != "admin"){
        std::cout << "只有管理员才能删除图书\n";
        return false;
    }
    std::string sql = "DELETE FROM books WHERE id = " + std::to_string(bokid) + ";";
    int rc;
    char* errmsg = nullptr;
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errmsg);
    if (!rc)
    {
        std::cout << "删除图书成功\n";
    }
    else
    {
        std::cout << "删除图书错误: " << errmsg << std::endl;
        sqlite3_free(errmsg);
        return false;
    }
    logaction("Deleted book with ID " + std::to_string(bokid), currentUser);
    return true;
}

bool BookManage::updatebook(const book& updatebook)
{
    std::string currentUser = logSystem->getLoggedInUser();
    if (currentUser != "admin")
    {
        std::cout << "只有管理员才能更新图书信息\n";
        return false;
    }
    
    std::string sql = "UPDATE books SET "
                      "title = '" + updatebook.title + "', "
                      "author = '" + updatebook.author + "', "
                      "isbn = '" + updatebook.isbn + "', "
                      "tag = '" + updatebook.tag + "', "
                      "description = '" + updatebook.description + "', "
                      "published_date = '" + updatebook.publish_date + "', "
                      "pages = " + std::to_string(updatebook.pages) + ", "
                      "publisher = '" + updatebook.publisher + "', "
                      "total = " + std::to_string(updatebook.total) + " "
                      "WHERE id = " + updatebook.bookid + ";";
    int rc;
    char* errmsg = nullptr;
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errmsg);
    if (rc != SQLITE_OK)
    {
        std::cout << "更新图书错误: " << errmsg << std::endl;
        sqlite3_free(errmsg);
        return false;
    }
    logaction("Updated book with ID " + updatebook.bookid, currentUser);
    return true;
}

bool BookManage::listbooks()
{
    std::string currentUser = logSystem->getLoggedInUser();
    if(currentUser.empty()){
        std::cout << "请先登录用户\n";
        return false;
    }

    std::cout << "========================================================================图书列表======================================================================================" << std::endl;
    std::string sql = "SELECT id, title, author, isbn, published_date, pages, tag, description, publisher FROM books;";
    sqlite3_stmt *stmt;

    if(sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,nullptr) != SQLITE_OK)
    {
        std::cout << "数据库错误\n";
        return false;
    }
    std::cout << "ID\t\t\t标题\t\t\t\t作者\t\t\tISBN\t\t\t标签\t\t\t描述\t\t\t出版日期\t\t\t页数\t\t\t出版社" << std::endl;
    std::cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------" << std::endl;

    bool has_rows = false;

    while(sqlite3_step((stmt)) == SQLITE_ROW)
    {
        has_rows = true; // 标记找到了至少一行
        std::string id = reinterpret_cast<const char*>(sqlite3_column_text(stmt,0));
        std::string title = reinterpret_cast<const char*>(sqlite3_column_text(stmt,1));
        std::string author = reinterpret_cast<const char*>(sqlite3_column_text(stmt,2));
        std::string isbn = reinterpret_cast<const char*>(sqlite3_column_text(stmt,3));
        std::string publish_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt,4));
        int pages = sqlite3_column_int(stmt,5);
        std::string tag = reinterpret_cast<const char*>(sqlite3_column_text(stmt,6));
        std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt,7));
        std::string publisher = reinterpret_cast<const char*>(sqlite3_column_text(stmt,8));
        
        std::cout << id << "\t" << title << "\t" << author << "\t" << isbn << "\t" << tag << "\t" << description << "\t" << publish_date << "\t" << pages << "\t" << publisher << std::endl;
    }
    if (!has_rows) {
        std::cout << "没有找到图书记录。" << std::endl;
    }
    sqlite3_finalize(stmt);
    return true;   
}

bool BookManage::logaction(const std::string& action,const std::string& user)
{
    int rc;
    char* errmsg = nullptr;

    std::string sql = "INSERT INTO logs (username,action) VALUES ('" + user + "', '" + action + "');";
    rc = sqlite3_exec(logdb, sql.c_str(), nullptr, nullptr, &errmsg);
    if(rc != SQLITE_OK)
    {
        std::cout << "记录日志错误: " << errmsg << std::endl;
        sqlite3_free(errmsg);
        return false;
    }
    return true;
}

bool BookManage::printlogs()
{
    std::string currentUser = logSystem->getLoggedInUser();
    if(currentUser != "admin"){
        std::cout << "只有管理员才能查看日志\n";
        return false;
    }
    std::cout << "=================操作日志====================" << std::endl;
    std::cout << "用户名\t\t操作\t\t时间" << std::endl;
    std::cout << "----------------------------------------------" << std::endl;
    std::string sql = "SELECT * FROM logs;";
    sqlite3_stmt *stmt;
    char* errmsg = nullptr;
    
    if(sqlite3_prepare_v2(logdb,sql.c_str(),-1,&stmt,nullptr) != SQLITE_OK)
    {
        std::cout << "数据库错误\n";
        std::cout << sqlite3_errmsg(logdb) << std::endl;
        return false;
    }
    bool has_rows = false;
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        has_rows = true;
        std::string username = reinterpret_cast<const char*>(sqlite3_column_text(stmt,1));
        std::string action = reinterpret_cast<const char*>(sqlite3_column_text(stmt,2));
        std::string timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt,3));
        std::cout << username << "\t" << action << "\t\t" << timestamp << std::endl;
    }
    if(has_rows == false){
        std::cout << "无操作日志\n";
    }
    sqlite3_finalize(stmt);
    return true;
}

std::vector<searchresult> BookManage::searchbook(const std::string& keyword)
{
    std::vector<searchresult> results; 
    sqlite3_stmt *stmt = nullptr;
    int rc;
    std::string currentUser = logSystem->getLoggedInUser();

    const char* sql = "SELECT id, title, author, tag , total, publisher FROM books WHERE title LIKE ? OR author LIKE ? OR tag LIKE ?";

    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if(rc != SQLITE_OK)
    {
        std::cerr << "SQL准备失败: " << sqlite3_errmsg(db) << std::endl;
        if (stmt) sqlite3_finalize(stmt);
        return results;
    }

    std::string like_query = "%" + keyword + "%";
    sqlite3_bind_text(stmt, 1, like_query.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, like_query.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, like_query.c_str(), -1, SQLITE_TRANSIENT);

    // 执行查询并遍历结果
    while(sqlite3_step(stmt) == SQLITE_ROW)
    {
        searchresult res;
        res.id = sqlite3_column_int(stmt, 0);
        res.title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        res.author = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        res.tag = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        res.total = sqlite3_column_int(stmt, 4);
        const char* pub = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        res.publisher = pub ? pub : "";
        
        // 手动计算相关性评分
        res.relevance = 0.0;
        std::string title = res.title;
        std::string author = res.author;
        
        // 评分逻辑：
        // 1. 标题完全匹配: 100分
        // 2. 标题以关键词开头: 80分
        // 3. 标题包含关键词: 50分
        // 4. 作者匹配: 30分
        
        if (title == keyword) res.relevance += 100.0;
        else if (title.find(keyword) == 0) res.relevance += 80.0;
        else if (title.find(keyword) != std::string::npos) res.relevance += 50.0;
        
        if (author.find(keyword) != std::string::npos) res.relevance += 30.0;
        
        // 长度惩罚：标题越短，匹配度越高
        if (!title.empty()) res.relevance -= (double)title.length() * 0.1;

        results.push_back(res);
    }          
    
    sqlite3_finalize(stmt);

    // 在内存中排序
    std::sort(results.begin(), results.end(), [](const searchresult& a, const searchresult& b) {
        return a.relevance > b.relevance; // 降序排列
    });

    logaction("Searched books with keyword: " + keyword + ", found " + std::to_string(results.size()) + " results.", currentUser);
    return results;
}

bool BookManage::printresult(const std::vector<searchresult>& books)
{
    std::cout << "=================查询结果====================" << std::endl;
    if(books.empty())
    {
        std::cout << "未找到匹配的图书。\n";
        return false;
    }
    std::cout << "ID\t标题\t作者\t标签\t相关性评分" << std::endl;
    std::cout << "---------------------------------------------------------------" << std::endl;
    for(const auto& book : books)
    {
        std::cout << book.id << "\t" << book.title << "\t" << book.author << "\t" <<  book.tag << "\t" << book.relevance << std::endl;
    }
    return true;
}

