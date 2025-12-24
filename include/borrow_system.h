#include<iostream>
#include<string>
#include<sqlite3.h>
#include<vector>
#include "BookManage.h"

#define BORROW_PERIOD_DAYS 30 
#define FINE_PER_DAY 0.5     

struct BorrowRecord
{
    int record_id;
    std::string record_username;
    std::string book_title;
    std::string book_id;
    std::string borrow_date;
    std::string return_date;
    int overdue_days;
    bool is_returned;
};

struct user_info
{
    std::string username;
    std::string id;
    std::string borrowbooks; 
    std::string borrowtimes; 
    double balance; 
    double fine;    
    bool is_vip;  
};

struct returnbook
{
    std::string return_id;
    std::string book_title;
    std::string borrow_date;
    std::string return_date;
    int rest_days;
    int overdue_days;
};


class BorrowSystem {
private:
    sqlite3* bookdb;
    sqlite3* recorddb;
    sqlite3* userdb;
    sqlite3* logdb;
public:
    BorrowSystem();
    ~BorrowSystem();

    bool initializeDatabase(); 

    bool borrowBook(const std::string& username, const book& bk); // 借阅图书
    bool returnBook(const std::string& username, int record_id); // 归还图书

    std::vector<BorrowRecord> getovertimeborrows(); 
    std::vector<BorrowRecord> getuserborrows(const std::string& username); 
};

class MoneySystem {
private:
    sqlite3* userdb;
public:
    MoneySystem();
    ~MoneySystem();

    bool initializeDatabase(); 

    bool getuserfromdb(const std::string& username, user_info& user);  // 获取用户信息
    bool updateuserintodb(const user_info& user); // 更新用户信息

    bool rechargeuser(const std::string& username, double amount); // 充值用户账户
    bool deductuserbyborrow(const std::string& username, double amount); // 扣除用户借书费用
    bool deductuserbyfine(const std::string& username, double amount); // 扣除用户罚款
};

class User_borrowinfo_System {
private:
    sqlite3* userdb;
public:
    User_borrowinfo_System();
    ~User_borrowinfo_System();

    bool initializeDatabase(); 

    std::vector<returnbook> getuserborrowedbooks(const std::string& username);  // 获取用户借阅的图书列表

};
