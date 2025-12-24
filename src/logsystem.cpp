#include "logsystem.h"
#include "resource_manager.h"

LogSystem::LogSystem() : db(nullptr), currentUser("")
{
    initializeDatabase();
    OpenSSL_add_all_algorithms();
}

LogSystem::~LogSystem()
{
    sqlite3_close(db);
    EVP_cleanup();
}

// 初始化数据库
bool LogSystem::initializeDatabase()
{
    std::string logSystemDbPath = ResourceManager::getInstance().getDatePath("LogSystem.db");
    int rc = sqlite3_open(logSystemDbPath.c_str(), &db);

    if (rc)
    {
        sqlite3_close(db);
        db = nullptr;
        std::cout << "无法打开数据库: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    
    std::string sql = "CREATE TABLE IF NOT EXISTS users ("
                      "username TEXT PRIMARY KEY,"
                      "id INTEGER UNIQUE NOT NULL,"
                      "salt TEXT NOT NULL,"
                      "password_hash TEXT NOT NULL,"
                      "create_at TIMESTAMP DEFAULT (datetime('now', 'localtime')));";

    if(executeSQL(sql)) std::cout << "用户表初始化成功！" << std::endl;
    else std::cout << "用户表初始化失败！" << std::endl;

    std::string logDbPath = ResourceManager::getInstance().getDatePath("Log.db");
    rc = sqlite3_open(logDbPath.c_str(), &logdb);
    if (rc)
    {
        sqlite3_close(logdb);
        logdb = nullptr;
        std::cout << "无法打开日志数据库: " << sqlite3_errmsg(logdb) << std::endl;
        return false;
    }

    std::string logTableSql = "CREATE TABLE IF NOT EXISTS logs ("
                              "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                              "username TEXT NOT NULL,"
                              "action TEXT NOT NULL,"
                              "timestamp TIMESTAMP DEFAULT (datetime('now', 'localtime')));";
    if(executeSQL(logTableSql, logdb)) std::cout << "日志表初始化成功！" << std::endl;
    else std::cout << "日志表初始化失败！" << std::endl;

    std::string userInfoDbPath = ResourceManager::getInstance().getDatePath("UserInfo.db");
    rc = sqlite3_open(userInfoDbPath.c_str(), &userdb);
    if (rc)
    {
        sqlite3_close(userdb);
        userdb = nullptr;
        std::cout << "无法打开用户数据库: " << sqlite3_errmsg(userdb) << std::endl;
        return false;
    }

    std::string userInfoTableSql = "CREATE TABLE IF NOT EXISTS user_info ("
                                   "username TEXT PRIMARY KEY,"
                                   "id TEXT UNIQUE NOT NULL,"
                                   "balance REAL DEFAULT 0.0,"
                                   "fine REAL DEFAULT 0.0,"
                                   "is_vip INTEGER DEFAULT 0);";
    if(executeSQL(userInfoTableSql, userdb)) std::cout << "用户信息表初始化成功！" << std::endl;
    else std::cout << "用户信息表初始化失败！" << std::endl;

    return true;
}

// 执行SQL语句
bool LogSystem::executeSQL(const std::string &sql, sqlite3* targetDB)
{
    sqlite3* currentDB = targetDB ? targetDB : db;
    char *errmsg = nullptr;
    int rc1 = sqlite3_exec(currentDB, "PRAGMA encoding = \"UTF-8\";", nullptr, nullptr, &errmsg);
    int rc = sqlite3_exec(currentDB, sql.c_str(), nullptr, nullptr, &errmsg);
    if (rc != SQLITE_OK)
    {
       
        std::cout << "SQL执行错误: " << errmsg << std::endl; 
        sqlite3_free(errmsg);
        return false;
    }

    return true;
}
// 生成随机盐值
std::string LogSystem::generateSalt()
{
    unsigned char salt[16];
    RAND_bytes(salt, sizeof(salt));
    return bytesToHexString(salt, sizeof(salt));
}

// 字节数据转十六进制字符串
std::string LogSystem::bytesToHexString(const unsigned char *date, size_t length)
{
    std::stringstream ss;
    for (size_t i = 0; i < length; ++i)
    {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)date[i];
    }
    return ss.str();
}

// 哈希密码
std::string LogSystem::hashPassword(const std::string &password, const std::string &salt)
{
    std::vector<unsigned char> saltBytes(salt.length() / 2);
    for (size_t i = 0; i < saltBytes.size(); i++)
    {
        saltBytes[i] = std::stoi(salt.substr(i * 2, 2), nullptr, 16);
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    PKCS5_PBKDF2_HMAC(
        password.c_str(), password.length(),
        saltBytes.data(), saltBytes.size(),
        10000,
        EVP_sha256(),
        SHA256_DIGEST_LENGTH,
        hash);
    return bytesToHexString(hash, sizeof(hash));
}

//生成用户ID
std::string LogSystem::generateUserID()
{
    unsigned char idalpha[8];

    std::uniform_int_distribution<int> dis(100000, 999999);
    static std::random_device rd;
    static std::mt19937 gen(rd());
    int idnumber = dis(gen);

    RAND_bytes(idalpha, sizeof(idalpha));

    return std::to_string(idnumber) + bytesToHexString(idalpha, sizeof(idalpha));
}

// 注册新用户
bool LogSystem::registerUser(const std::string &username, const std::string &password)
{
    if (userExists(username)) {
        std::cout << "用户已存在\n"; 
        return false;
    }

    if (username.empty() || password.empty()) {
        std::cout << "不能为空\n";
        return false;
    }

    std::string ID = generateUserID();

    std::string salt = generateSalt();
    std::string passwordHash = hashPassword(password, salt);

    std::string sql = "INSERT INTO users (username,id,salt,password_hash) VALUES ('" +
                      username + "','" + ID + "','"+ salt + "','" + passwordHash + "');";              

    if(executeSQL(sql)) std::cout << "注册成功\n";
    else std::cout << "注册失败\n";

    std::string logsql = "INSERT INTO logs (username, action) VALUES ('" + username + "', 'Registered new user.');";
    if(executeSQL(logsql, logdb)) std::cout << "注册日志记录成功\n";
    else std::cout << "注册日志记录失败\n";
    if(username == "admin")
    {
        std::string userinfosql = "INSERT INTO user_info (username, id, balance, fine, is_vip) VALUES ('" + username + "', '" + ID + "', 9999, 0.0, 1);";
        if(executeSQL(userinfosql, userdb)) std::cout << "用户信息初始化成功\n";
        else std::cout << "用户信息初始化失败\n";
    }
    else
    {
        std::string userinfosql = "INSERT INTO user_info (username, id, balance, fine, is_vip) VALUES ('" + username + "', '" + ID + "', 10.0, 0.0, 0);";
        if(executeSQL(userinfosql, userdb)) std::cout << "用户信息初始化成功\n";
        else std::cout << "用户信息初始化失败\n";
    }
    
    return true;
}

// 用户登录
bool LogSystem::loginUser(const std::string &username, const std::string &password) {
    // 1. 前置检查
    if (username.empty() || password.empty()) {
        std::cout << "用户名或密码不能为空\n";
        return false;
    }

    if (isLoggedIn()) {
        std::cout << "已有用户登录\n";
        return false;
    }

    // 2. 使用安全的参数化查询，一次性完成用户查找和密码验证
    const char* sql = "SELECT salt, password_hash FROM users WHERE username = ?1;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "数据库查询准备失败: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    // 将用户名作为参数安全地绑定
    if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
        std::cerr << "绑定参数失败: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_finalize(stmt);
        return false;
    }

    bool loginSuccess = false;

    // 3. 执行查询并处理所有可能的结果
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        // 查到了用户，验证密码
        std::string salt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::string storedHash = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

        std::string computedHash = hashPassword(password, salt);

        if (computedHash == storedHash) {
            currentUser = username;
            std::cout << "登录成功\n";
            loginSuccess = true; // 登录成功
        } else {
            std::cout << "密码错误\n";
        }
    } else {
        // sqlite3_step 未返回行，意味着用户不存在
        std::cout << "用户不存在\n";
    }

    // 4. 清理资源
    sqlite3_finalize(stmt);

    std::string logsql = "INSERT INTO logs (username, action) VALUES ('" + username + "', '" + (loginSuccess ? "Logged in successfully." : "Failed login attempt.") + "');";
    if (executeSQL(logsql, logdb)) std::cout << "登录日志记录成功\n";
    else std::cout << "登录日志记录失败\n";

    return loginSuccess;
}

// 用户登出
bool LogSystem::logoutUser(const char * username)
{
    if (!isLoggedIn()) 
    {std::cout << "无用户登录";
    return false;}

    currentUser.clear();
    std::cout << "用户已登出" << std::endl;
    return true;
}

// 修改用户密码
	bool LogSystem::changePassword(const std::string &oldPassword, const std::string &newPassword) {
	    if (currentUser.empty()) {
	        std::cout << "请登录\n";
	        return false;
	    }
	    if (newPassword.empty()) {
	        std::cout << "新密码不能为空\n";
	        return false;
	    }
	    // --- 步骤 1: 准备并执行 SELECT 查询，使用参数化查询防止SQL注入 ---
	    const char* selectSql = "SELECT salt, password_hash FROM users WHERE username = ?1;";
	    sqlite3_stmt* stmt;
	    if (sqlite3_prepare_v2(db, selectSql, -1, &stmt, nullptr) != SQLITE_OK) {
	        std::cerr << "数据库错误 (准备查询): " << sqlite3_errmsg(db) << std::endl;
	        return false;
	    }
	    // 将用户名安全地绑定到 SQL 的 ?1 占位符
	    if (sqlite3_bind_text(stmt, 1, currentUser.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
	        std::cerr << "数据库错误 (绑定参数): " << sqlite3_errmsg(db) << std::endl;
	        sqlite3_finalize(stmt);
	        return false;
	    }
	    std::string salt, storedHash;
	    bool userFound = false;
	    // 执行查询，并检查是否找到了用户
	    if (sqlite3_step(stmt) == SQLITE_ROW) {
	        salt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
	        storedHash = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
	        userFound = true;
	    }
	    sqlite3_finalize(stmt); // 查询结束，释放语句
	    if (!userFound) {
	        std::cout << "用户不存在\n";
	        return false;
	    }
	    // --- 步骤 2: 验证旧密码 ---
	    if (hashPassword(oldPassword, salt) != storedHash) {
	        std::cout << "旧密码错误\n";
	        return false;
	    }
	    // --- 步骤 3: 准备并执行 UPDATE 查询，同样使用参数化查询 ---
	    const char* updateSql = "UPDATE users SET password_hash = ?1 WHERE username = ?2;";
	    if (sqlite3_prepare_v2(db, updateSql, -1, &stmt, nullptr) != SQLITE_OK) {
	        std::cerr << "数据库错误 (准备更新): " << sqlite3_errmsg(db) << std::endl;
	        return false;
	    }
	    std::string newHash = hashPassword(newPassword, salt);
	    // 绑定新密码哈希和用户名
	    if (sqlite3_bind_text(stmt, 1, newHash.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
	        sqlite3_bind_text(stmt, 2, currentUser.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
	        std::cerr << "数据库错误 (绑定更新参数): " << sqlite3_errmsg(db) << std::endl;
	        sqlite3_finalize(stmt);
	        return false;
	    }
	    // 执行更新
	    if (sqlite3_step(stmt) == SQLITE_DONE) {
	        std::cout << "密码修改成功\n";
	        sqlite3_finalize(stmt);
	        return true;
	    } else {
	        std::cerr << "密码更新失败: " << sqlite3_errmsg(db) << std::endl;
	        sqlite3_finalize(stmt);
	        return false;
	    }
	}

// 删除用户
bool LogSystem::deleteUser(const std::string &password){
    if(currentUser.empty()) std::cout << "无用户登录";return false;

    std::string sql = "SELECT salt,password_hash FROM users WHERE username = '" + currentUser + "';"; //sql注入漏洞
    sqlite3_stmt *stmt;

    if(sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,nullptr) != SQLITE_OK)
    {
        std::cout << "数据库错误";
        return false;
    }
    if(sqlite3_step(stmt) == SQLITE_ROW){
        std::string salt = reinterpret_cast<const char*>(sqlite3_column_text(stmt,0));
        std::string storedHash = reinterpret_cast<const char*>(sqlite3_column_text(stmt,1));
        std::string computed = hashPassword(password,salt);
        if(storedHash != computed){
            std::cout << "密码错误";
            sqlite3_finalize(stmt);
            return false;
        }
        sqlite3_finalize(stmt);

        std::string deleteSql = "DELETE FROM users WHERE username = '" + currentUser + "';"; //sql注入漏洞

        if(executeSQL(deleteSql)) std::cout << "用户删除成功";return true;
        if(!executeSQL(deleteSql)) std::cout << "用户删除失败";return false;
    }
    
}

// 是否有用户登录
bool LogSystem::isLoggedIn() const
{
    return !currentUser.empty();
}
bool LogSystem::userExists(const std::string &username)
{
    std::string sql = "SELECT COUNT(*) FROM users WHERE username = '" + username + "';"; //sql注入漏洞
    sqlite3_stmt *stmt;

    if(sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,nullptr) != SQLITE_OK)
    {
        std::cout << "数据库错误";
        return false;
    }
    if(sqlite3_step(stmt) == SQLITE_ROW){
        int count = sqlite3_column_int(stmt,0);
        sqlite3_finalize(stmt);
        return count > 0;
    }
    sqlite3_finalize(stmt);
    return false;
}

// 获取当前登录用户名
const char * LogSystem::getLoggedInUser() const
{
    return currentUser.c_str();
}

// 列出所有注册用户
void LogSystem::listUsers(){
    if(currentUser != "admin"){
        std::cout << "只有管理员才能列出所有用户";
        return;
    }
    std::cout << "=================注册用户列表====================" << std::endl;

    std::string sql = "SELECT username,ID,create_at FROM users;";
    sqlite3_stmt *stmt;

    if(sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,nullptr) != SQLITE_OK)
    {
        std::cout << "数据库错误\n";
        return;
    }

    std::cout << "用户名\t\t注册时间" << std::endl;
    std::cout << "----------------------------------------------" << std::endl;
    
    bool has_rows = false;
    // 使用 while 循环来遍历所有结果行
    while(sqlite3_step(stmt) == SQLITE_ROW){
        has_rows = true; // 标记找到了至少一行
        std::string username = reinterpret_cast<const char*>(sqlite3_column_text(stmt,0));
        std::string ID = reinterpret_cast<const char*>(sqlite3_column_text(stmt,1));
        std::string createAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt,2));
        
        std::cout << ID << "\t\t" << username << "\t\t" << createAt << std::endl;
    }

    if (!has_rows) {
        std::cout << "无注册用户\n";
    }

    // 循环结束后，统一释放资源
    sqlite3_finalize(stmt);
}
