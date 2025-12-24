#include "BookManage.h"
#include "borrow_system.h"
#include "logsystem.h"
#include "resource_manager.h"

#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "rlImGuiColors.h"
#include <map>
#include <string>

struct Appconfig
{
    ImVec4 accentColor = ImVec4(0.6f, 0.3f, 0.8f, 1.0f);
    ImVec4 backgroundColor = ImVec4(0.05f, 0.05f, 0.1f, 1.0f); 
    //用户窗口
    bool bookwindowopen = false;
    bool borrowwindowopen = false;
    bool returnwindowopen = false;
    bool userinfowindowopen = false;

    //管理员窗口
    bool bookmanagewindowopen = false;
    bool logmanagewindowopen = false;
    bool usersmanagewindowopen = false;
};

// 窗口淡入淡出状态管理
struct WindowFadeState {
    float alpha = 0.0f;
    int lastFrameSeen = -1;
};

static std::map<std::string, WindowFadeState> fadeStates;

// 替代 ImGui::Begin 的辅助函数，带有淡入效果
bool BeginFade(const char* name, bool* p_open = nullptr, ImGuiWindowFlags flags = 0)
{
    int currentFrame = ImGui::GetFrameCount();
    WindowFadeState& state = fadeStates[name];
    
    // 如果超过1帧没见，说明刚重新打开，重置透明度
    if (currentFrame - state.lastFrameSeen > 1) {
        state.alpha = 0.0f;
    }
    state.lastFrameSeen = currentFrame;
    
    // 更新透明度 (速度可调)
    state.alpha += ImGui::GetIO().DeltaTime * 5.0f; 
    if (state.alpha > 1.0f) state.alpha = 1.0f;
    
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, state.alpha);
    return ImGui::Begin(name, p_open, flags);
}

// 替代 ImGui::End 的辅助函数
void EndFade()
{
    ImGui::End();
    ImGui::PopStyleVar();
}

enum Appstate
{
    APP_STATE_LOGIN,
    APP_STATE_LOGINING,
    APP_STATE_REGISTER,
    APP_STATE_USERMAIN,
    APP_STATE_ADMINMAIN
};

static Appconfig app;
static Appstate appstate = APP_STATE_LOGIN;
static Appstate targetState = APP_STATE_USERMAIN; // 登录动画结束后的目标状态
static float loginTimer = 0.0f; // 登录动画计时器

static Font raylibchineseFont;
static ImFont* imguichineseFont = nullptr;

static LogSystem logSystem;
static BookManage bookManage(logSystem);
static BorrowSystem borrowSystem;
static User_borrowinfo_System currentUser_borrowinfo_System;
static MoneySystem currentMoneySystem;

// 淡入淡出控制
static float globalAlpha = 0.0f;
static bool isFadingIn = true;
static Appstate nextState = APP_STATE_LOGIN;

static void draw_bookmanage_window(bool* p_open);
static void draw_usermanagewindow(bool* p_open);
static void draw_logmanagewindow(bool* p_open);

void SwitchState(Appstate newState)
{
    nextState = newState;
    isFadingIn = false;
}


void SetupImGuiStyle() {
    ImGuiStyle& style = ImGui::GetStyle();

    // 基础样式
    style.WindowRounding = 12.0f;
    style.FrameRounding = 8.0f;
    style.PopupRounding = 8.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 8.0f;

    // 间距
    style.WindowPadding = ImVec2(20, 20);
    style.FramePadding = ImVec2(12, 8);
    style.ItemSpacing = ImVec2(12, 8);
    style.ItemInnerSpacing = ImVec2(8, 6);

    // 颜色主题
    ImVec4* colors = style.Colors;

    // 背景颜色
    colors[ImGuiCol_WindowBg] = ImVec4(0.1f, 0.1f, 0.15f, 0.95f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.05f, 0.05f, 0.1f, 0.0f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.15f, 0.15f, 0.2f, 0.95f);

    // 边框
    colors[ImGuiCol_Border] = ImVec4(0.3f, 0.3f, 0.5f, 0.5f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.1f, 0.1f, 0.2f, 0.5f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.2f, 0.2f, 0.3f, 0.7f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.3f, 0.3f, 0.4f, 0.9f);

    // 标题
    colors[ImGuiCol_TitleBg] = ImVec4(0.1f, 0.1f, 0.2f, 0.8f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.2f, 0.2f, 0.3f, 1.0f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.1f, 0.1f, 0.15f, 0.6f);

    // 按钮
    colors[ImGuiCol_Button] = app.accentColor;
    colors[ImGuiCol_ButtonHovered] = ImVec4(app.accentColor.x * 1.2f, app.accentColor.y * 1.2f, app.accentColor.z * 1.2f, 1.0f);
    colors[ImGuiCol_ButtonActive] = ImVec4(app.accentColor.x * 0.8f, app.accentColor.y * 0.8f, app.accentColor.z * 0.8f, 1.0f);

    // 滑块
    colors[ImGuiCol_SliderGrab] = app.accentColor;
    colors[ImGuiCol_SliderGrabActive] = ImVec4(app.accentColor.x * 0.8f, app.accentColor.y * 0.8f, app.accentColor.z * 0.8f, 1.0f);

    // 复选框
    colors[ImGuiCol_CheckMark] = app.accentColor;

    // 选择框
    colors[ImGuiCol_Header] = ImVec4(app.accentColor.x, app.accentColor.y, app.accentColor.z, 0.6f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(app.accentColor.x * 1.2f, app.accentColor.y * 1.2f, app.accentColor.z * 1.2f, 0.8f);
    colors[ImGuiCol_HeaderActive] = ImVec4(app.accentColor.x * 0.8f, app.accentColor.y * 0.8f, app.accentColor.z * 0.8f, 1.0f);

    // 分隔符
    colors[ImGuiCol_Separator] = ImVec4(0.3f, 0.3f, 0.5f, 0.5f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.4f, 0.4f, 0.6f, 0.7f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.5f, 0.5f, 0.7f, 0.9f);

    // 调整大小手柄
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.3f, 0.3f, 0.5f, 0.5f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.4f, 0.4f, 0.6f, 0.7f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.5f, 0.5f, 0.7f, 0.9f);


}

void draw_login_window()
{
    const int window_width = 450;
    const int window_height = 300;
    ImVec2 c1ntr = ImVec2((GetScreenWidth() - window_width)  / 2.0f, (GetScreenHeight() - window_height) / 2.0f);

    ImGui::SetNextWindowPos(c1ntr, ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(window_width, window_height), ImGuiCond_Appearing);

    if (BeginFade("登录", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove))
    {
        ImGui::Text("欢迎使用图书管理系统");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 10));

        static char username[128] = "";
        static char password[128] = "";
        
        ImGui::InputText("用户名", username, IM_ARRAYSIZE(username));
        ImGui::InputText("密码", password, IM_ARRAYSIZE(password), ImGuiInputTextFlags_Password);
        
        static bool loginFailed = false; // 添加静态变量记录失败状态

        // 在按钮上方显示错误信息
        if (loginFailed)
        {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "oh no! 登录失败力！");
        }
        else
        {
            ImGui::Dummy(ImVec2(0, 20));
        }

        // 登录按钮
        if (ImGui::Button("登录", ImVec2(100, 35)))
        {
            if (logSystem.loginUser(username, password))
            {
                loginFailed = false; // 成功时清除错误状态
                // 登录成功，进入加载动画状态
                SwitchState(APP_STATE_LOGINING);
                loginTimer = 0.0f; // 重置计时器

                // 判断是否为管理员 
                if (std::string(username) == "admin")
                {
                    targetState = APP_STATE_ADMINMAIN;
                }
                else
                {
                    targetState = APP_STATE_USERMAIN;
                }
            }
            else
            {
                loginFailed = true; // 标记失败
            }
        }

        ImGui::SameLine();
        
        // 退出按钮
        if (ImGui::Button("退出", ImVec2(100, 35)))
        {
            exit(0); // 直接退出程序
        }
        ImGui::PushStyleColor(ImGuiCol_TextLink, ImVec4(0.58f, 0.0f, 0.827f, 0.7f));
        if (ImGui::TextLink("没有帐户？注册一个:)"))
        {
            SwitchState(APP_STATE_REGISTER);
        }
        ImGui::PopStyleColor();

    }
    EndFade();
}

void draw_register_window()
{
     const int window_width = 450;
    const int window_height = 350;
    ImVec2 c1ntr = ImVec2((GetScreenWidth() - window_width)  / 2.0f, (GetScreenHeight() - window_height) / 2.0f);

    ImGui::SetNextWindowPos(c1ntr, ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(window_width, window_height), ImGuiCond_Appearing);

    if(BeginFade("注册",nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove))
    {
        ImGui::Text("hello 注册界面 !");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 10));

        static char username[128] = "";
        static char password[128] = "";
        static char confirm_password[128] = "";
        
        static bool registerSuccess = false;
        static bool registerFail = false;
        static std::string failMessage = "";

        ImGui::InputText("用户名", username, IM_ARRAYSIZE(username));
        ImGui::InputText("密码", password, IM_ARRAYSIZE(password), ImGuiInputTextFlags_Password);
        ImGui::InputText("确认密码", confirm_password, IM_ARRAYSIZE(confirm_password), ImGuiInputTextFlags_Password);
        
        // 实时检查密码匹配 
        bool passwordsMatch = (std::string(password) == std::string(confirm_password));
        if (!passwordsMatch && strlen(confirm_password) > 0)
        {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "密码不匹配！");
        }

        // 显示结果信息
        if (registerSuccess)
        {
            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "注册成功！请点击返回登录。");
        }
        else if (registerFail)
        {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), failMessage.c_str());
        }
        else
        {
            ImGui::Dummy(ImVec2(0, 20));
        }

        if (ImGui::Button("注册", ImVec2(100, 35)))
        {
            if (!passwordsMatch) 
            {
                registerFail = true;
                failMessage = "密码不匹配，无法注册";
                registerSuccess = false;
            }
            else if (strlen(username) == 0 || strlen(password) == 0) 
            {
                registerFail = true;
                failMessage = "用户名或密码不能为空";
                registerSuccess = false;
            }
            else if (logSystem.registerUser(username, password))
            {
                registerSuccess = true;
                registerFail = false;
                // 注册成功后清空输入框
                memset(username, 0, sizeof(username));
                memset(password, 0, sizeof(password));
                memset(confirm_password, 0, sizeof(confirm_password));
            }
            else
            {
                registerFail = true;
                failMessage = "注册失败 (用户名可能已存在)";
                registerSuccess = false;
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("返回登录", ImVec2(100, 35)))
        {
            SwitchState(APP_STATE_LOGIN);
            // 重置状态
            registerSuccess = false;
            registerFail = false;
        }
    }
    EndFade();
}

static std::vector<searchresult> currentResults; 

// 子窗口：借书
void draw_borrow_window(bool* p_open)
{
    const int width = 800;
    const int height = 600;
    // 居中显示
    ImGui::SetNextWindowPos(ImVec2((GetScreenWidth() - width) / 2.0f, (GetScreenHeight() - height) / 2.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Appearing);
    
    if (BeginFade("借书系统", p_open, ImGuiWindowFlags_NoCollapse))
    {
        ImGui::Text("禁书目录！");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0,10));

        static char searchQuery[256] = "";
        static bool hasSearched = false;
        static book detailedBook;
        static bool openDetailPopup = false;

        ImGui::InputText("搜索关键词", searchQuery, IM_ARRAYSIZE(searchQuery));
        ImGui::SameLine();
        if (ImGui::Button("搜索"))
        {
            currentResults = bookManage.searchbook(searchQuery);
            hasSearched = true;
        }

        ImGui::Dummy(ImVec2(0, 10));
        ImGui::Separator();
        ImGui::Text("搜索结果:");
        ImGui::Dummy(ImVec2(0, 10));

        if (hasSearched && currentResults.empty())
        {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "未找到相关书籍");
        }
        else if (!currentResults.empty())
        {
            bool openSuccessPopup = false;
            bool openFailPopup = false;
            bool openNoMoneyPopup = false;

            // 创建表格显示结果
            if (ImGui::BeginTable("SearchResults", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY))
            {
                ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 50.0f);
                ImGui::TableSetupColumn("书名", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("作者", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("出版社", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("标签", ImGuiTableColumnFlags_WidthFixed, 100.0f);
                ImGui::TableSetupColumn("数量", ImGuiTableColumnFlags_WidthFixed, 60.0f);
                ImGui::TableSetupColumn("操作", ImGuiTableColumnFlags_WidthFixed, 160.0f);
                ImGui::TableHeadersRow();

                for (auto& book : currentResults)
                {
                    ImGui::TableNextRow();
                    
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%d", book.id);

                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%s", book.title.c_str());

                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("%s", book.author.c_str());

                    ImGui::TableSetColumnIndex(3);
                    ImGui::Text("%s", book.publisher.c_str());

                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%s", book.tag.c_str());

                    ImGui::TableSetColumnIndex(5);
                    ImGui::Text("%d", book.total);

                    ImGui::TableSetColumnIndex(6);
                    ImGui::PushID(book.id);
                    if (ImGui::Button("借阅"))   
                    {
                        user_info currentUser;
                        if (currentMoneySystem.getuserfromdb(logSystem.getLoggedInUser(), currentUser))
                        {
                            if (currentUser.balance < 1.0)
                            {
                                openNoMoneyPopup = true;
                            }
                            else
                            {
                                struct book tempBook;
                                tempBook.bookid = std::to_string(book.id);
                                tempBook.title = book.title;
                                tempBook.author = book.author;
                                tempBook.tag = book.tag;
                                
                                if (borrowSystem.borrowBook(logSystem.getLoggedInUser(), tempBook))
                                {
                                    book.total--; 
                                    currentMoneySystem.deductuserbyborrow(logSystem.getLoggedInUser(), 1.0); // 扣除1元余额
                                    openSuccessPopup = true;
                                }
                                else 
                                {
                                    openFailPopup = true;
                                }
                            }
                        }
                        else
                        {
                            openFailPopup = true;
                        }
                    }
                    ImGui::PopID();
                    ImGui::PushID(book.id + 100000); // 避免ID冲突
                    ImGui::SameLine();
                    if (ImGui::Button("详情"))
                    {
                        std::string sql = "SELECT * FROM books WHERE id = " + std::to_string(book.id) + ";";
                        sqlite3_stmt* stmt;
                        if (sqlite3_prepare_v2(bookManage.db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
                            if (sqlite3_step(stmt) == SQLITE_ROW) {
                                detailedBook.bookid = std::to_string(sqlite3_column_int(stmt, 0));
                                detailedBook.title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                                detailedBook.author = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                                detailedBook.isbn = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
                                detailedBook.publish_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
                                detailedBook.pages = sqlite3_column_int(stmt, 5);
                                detailedBook.tag = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
                                detailedBook.description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 11));
                                detailedBook.publisher = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 10));
                                detailedBook.total = sqlite3_column_int(stmt, 9);
                                app.bookwindowopen = true;
                            }
                            sqlite3_finalize(stmt);
                        }
                    }
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }

            if (openSuccessPopup) ImGui::OpenPopup("借阅成功");
            if (openFailPopup) ImGui::OpenPopup("借阅失败");
            if (openNoMoneyPopup) ImGui::OpenPopup("余额不足");
        }
        
        if(app.bookwindowopen)
        {
            
            if (BeginFade("书籍详情", &app.bookwindowopen, ImGuiWindowFlags_NoCollapse))
            {
                ImGui::Text("书名: %s", detailedBook.title.c_str());
                ImGui::Text("作者: %s", detailedBook.author.c_str());
                ImGui::Text("出版社: %s", detailedBook.publisher.c_str());
                ImGui::Text("ISBN: %s", detailedBook.isbn.c_str());
                ImGui::Text("出版日期: %s", detailedBook.publish_date.c_str());
                ImGui::Text("页数: %d", detailedBook.pages);
                ImGui::Text("标签: %s", detailedBook.tag.c_str());
                ImGui::Separator();
                ImGui::TextWrapped("简介: %s", detailedBook.description.c_str());
                ImGui::Separator();
                if (ImGui::Button("关闭", ImVec2(120, 0))) { app.bookwindowopen = false; }
            }
            EndFade(); 
        }
        
        // 借阅成功弹窗
        if (ImGui::BeginPopupModal("借阅成功", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("借阅请求已提交！\n请在用户信息中查看借阅状态:)");
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopupModal("借阅失败", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("借阅失败！\n不是我的问题:p");
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopupModal("余额不足", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("余额不足！\n请充值后再试:)");
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }

    }
    EndFade();
}
static std::vector<returnbook> returnbooks;
// 子窗口：还书
void draw_return_window(bool* p_open)
{
    const int width = 800;
    const int height = 600;
    // 居中显示
    ImGui::SetNextWindowPos(ImVec2((GetScreenWidth() - width) / 2.0f, (GetScreenHeight() - height) / 2.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Appearing);
    
    if (BeginFade("还书系统", p_open, ImGuiWindowFlags_NoCollapse))
    {
        bool openreturnSuccessPopup = false;
        bool openreturnFailPopup = false;

        if (ImGui::BeginTable("ReturnBooksTable", 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY))
        {
        ImGui::Text("%s,你借了这些书", logSystem.getLoggedInUser());
        ImGui::Separator();

        ImGui::TableSetupColumn("借阅ID", ImGuiTableColumnFlags_WidthFixed, 50.0f);
        ImGui::TableSetupColumn("书名", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("借阅日期", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("应还日期", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("逾期/剩余天数", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("操作", ImGuiTableColumnFlags_WidthFixed, 160.0f);
        ImGui::TableHeadersRow();

       

        for (auto& returnbook : currentUser_borrowinfo_System.getuserborrowedbooks(logSystem.getLoggedInUser()))
        {
            ImGui::TableNextRow();
            
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%d", returnbook.return_id);

            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s", returnbook.book_title.c_str());

            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%s", returnbook.borrow_date.c_str());

            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%s", returnbook.return_date.c_str());

            ImGui::TableSetColumnIndex(4);
            if (returnbook.overdue_days > 0)
            {   ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "逾期 %d 天", returnbook.overdue_days);
                currentMoneySystem.deductuserbyfine(logSystem.getLoggedInUser(), returnbook.overdue_days * 10); // 每逾期一天扣除10元!
            }
            else
                ImGui::Text("%d 天", returnbook.rest_days);
        
            ImGui::TableSetColumnIndex(5);
            ImGui::PushID(returnbook.return_id.c_str());
            if (ImGui::Button("归还"))
            {
                int recordId = 0;
                try {
                    recordId = std::stoi(returnbook.return_id);
                } catch (...) {
                    recordId = -1;
                }

                if (recordId > 0 && borrowSystem.returnBook(logSystem.getLoggedInUser(), recordId))
                {
                    openreturnSuccessPopup = true;
                    // 更新借书界面的缓存库存
                    for (auto& book : currentResults)
                    {
                        if (book.title == returnbook.book_title)
                        {
                            book.total++;
                        }
                    }
                }
                else
                {
                    openreturnFailPopup = true;
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
        }
        if (openreturnSuccessPopup) ImGui::OpenPopup("还书成功");
        if (openreturnFailPopup) ImGui::OpenPopup("还书失败");

        if (ImGui::BeginPopupModal("还书成功", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("还书成功！\n(你可以不还的):)");
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }
        if (ImGui::BeginPopupModal("还书失败", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("还书失败！\n(不是我的问题:p)");
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0))) { ImGui::CloseCurrentPopup(); }
            ImGui::EndPopup();
        }
    }
    EndFade();
}

// 子窗口：用户信息
void draw_userinfo_window(bool* p_open)
{
    const int width = 600;
    const int height = 400;
    // 居中显示
    ImGui::SetNextWindowPos(ImVec2((GetScreenWidth() - width) / 2.0f, (GetScreenHeight() - height) / 2.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Appearing);
    
    if (BeginFade("用户信息", p_open, ImGuiWindowFlags_NoCollapse))
    {
        ImGui::Text("当前用户: %s", logSystem.getLoggedInUser());
        ImGui::Separator();
        user_info currentUser;
        if (currentMoneySystem.getuserfromdb(logSystem.getLoggedInUser(), currentUser))
        {
            ImGui::Text("余额: ￥%.2f", currentUser.balance);
            ImGui::Text("逾期罚款总额: ￥%.2f", currentUser.fine);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(0,10));
            ImGui::Text("充值金额:");
            static float rechargeAmount = 0.0f;
            ImGui::InputFloat("##rechargeInput", &rechargeAmount, 10.0f, 100.0f, "%.2f");
            if (ImGui::Button("充值"))
            {
                if (rechargeAmount > 0.0f)
                {   
                    if(currentMoneySystem.rechargeuser(logSystem.getLoggedInUser(), rechargeAmount))
                    rechargeAmount = 0.0f; 
                }
            }
        }
        else
        {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "无法获取用户信息！");
        }
    }
    EndFade();
}

void draw_adminmain()
{
    const int window_width = 320;
    const int window_height = 600;
    
    // 设置在屏幕右侧
    ImVec2 pos = ImVec2(GetScreenWidth() - window_width - 300, (GetScreenHeight() - window_height) / 2.0f);

    ImGui::SetNextWindowPos(pos, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(window_width, window_height), ImGuiCond_FirstUseEver);
    
    if(BeginFade("管理员主界面",nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
    {
        // 顶部用户信息区域
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::Text("欢迎管理员: %s", logSystem.getLoggedInUser());
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 20));
        
        // 按钮样式：横向铺满，高度增加
        float buttonHeight = 45.0f;
        
        if (ImGui::Button("图书管理", ImVec2(-1, buttonHeight)))
        {
            app.bookmanagewindowopen = true;
        }
        ImGui::Dummy(ImVec2(0, 10));

        if (ImGui::Button("用户管理", ImVec2(-1, buttonHeight)))
        {
            app.usersmanagewindowopen = true;
        }
        ImGui::Dummy(ImVec2(0, 10));

        if (ImGui::Button("日志管理", ImVec2(-1, buttonHeight)))
        {
            app.logmanagewindowopen = true;
        }
        
        // 处理子窗口显示
        if (app.bookmanagewindowopen)
        {
            draw_bookmanage_window(&app.bookmanagewindowopen);
        }
        if (app.usersmanagewindowopen)
        {
            draw_usermanagewindow(&app.usersmanagewindowopen);
        }
        if (app.logmanagewindowopen)
        {
            draw_logmanagewindow(&app.logmanagewindowopen);
        }
        ImGui::Dummy(ImVec2(0, 10));

        // 底部退出按钮
        ImGui::Dummy(ImVec2(0, 50));
        if (ImGui::Button("退出登录", ImVec2(-1, buttonHeight)))
        {
            logSystem.logoutUser(logSystem.getLoggedInUser());
            SwitchState(APP_STATE_LOGIN);
        }
        if (ImGui::Button("退出程序", ImVec2(-1, buttonHeight)))
        {
            exit(0);
        }
    }
    EndFade();
}


std::vector<book> getAllBooks() {
    std::vector<book> books;
    
    auto results = bookManage.searchbook("");
    
    for (const auto& result : results) {
        book b;
        b.bookid = std::to_string(result.id);
        b.title = result.title;
        b.author = result.author;
        b.tag = result.tag;
        b.publisher = result.publisher;
        b.total = result.total;
        
        // 从数据库获取完整信息
        std::string sql = "SELECT isbn, published_date, pages, description FROM books WHERE id = " + std::to_string(result.id) + ";";
        sqlite3_stmt* stmt;
        if(sqlite3_prepare_v2(bookManage.db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if(sqlite3_step(stmt) == SQLITE_ROW) {
                const char* isbn_val = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                const char* date_val = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                const char* desc_val = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
                
                b.isbn = isbn_val ? isbn_val : "";
                b.publish_date = date_val ? date_val : "";
                b.pages = sqlite3_column_int(stmt, 2);
                b.description = desc_val ? desc_val : "";
            }
            sqlite3_finalize(stmt);
        }
        books.push_back(b);
    }
    return books;
}

// 获取所有用户
struct UserInfo {
    std::string username;
    std::string id;
    std::string create_at;
};

std::vector<UserInfo> getAllUsers() {
    std::vector<UserInfo> users;
    std::string sql = "SELECT username, id, create_at FROM users;";
    sqlite3_stmt *stmt;
    
    sqlite3* userdb;
    std::string logSystemDbPath = ResourceManager::getInstance().getDatePath("LogSystem.db");
    if(sqlite3_open(logSystemDbPath.c_str(), &userdb) != SQLITE_OK) {
        return users;
    }
    
    if(sqlite3_prepare_v2(userdb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_close(userdb);
        return users;
    }
    
    while(sqlite3_step(stmt) == SQLITE_ROW) {
        UserInfo u;
        u.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        u.id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        u.create_at = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        users.push_back(u);
    }
    sqlite3_finalize(stmt);
    sqlite3_close(userdb);
    return users;
}

// 获取所有日志
struct LogEntry {
    int id;
    std::string username;
    std::string action;
    std::string timestamp;
};

std::vector<LogEntry> getAllLogs() {
    std::vector<LogEntry> logs;
    std::string sql = "SELECT id, username, action, timestamp FROM logs ORDER BY timestamp DESC;";
    sqlite3_stmt *stmt;
    
    sqlite3* logdb;
    std::string logDbPath = ResourceManager::getInstance().getDatePath("Log.db");
    if(sqlite3_open(logDbPath.c_str(), &logdb) != SQLITE_OK) {
        return logs;
    }
    
    if(sqlite3_prepare_v2(logdb, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_close(logdb);
        return logs;
    }
    
    while(sqlite3_step(stmt) == SQLITE_ROW) {
        LogEntry log;
        log.id = sqlite3_column_int(stmt, 0);
        log.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        log.action = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        log.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        logs.push_back(log);
    }
    sqlite3_finalize(stmt);
    sqlite3_close(logdb);
    return logs;
}

void draw_bookmanage_window(bool* p_open)
{
    // 表单字段静态变量（在函数开始处声明，确保整个函数都可以访问）
    static char title[256] = "";
    static char author[256] = "";
    static char isbn[256] = "";
    static char tag[256] = "";
    static char description[512] = "";
    static char publish_date[64] = "";
    static char publisher[256] = "";
    static int pages = 0;
    static int total = 1;
    
    static char searchQuery[256] = "";
    static std::vector<book> allBooks = getAllBooks();
    static bool needsRefresh = true;
    static int selectedBookIndex = -1;
    static book editingBook;
    static bool isEditing = false;
    static bool showAddBook = false;
    static bool showErrorPopup = false;
    static std::string errorMessage = "";
    
    const int width = 1000;
    const int height = 700;
    ImGui::SetNextWindowPos(ImVec2((GetScreenWidth() - width) / 2.0f, (GetScreenHeight() - height) / 2.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_FirstUseEver);
    
    if(BeginFade("图书管理", p_open, ImGuiWindowFlags_NoCollapse))
    {
        ImGui::Text("欢迎来到图书管理系统!");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 10));
        
        // 搜索和刷新
        ImGui::InputText("搜索关键词", searchQuery, IM_ARRAYSIZE(searchQuery));
        ImGui::SameLine();
        if (ImGui::Button("搜索"))
        {
            if (strlen(searchQuery) > 0)
            {
                auto results = bookManage.searchbook(searchQuery);
                allBooks.clear();
                for (const auto& result : results)
                {
                    book b;
                    b.bookid = std::to_string(result.id);
                    b.title = result.title;
                    b.author = result.author;
                    b.tag = result.tag;
                    b.publisher = result.publisher;
                    b.total = result.total;
                    // 从数据库获取信息
                    std::string sql = "SELECT * FROM books WHERE id = " + std::to_string(result.id) + ";";
                    sqlite3_stmt* stmt;
                    if(sqlite3_prepare_v2(bookManage.db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
                        if(sqlite3_step(stmt) == SQLITE_ROW) {
                            b.isbn = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
                            b.publish_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
                            b.pages = sqlite3_column_int(stmt, 5);
                            b.description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 11));
                        }
                        sqlite3_finalize(stmt);
                    }
                    allBooks.push_back(b);
                }
            }
            else
            {
                allBooks = getAllBooks();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("刷新"))
        {
            allBooks = getAllBooks();
            needsRefresh = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("添加图书"))
        {
            showAddBook = true;
            isEditing = false;
            editingBook = book();
            // 清空表单字段
            title[0] = '\0';
            author[0] = '\0';
            isbn[0] = '\0';
            tag[0] = '\0';
            description[0] = '\0';
            publish_date[0] = '\0';
            publisher[0] = '\0';
            pages = 0;
            total = 1;
        }
        
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::Separator();
        
        // 图书列表表格
        if (ImGui::BeginTable("BooksTable", 9, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY))
        {
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 50.0f);
            ImGui::TableSetupColumn("书名", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("作者", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("ISBN", ImGuiTableColumnFlags_WidthFixed, 120.0f);
            ImGui::TableSetupColumn("出版社", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("标签", ImGuiTableColumnFlags_WidthFixed, 100.0f);
            ImGui::TableSetupColumn("数量", ImGuiTableColumnFlags_WidthFixed, 60.0f);
            ImGui::TableSetupColumn("编辑", ImGuiTableColumnFlags_WidthFixed, 80.0f);
            ImGui::TableSetupColumn("删除", ImGuiTableColumnFlags_WidthFixed, 80.0f);
            ImGui::TableHeadersRow();
            
            for (size_t i = 0; i < allBooks.size(); i++)
            {
                ImGui::TableNextRow();
                
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%s", allBooks[i].bookid.c_str());
                
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%s", allBooks[i].title.c_str());
                
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%s", allBooks[i].author.c_str());
                
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%s", allBooks[i].isbn.c_str());
                
                ImGui::TableSetColumnIndex(4);
                ImGui::Text("%s", allBooks[i].publisher.c_str());
                
                ImGui::TableSetColumnIndex(5);
                ImGui::Text("%s", allBooks[i].tag.c_str());
                
                ImGui::TableSetColumnIndex(6);
                ImGui::Text("%d", allBooks[i].total);
                
                ImGui::TableSetColumnIndex(7);
                ImGui::PushID(i);
                if (ImGui::Button("编辑"))
                {
                    editingBook = allBooks[i];
                    isEditing = true;
                    // 填充编辑字段
                    strncpy(title, editingBook.title.c_str(), sizeof(title) - 1);
                    title[sizeof(title) - 1] = '\0';
                    strncpy(author, editingBook.author.c_str(), sizeof(author) - 1);
                    author[sizeof(author) - 1] = '\0';
                    strncpy(isbn, editingBook.isbn.c_str(), sizeof(isbn) - 1);
                    isbn[sizeof(isbn) - 1] = '\0';
                    strncpy(tag, editingBook.tag.c_str(), sizeof(tag) - 1);
                    tag[sizeof(tag) - 1] = '\0';
                    strncpy(description, editingBook.description.c_str(), sizeof(description) - 1);
                    description[sizeof(description) - 1] = '\0';
                    strncpy(publish_date, editingBook.publish_date.c_str(), sizeof(publish_date) - 1);
                    publish_date[sizeof(publish_date) - 1] = '\0';
                    strncpy(publisher, editingBook.publisher.c_str(), sizeof(publisher) - 1);
                    publisher[sizeof(publisher) - 1] = '\0';
                    pages = editingBook.pages;
                    total = editingBook.total;
                    showAddBook = true;
                }
                ImGui::PopID();
                
                ImGui::TableSetColumnIndex(8);
                ImGui::PushID(i + 10000);
                if (ImGui::Button("删除"))
                {
                    int bookId = std::stoi(allBooks[i].bookid);
                    if (bookManage.deletebook(bookId))
                    {
                        // 刷新列表
                        allBooks = getAllBooks();
                    }
                    else
                    {
                        errorMessage = "删除失败！！！！";
                        showErrorPopup = true;
                    }
                }
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        
        // 添加/编辑图书弹窗
        if (showAddBook)
        {
            if (!isEditing)
            {
                // 添加新书时清空字段
                title[0] = '\0';
                author[0] = '\0';
                isbn[0] = '\0';
                tag[0] = '\0';
                description[0] = '\0';
                publish_date[0] = '\0';
                publisher[0] = '\0';
                pages = 0;
                total = 1;
            }
            ImGui::OpenPopup(isEditing ? "编辑图书" : "添加图书");
            showAddBook = false; // 重置标志，避免重复打开
        }
        
        if (ImGui::BeginPopupModal(isEditing ? "编辑图书" : "添加图书", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
    
            ImGui::InputText("书名", title, IM_ARRAYSIZE(title));
            ImGui::InputText("作者", author, IM_ARRAYSIZE(author));
            ImGui::InputText("ISBN", isbn, IM_ARRAYSIZE(isbn));
            ImGui::InputText("标签", tag, IM_ARRAYSIZE(tag));
            ImGui::InputText("出版社", publisher, IM_ARRAYSIZE(publisher));
            ImGui::InputText("出版日期", publish_date, IM_ARRAYSIZE(publish_date));
            ImGui::InputInt("页数", &pages);
            ImGui::InputInt("数量", &total);
            ImGui::InputTextMultiline("简介", description, IM_ARRAYSIZE(description), ImVec2(400, 100));
            
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0)))
            {
                book newBook;
                newBook.title = title;
                newBook.author = author;
                newBook.isbn = isbn;
                newBook.tag = tag;
                newBook.description = description;
                newBook.publish_date = publish_date;
                newBook.publisher = publisher;
                newBook.pages = pages;
                newBook.total = total;
                
                bool success = false;
                if (isEditing)
                {
                    newBook.bookid = editingBook.bookid;
                    success = bookManage.updatebook(newBook);
                }
                else
                {
                    success = bookManage.addbook(newBook);
                }
                
                if (success)
                {
                    allBooks = getAllBooks();
                    isEditing = false;
                    ImGui::CloseCurrentPopup();
                }
                else
                {
                    errorMessage = "操作失败！请检查输入信息是否正确（ISBN可能已存在，或必填字段为空）。";
                    showErrorPopup = true;
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("取消", ImVec2(120, 0)))
            {
                isEditing = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
        
        // 错误提示弹窗
        if (showErrorPopup)
        {
            ImGui::OpenPopup("错误");
        }
        
        if (ImGui::BeginPopupModal("错误", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", errorMessage.c_str());
            ImGui::Separator();
            if (ImGui::Button("确定", ImVec2(120, 0)))
            {
                showErrorPopup = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }
    EndFade();
}

void draw_usermanagewindow(bool* p_open)
{
    const int width = 800;
    const int height = 600;
    ImGui::SetNextWindowPos(ImVec2((GetScreenWidth() - width) / 2.0f, (GetScreenHeight() - height) / 2.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_FirstUseEver);
    
    if(BeginFade("用户管理", p_open, ImGuiWindowFlags_NoCollapse))
    {
        ImGui::Text("用户管理系统");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 10));
        
        static std::vector<UserInfo> allUsers = getAllUsers();
        static bool needsRefresh = true;
        static int userToDelete = -1;
        
        if (ImGui::Button("刷新"))
        {
            allUsers = getAllUsers();
            needsRefresh = false;
        }
        
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::Separator();
        
        // 用户列表表格
        bool open_delete_popup = false;
        if (ImGui::BeginTable("UsersTable", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY))
        {
            ImGui::TableSetupColumn("用户名", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("用户ID", ImGuiTableColumnFlags_WidthFixed, 200.0f);
            ImGui::TableSetupColumn("注册时间", ImGuiTableColumnFlags_WidthFixed, 200.0f);
            ImGui::TableSetupColumn("操作", ImGuiTableColumnFlags_WidthFixed, 100.0f);
            ImGui::TableHeadersRow();
            
            for (size_t i = 0; i < allUsers.size(); i++)
            {
                ImGui::TableNextRow();
                
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%s", allUsers[i].username.c_str());
                
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%s", allUsers[i].id.c_str());
                
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%s", allUsers[i].create_at.c_str());
                
                ImGui::TableSetColumnIndex(3);
                ImGui::PushID(i);
                if (ImGui::Button("删除"))
                {
                    userToDelete = i;
                    open_delete_popup = true;
                }
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        
        if (open_delete_popup)
            ImGui::OpenPopup("确认删除");

        // 删除确认弹窗
        if (ImGui::BeginPopupModal("确认删除", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            if (userToDelete >= 0 && userToDelete < (int)allUsers.size())
            {
                ImGui::Text("确定要删除用户 %s 吗？", allUsers[userToDelete].username.c_str());
                ImGui::Text("三思而后行！");
                ImGui::Separator();
                
                if (ImGui::Button("确定", ImVec2(120, 0)))
                {
                    std::string username = allUsers[userToDelete].username;
                    
                    // 删除用户信息
                    sqlite3* infodb;
                    std::string userInfoDbPath = ResourceManager::getInstance().getDatePath("UserInfo.db");
                    if(sqlite3_open(userInfoDbPath.c_str(), &infodb) == SQLITE_OK) {
                        std::string infosql = "DELETE FROM user_info WHERE username = ?;";
                        sqlite3_stmt* stmt;
                        if(sqlite3_prepare_v2(infodb, infosql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
                            sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
                            sqlite3_step(stmt);
                            sqlite3_finalize(stmt);
                        }
                        sqlite3_close(infodb);
                    }
                    
                    // 删除用户
                    bool userDeleted = false;
                    sqlite3* userdb;
                    std::string logSystemDbPath2 = ResourceManager::getInstance().getDatePath("LogSystem.db");
                    if(sqlite3_open(logSystemDbPath2.c_str(), &userdb) == SQLITE_OK) {
                        std::string sql = "DELETE FROM users WHERE username = ?;";
                        sqlite3_stmt* stmt;
                        if(sqlite3_prepare_v2(userdb, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
                            sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
                            if(sqlite3_step(stmt) == SQLITE_DONE) {
                                userDeleted = true;
                            }
                            sqlite3_finalize(stmt);
                        }
                        sqlite3_close(userdb);
                    }

                    if (userDeleted) {
                        allUsers.erase(allUsers.begin() + userToDelete);
                    }
                    
                    userToDelete = -1;
                    ImGui::CloseCurrentPopup();
                }
                ImGui::SameLine();
                if (ImGui::Button("取消", ImVec2(120, 0)))
                {
                    userToDelete = -1;
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::EndPopup();
        }
    }
    EndFade();
}

void draw_logmanagewindow(bool* p_open)
{
    const int width = 900;
    const int height = 600;
    ImGui::SetNextWindowPos(ImVec2((GetScreenWidth() - width) / 2.0f, (GetScreenHeight() - height) / 2.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Appearing);
    
    if(BeginFade("日志管理", p_open, ImGuiWindowFlags_NoCollapse))
    {
        ImGui::Text("系统操作日志");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 10));
        
        static std::vector<LogEntry> allLogs = getAllLogs();
        static bool needsRefresh = true;
        
        if (ImGui::Button("刷新"))
        {
            allLogs = getAllLogs();
            needsRefresh = false;
        }
        
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::Separator();
        
        // 日志列表表格
        if (ImGui::BeginTable("LogsTable", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY))
        {
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 50.0f);
            ImGui::TableSetupColumn("用户名", ImGuiTableColumnFlags_WidthFixed, 150.0f);
            ImGui::TableSetupColumn("操作", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("时间", ImGuiTableColumnFlags_WidthFixed, 200.0f);
            ImGui::TableHeadersRow();
            
            for (const auto& log : allLogs)
            {
                ImGui::TableNextRow();
                
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%d", log.id);
                
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%s", log.username.c_str());
                
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%s", log.action.c_str());
                
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%s", log.timestamp.c_str());
            }
            ImGui::EndTable();
        }
    }
    EndFade();
}

void draw_usermain()
{
    const int window_width = 320;
    const int window_height = 600;
    
    // 设置在屏幕右侧
    ImVec2 pos = ImVec2(GetScreenWidth() - window_width - 300, (GetScreenHeight() - window_height) / 2.0f);

    ImGui::SetNextWindowPos(pos, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(window_width, window_height), ImGuiCond_FirstUseEver);
    
    if(BeginFade("用户主界面",nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
    {
        // 顶部用户信息区域
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::Text("你好，亲爱的 %s", logSystem.getLoggedInUser());
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 20));
        
        // 按钮样式：横向铺满，高度增加
        float buttonHeight = 45.0f;
        
        if (ImGui::Button("借    书", ImVec2(-1, buttonHeight)))
        {
            app.borrowwindowopen = true;
        }
        ImGui::Dummy(ImVec2(0, 10));

        if (ImGui::Button("还    书", ImVec2(-1, buttonHeight)))
        {
            app.returnwindowopen = true;
        }
        ImGui::Dummy(ImVec2(0, 10));

        if (ImGui::Button("用户信息", ImVec2(-1, buttonHeight)))
        {
            app.userinfowindowopen = true;
        }
        
        // 底部退出按钮
        ImGui::Dummy(ImVec2(0, 50));
        if (ImGui::Button("退出登录", ImVec2(-1, buttonHeight)))
        {
            logSystem.logoutUser(logSystem.getLoggedInUser());
            SwitchState(APP_STATE_LOGIN);
        }
        if (ImGui::Button("退出程序", ImVec2(-1, buttonHeight)))
        {
            exit(0);
        }

        // 处理子窗口显示
        if (app.borrowwindowopen)
        {
            draw_borrow_window(&app.borrowwindowopen);
        }
        if (app.returnwindowopen)
        {
            draw_return_window(&app.returnwindowopen);
        }
        if (app.userinfowindowopen)
        {
            draw_userinfo_window(&app.userinfowindowopen);
        }
    }
    EndFade();
}
int main()
{
    // 初始化资源管理器
    ResourceManager::getInstance().initialize();

    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_TOPMOST);

    InitWindow(800, 600, "LABRARY");

    std::string logoPath = ResourceManager::getInstance().getArtPath("logo.png");
    Texture2D logoTexture = LoadTexture(logoPath.c_str());

    // 初始化后获取屏幕尺寸
    int monitor = GetCurrentMonitor();
    int width = GetMonitorWidth(monitor);
    int height = GetMonitorHeight(monitor);
    
    SetWindowSize(width, height - 1);
    SetWindowPosition(0, 0);
    
    SetTargetFPS(240);
    std::vector<int> codepoint;
    for(int i = 32; i < 128; i++) codepoint.push_back(i);
    for(int i = 0xff00; i <= 0xffef; i++) codepoint.push_back(i); 
    for(int i = 0x4e00; i <= 0x9fff; i++) codepoint.push_back(i);

    std::string fontPath = ResourceManager::getInstance().getFontPath("lolita.ttf");
    Font raylibchinesefont = LoadFontEx(fontPath.c_str(), 32, codepoint.data(), codepoint.size());
    if(raylibchinesefont.texture.id == 0)
    {
        std::cout << "raylib字体加载失败，程序退出" << std::endl;
        CloseWindow();
        return -1;
    }

    rlImGuiSetup(true);

    SetupImGuiStyle();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImFont* imguichinesefont = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 18.0f, nullptr, io.Fonts->GetGlyphRangesChineseFull());
    if(imguichinesefont == nullptr)
    {
        std::cout << "ImGui字体加载失败，程序退出" << std::endl;
        CloseWindow();
        return -1;
    }
    io.FontDefault = imguichinesefont;
    rlImGuiReloadFonts();


    while(!WindowShouldClose())
    {
        if(io.WantCaptureMouse)
        {
            if (IsWindowState(FLAG_WINDOW_MOUSE_PASSTHROUGH))
            {
                ClearWindowState(FLAG_WINDOW_MOUSE_PASSTHROUGH);
            }
        }
        else
        {
            if (!IsWindowState(FLAG_WINDOW_MOUSE_PASSTHROUGH))
            {
                SetWindowState(FLAG_WINDOW_MOUSE_PASSTHROUGH);
            }
        }
        BeginDrawing();
        ClearBackground(BLANK);

        // 更新淡入淡出状态
        if (isFadingIn)
        {
            globalAlpha += GetFrameTime() * 5.0f;
            if (globalAlpha > 1.0f) globalAlpha = 1.0f;
        }
        else
        {
            globalAlpha -= GetFrameTime() * 5.0f;
            if (globalAlpha < 0.0f)
            {
                globalAlpha = 0.0f;
                appstate = nextState;
                isFadingIn = true;
            }
        }

        rlImGuiBegin();
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, globalAlpha);

        if(appstate == APP_STATE_LOGIN)
        {
            draw_login_window();
        }
        else if (appstate == APP_STATE_REGISTER)
        {
            draw_register_window();
        }
        else if(appstate == APP_STATE_LOGINING)
        {
            loginTimer += GetFrameTime();
            
            // int x = (GetScreenWidth() - logoTexture.width) / 2;
            // int y = (GetScreenHeight() - logoTexture.height) / 2 - 50;
            // DrawTexture(logoTexture, x, y, WHITE);
            

            // 绘制进度条
            float progress = loginTimer / 2.0f; // 2秒完成
            if (progress > 1.0f) progress = 1.0f;

            int barWidth = 300;
            int barHeight = 20;
            int barX = (GetScreenWidth() - barWidth) / 2;
            int barY = (GetScreenHeight() - logoTexture.height) / 2 + logoTexture.height + 50;

            // 进度条背景
            DrawRectangle(barX, barY, barWidth, barHeight, GRAY);
            // 进度条前景 - 使用主题颜色
            Color progressColor = { (unsigned char)(app.accentColor.x * 255),
                                  (unsigned char)(app.accentColor.y * 255),
                                  (unsigned char)(app.accentColor.z * 255), 255 };
            DrawRectangle(barX, barY, barWidth * progress, barHeight, progressColor);
            // 进度条边框
            DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);

            // 模拟加载时间，2秒后跳转
            if (loginTimer > 2.0f)
            {
                SwitchState(targetState);
            }
        }
        else if (appstate == APP_STATE_USERMAIN)
        {
            draw_usermain();
        }
        else if (appstate == APP_STATE_ADMINMAIN)
        {
            draw_adminmain();
        }
        ImGui::PopStyleVar();
        rlImGuiEnd();
        EndDrawing();
    }
    rlImGuiShutdown();
    UnloadFont(raylibchinesefont);  
    CloseWindow();
}

#ifdef _WIN32
extern "C" int __stdcall WinMain(void* hInstance, void* hPrevInstance, char* lpCmdLine, int nCmdShow) {
    return main();
}
#endif
