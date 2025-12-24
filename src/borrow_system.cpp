#include "borrow_system.h"
#include "resource_manager.h"
#include <ctime>
#include <iostream>
#include <sqlite3.h>
#include <sstream>
#include <iomanip>
BorrowSystem::BorrowSystem() : bookdb(nullptr), recorddb(nullptr)
{
    initializeDatabase();
}

BorrowSystem::~BorrowSystem()
{
    sqlite3_close(bookdb);
    sqlite3_close(recorddb);
    bookdb = nullptr;
    recorddb = nullptr;
}

User_borrowinfo_System::User_borrowinfo_System() : userdb(nullptr)
{
    initializeDatabase();
}

User_borrowinfo_System::~User_borrowinfo_System()
{
    sqlite3_close(userdb);
    userdb = nullptr;
}

MoneySystem::MoneySystem() : userdb(nullptr)
{
    initializeDatabase();
}

MoneySystem::~MoneySystem()
{
    sqlite3_close(userdb);
    userdb = nullptr;
}

bool BorrowSystem::initializeDatabase()
{
    int rc;

    std::string bookDbPath = ResourceManager::getInstance().getDatePath("BookManage.db");
    rc = sqlite3_open(bookDbPath.c_str(), &bookdb);
    if (rc != SQLITE_OK) {
        sqlite3_close(bookdb);
        bookdb = nullptr;
        std::cout << "打开图书库失败" << sqlite3_errmsg(bookdb) << std::endl;
        return false;
    }

    std::string recordDbPath = ResourceManager::getInstance().getDatePath("BorrowRecords.db");
    rc = sqlite3_open(recordDbPath.c_str(), &recorddb);
    
    if (rc != SQLITE_OK) {
        sqlite3_close(recorddb);
        recorddb = nullptr;
        std::cout << "借用系统无法打开借用记录数据库: " << sqlite3_errmsg(recorddb) << std::endl;
        return false;
    }
    std::string sql = "CREATE TABLE IF NOT EXISTS borrow_records ("
                      "record_id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "record_username TEXT NOT NULL,"
                      "book_title TEXT NOT NULL,"
                      "book_id TEXT NOT NULL,"
                      "borrow_date TEXT NOT NULL,"
                      "return_date TEXT DEFAULT NULL,"
                      "is_returned INTEGER NOT NULL DEFAULT 0"
                      ");";
    char* errMsg = nullptr;
    rc = sqlite3_exec(recorddb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "创建借用记录表失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    std::string userDbPath = ResourceManager::getInstance().getDatePath("UserInfo.db");
    rc = sqlite3_open(userDbPath.c_str(), &userdb);
    if (rc != SQLITE_OK) {
        sqlite3_close(userdb);
        userdb = nullptr;
        std::cout << "借用系统无法打开用户数据库: " << sqlite3_errmsg(userdb) << std::endl;
        return false;
    }

    std::string logDbPath = ResourceManager::getInstance().getDatePath("Log.db");
    rc = sqlite3_open(logDbPath.c_str(), &logdb);
    if (rc != SQLITE_OK) {
        sqlite3_close(logdb);
        logdb = nullptr;
        std::cout << "借用系统无法打开日志数据库: " << sqlite3_errmsg(logdb) << std::endl;
        return false;
    }

    return true;
}

bool User_borrowinfo_System::initializeDatabase()
{
    int rc;
    std::string userDbPath = ResourceManager::getInstance().getDatePath("UserInfo.db");
    rc = sqlite3_open(userDbPath.c_str(), &userdb);
    if (rc != SQLITE_OK) {
        sqlite3_close(userdb);
        userdb = nullptr;
        std::cout << "用户借用信息系统无法打开用户数据库: " << sqlite3_errmsg(userdb) << std::endl;
        return false;
    }
    std::string sql = "CREATE TABLE IF NOT EXISTS user_borrow_info ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "username TEXT NOT NULL,"
                      "borrowed_books TEXT,"
                      "borrow_at_date TEXT DEFAULT NULL,"
                      "borrow_deadline_date TEXT DEFAULT NULL"
                      ");";
    char* errMsg = nullptr;
    rc = sqlite3_exec(userdb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "创建用户借用信息表失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool MoneySystem::initializeDatabase()
{
    int rc;
    std::string userDbPath = ResourceManager::getInstance().getDatePath("UserInfo.db");
    rc = sqlite3_open(userDbPath.c_str(), &userdb);
    if (rc != SQLITE_OK) {
        sqlite3_close(userdb);
        userdb = nullptr;
        std::cout << "用户资金系统无法打开用户数据库: " << sqlite3_errmsg(userdb) << std::endl;
        return false;
    }
    std::string sql = "CREATE TABLE IF NOT EXISTS user_info ("
                      "username TEXT PRIMARY KEY,"
                      "id TEXT NOT NULL,"
                      "borrowbooks TEXT,"
                      "balance REAL NOT NULL DEFAULT 0.0,"
                      "fine REAL NOT NULL DEFAULT 0.0,"
                      "is_vip INTEGER NOT NULL DEFAULT 0"
                      ");";
    char* errMsg = nullptr;
    rc = sqlite3_exec(userdb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "创建用户信息表失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool BorrowSystem::borrowBook(const std::string& username, const book& bk)
{
    std::string sql ="SELECT * FROM books WHERE id = '" + bk.bookid + "';";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(bookdb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询借书准备失败: " << sqlite3_errmsg(bookdb) << std::endl;
        return false;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        int total = sqlite3_column_int(stmt, 9); // total列在索引9
        std::string booktitle = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)); // title列在索引1

        // 提前释放读锁，避免后续写入操作导致死锁 (SQLITE_BUSY)
        sqlite3_finalize(stmt);

        if(total <= 0)
        {
            std::cout << "借书库存不足，无法借书。" << std::endl;
            return false;
        }

        // 减少借书库存
        std::string updatesql = "UPDATE books SET total = total - 1 WHERE id = '" + bk.bookid + "';";
        char* errMsg = nullptr;
        int rc = sqlite3_exec(bookdb, updatesql.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cout << "借书减少失败: " << errMsg << std::endl;
            sqlite3_free(errMsg);
            return false;
        }

        // 插入借用记录
        std::string insertSql = "INSERT INTO borrow_records (record_username, book_title, book_id, borrow_date, is_returned) "
                                "VALUES ('" + username + "', '" + bk.title + "', '" + bk.bookid + "', datetime('now', 'localtime'), 0);";
        errMsg = nullptr;
        rc = sqlite3_exec(recorddb, insertSql.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cout << "插入借用记录失败: " << errMsg << std::endl;
            sqlite3_free(errMsg);
            return false;
        }

        //记录借书日志
        std::string logsql = "INSERT INTO logs (username, action) VALUES ('" + username + "', 'Borrowed book: " + bk.title + " (ID: " + bk.bookid + ")');";
        errMsg = nullptr;
        rc = sqlite3_exec(logdb, logsql.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cout << "记录借书日志失败: " << errMsg << std::endl;
            sqlite3_free(errMsg);
            return false;
        }
        // 更新用户借用信息
        std::string usersql = "INSERT INTO user_borrow_info (username, borrowed_books, borrow_at_date, borrow_deadline_date) "
                              "VALUES ('" + username + "', '" + booktitle + "', datetime('now', 'localtime'), datetime('now', 'localtime', '+30 days'));";
        errMsg = nullptr;
        rc = sqlite3_exec(userdb, usersql.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cout << "更新用户借书信息失败: " << errMsg << std::endl;
            sqlite3_free(errMsg);
            return false;
        }

        return true;
    }

    sqlite3_finalize(stmt);
    std::cout << "未找到此借书，无法借书。" << std::endl;
    return false;
}

bool BorrowSystem::returnBook(const std::string& username, int record_id)
{
    // 1. 获取书籍信息 (book_id, book_title)
    std::string book_id;
    std::string book_title;
    std::string querySql = "SELECT book_id, book_title FROM borrow_records WHERE record_id = " + std::to_string(record_id) + " AND record_username = '" + username + "' AND is_returned = 0;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(recorddb, querySql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询借阅记录失败: " << sqlite3_errmsg(recorddb) << std::endl;
        return false;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* bid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        book_id = bid ? bid : "";
        
        const char* btitle = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        book_title = btitle ? btitle : "";
    } else {
        sqlite3_finalize(stmt);
        std::cerr << "未找到对应的借阅记录或已归还" << std::endl;
        return false;
    }
    sqlite3_finalize(stmt);

    // 2. 更新 borrow_records
    std::string sql = "UPDATE borrow_records SET is_returned = 1, return_date = datetime('now', 'localtime') "
                      "WHERE record_id = " + std::to_string(record_id) + ";";
    char* errMsg = nullptr;
    int rc = sqlite3_exec(recorddb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "更新借用记录失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    // 3. 更新 books 库存
    std::string updatesql  = "UPDATE books SET total = total + 1 WHERE id = '" + book_id + "';";
    rc = sqlite3_exec(bookdb, updatesql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "借书归还失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    // 4. 更新 user_borrow_info
    std::string usersql = "DELETE FROM user_borrow_info "
                          "WHERE username = '" + username + "' AND borrowed_books LIKE '%" + book_title + "%';";
    rc = sqlite3_exec(userdb, usersql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "更新用户还书信息失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    //记录还书日志
    std::string logsql = "INSERT INTO logs (username, action) VALUES ('" + username + "', 'Returned book: " + book_title + " (ID: " + book_id + ")');";
    rc = sqlite3_exec(logdb, logsql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "记录还书日志失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

std::vector<BorrowRecord> BorrowSystem::getovertimeborrows()
{
    std::vector<BorrowRecord> overdueRecords;
    std::string sql = "SELECT * FROM borrow_records WHERE is_returned = 0 AND date(borrow_date, '+30 days') < date('now', 'localtime');";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(recorddb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询逾期记录准备失败: " << sqlite3_errmsg(recorddb) << std::endl;
        return overdueRecords;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        BorrowRecord record;
        record.record_id = sqlite3_column_int(stmt, 0);
        record.record_username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        record.book_title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        record.book_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        record.borrow_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        record.return_date = sqlite3_column_text(stmt, 5) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)) : "";
        record.is_returned = sqlite3_column_int(stmt, 6) != 0;

        // 计算逾期天数
        std::string dueDateSql = "SELECT julianday('now', 'localtime') - julianday(date(borrow_date, '+30 days')) FROM borrow_records WHERE record_id = " + std::to_string(record.record_id) + ";";
        sqlite3_stmt* dueDateStmt;
        if (sqlite3_prepare_v2(recorddb, dueDateSql.c_str(), -1, &dueDateStmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(dueDateStmt) == SQLITE_ROW) {
                record.overdue_days = static_cast<int>(sqlite3_column_double(dueDateStmt, 0));
            }
            sqlite3_finalize(dueDateStmt);
        }

        overdueRecords.push_back(record);
    }

    sqlite3_finalize(stmt);
    return overdueRecords;
}

std::vector<BorrowRecord> BorrowSystem::getuserborrows(const std::string& username)
{
    std::vector<BorrowRecord> userRecords;
    std::string sql = "SELECT * FROM borrow_records WHERE record_username = '" + username + "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(recorddb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询用户借用记录准备失败: " << sqlite3_errmsg(recorddb) << std::endl;
        return userRecords;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        BorrowRecord record;
        record.record_id = sqlite3_column_int(stmt, 0);
        record.record_username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        record.book_title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        record.book_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        record.borrow_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        record.return_date = sqlite3_column_text(stmt, 5) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)) : "";
        record.is_returned = sqlite3_column_int(stmt, 6) != 0;

        // 计算逾期天数
        if (!record.is_returned) {
            std::string dueDateSql = "SELECT julianday('now', 'localtime') - julianday(date(borrow_date, '+30 days')) FROM borrow_records WHERE record_id = " + std::to_string(record.record_id) + ";";
            sqlite3_stmt* dueDateStmt;
            if (sqlite3_prepare_v2(recorddb, dueDateSql.c_str(), -1, &dueDateStmt, nullptr) == SQLITE_OK) {
                if (sqlite3_step(dueDateStmt) == SQLITE_ROW) {
                    double overdue = sqlite3_column_double(dueDateStmt, 0);
                    record.overdue_days = overdue > 0 ? static_cast<int>(overdue) : 0;
                }
                sqlite3_finalize(dueDateStmt);
            }
        } else {
            record.overdue_days = 0;
        }

        userRecords.push_back(record);
    }

    sqlite3_finalize(stmt);
    return userRecords;
}

std::vector<returnbook> User_borrowinfo_System::getuserborrowedbooks(const std::string& username)
{
    std::vector<returnbook> returnborrowedbooks;
    
    char* errMsg = nullptr;
    std::string borrowDbPath = ResourceManager::getInstance().getDatePath("BorrowRecords.db");
    std::string attachSql = "ATTACH DATABASE '" + borrowDbPath + "' AS borrow_db;";
    sqlite3_exec(userdb, attachSql.c_str(), nullptr, nullptr, &errMsg);
    if (errMsg) sqlite3_free(errMsg);

    // 查询 borrow_records 表，获取未归还的书籍
    // 动态计算应还日期 (借出日期 + 30天)
    std::string sql = "SELECT book_title, record_id, borrow_date, date(borrow_date, '+30 days') as due_date "
                      "FROM borrow_db.borrow_records "
                      "WHERE record_username = '" + username + "' AND is_returned = 0;";
    
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(userdb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询用户借书信息准备失败: " << sqlite3_errmsg(userdb) << std::endl;
        // 尝试分离数据库（清理环境）
        sqlite3_exec(userdb, "DETACH DATABASE borrow_db;", nullptr, nullptr, nullptr);
        return returnborrowedbooks;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        returnbook rb;
        
        const char* title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        rb.book_title = title ? title : "";

        const char* bid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        rb.return_id = bid ? bid : "";

        const char* bdate = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        rb.borrow_date = bdate ? bdate : "";

        const char* rdate = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        rb.return_date = rdate ? rdate : "";

        // 计算剩余天数和逾期天数
        std::tm deadlineDate = {};
        bool parsed = false;
        if (!rb.return_date.empty()) {
            int y, m, d;
            if (sscanf(rb.return_date.c_str(), "%d-%d-%d", &y, &m, &d) == 3) {
                deadlineDate.tm_year = y - 1900;
                deadlineDate.tm_mon = m - 1;
                deadlineDate.tm_mday = d;
                deadlineDate.tm_hour = 23;
                deadlineDate.tm_min = 59;
                deadlineDate.tm_sec = 59;
                deadlineDate.tm_isdst = -1; 
                parsed = true;
            }
        }

        std::time_t deadlineTime = parsed ? std::mktime(&deadlineDate) : std::time(nullptr);
        std::time_t currentTime = std::time(nullptr);
        double secondsDiff = std::difftime(deadlineTime, currentTime);
        int daysDiff = static_cast<int>(secondsDiff / (60 * 60 * 24));

        if (daysDiff >= 0) {
            rb.rest_days = daysDiff;
            rb.overdue_days = 0;
        } else {
            rb.rest_days = 0;
            rb.overdue_days = -daysDiff;
        }

        returnborrowedbooks.push_back(rb);
    }

    sqlite3_finalize(stmt);
    
    // 分离数据库
    sqlite3_exec(userdb, "DETACH DATABASE borrow_db;", nullptr, nullptr, nullptr);
    
    return returnborrowedbooks;
}

bool MoneySystem::getuserfromdb(const std::string& username, user_info& user)
{
    std::string sql = "SELECT * FROM user_info WHERE username = '" + username + "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(userdb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询用户信息准备失败: " << sqlite3_errmsg(userdb) << std::endl;
        return false;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int cols = sqlite3_column_count(stmt);

        user.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        user.id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

        if (cols == 5) {
            // 旧表结构: username, id, balance, fine, is_vip
            user.borrowbooks = "";
            user.balance = sqlite3_column_double(stmt, 2);
            user.fine = sqlite3_column_double(stmt, 3);
            user.is_vip = sqlite3_column_int(stmt, 4);
        } else {
            // 新表结构: username, id, borrowbooks, balance, fine, is_vip
            user.borrowbooks = sqlite3_column_text(stmt, 2) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)) : "";
            user.balance = sqlite3_column_double(stmt, 3);
            user.fine = sqlite3_column_double(stmt, 4);
            user.is_vip = sqlite3_column_int(stmt, 5);
        }

        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

bool MoneySystem::updateuserintodb(const user_info& user)
{
    std::string sql = "UPDATE user_info SET id = '" + user.id + "', borrowbooks = '" + user.borrowbooks +
                      "', balance = " + std::to_string(user.balance) + ", fine = " + std::to_string(user.fine) +
                      ", is_vip = " + (user.is_vip ? "1" : "0") + " WHERE username = '" + user.username + "';";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(userdb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "更新用户信息失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

bool MoneySystem::rechargeuser(const std::string& username, double amount)
{
    std::string sql = "UPDATE user_info SET balance = balance + " + std::to_string(amount) + " WHERE username = '" + username + "';";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(userdb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "用户充值失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

bool MoneySystem::deductuserbyborrow(const std::string& username, double amount)
{
    std::string sql = "UPDATE user_info SET balance = balance - " + std::to_string(amount) + " WHERE username = '" + username + "' AND balance >= " + std::to_string(amount) + ";";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(userdb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "扣除借书费用失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    // 检查是否成功扣除
    sqlite3_stmt* stmt;
    std::string checkSql = "SELECT changes();";
    if (sqlite3_prepare_v2(userdb, checkSql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW && sqlite3_column_int(stmt, 0) == 0) {
            std::cout << "用户余额不足，无法扣除费用。" << std::endl;
            sqlite3_finalize(stmt);
            return false;
        }
        sqlite3_finalize(stmt);
    }

    return true;
}

bool MoneySystem::deductuserbyfine(const std::string& username, double amount)
{
    std::string sql = "UPDATE user_info SET fine = fine + " + std::to_string(amount) + " WHERE username = '" + username + "';";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(userdb, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cout << "扣除用户罚款失败: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}
