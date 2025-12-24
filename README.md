# LABRARY - Library Management System

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey.svg)](https://www.microsoft.com/windows)

A modern desktop library management system developed in C++ with ImGui and raylib, featuring comprehensive book lending, user management, and system logging capabilities.

## ✨ Features

- 📚 **Complete Book Management**: Add, delete, modify, and search book information with intuitive interface
- 👥 **Role-Based User System**: Support for regular users and administrators with distinct permissions
- 📖 **Advanced Lending System**: Book borrowing, returning, and comprehensive lending record management
- 🔒 **Secure Authentication**: SQLite-based user login with robust permission control
- 📊 **Comprehensive Logging**: Complete operation tracking and audit trail with searchable logs
- 🎨 **Modern GUI**: Beautiful, responsive interface built with ImGui and raylib
- 🔊 **Rich Multimedia**: Background music support and custom icon display
- ⚡ **High Performance**: Efficient C++ backend with SQLite database
- 🌐 **Multi-language Ready**: Built-in support for Chinese characters and localization

## 🚀 Quick Start

### Prerequisites
- **Windows 10/11** with administrator privileges
- **C++17 compatible compiler** (MSVC 2019+ recommended)
- **CMake 3.15+** for building the project
- **Required Libraries**: OpenSSL, SQLite3, ImGui, Raylib, GLFW3, OpenGL

### 📦 Installing Dependencies (Choose One Method)

#### Method 1: Using vcpkg (Recommended)
vcpkg is the easiest way to install all required dependencies:

```bash
# 1. Install vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# 2. Set VCPKG_ROOT environment variable to your vcpkg installation path
# Windows (permanent):
setx VCPKG_ROOT "D:\vcpkg"

# Windows (temporary, current session only):
set VCPKG_ROOT=D:\vcpkg

# Linux/Mac (add to ~/.bashrc or ~/.zshrc for permanent):
export VCPKG_ROOT="/path/to/vcpkg"

# Examples (replace with YOUR actual path):
# - Windows: D:\vcpkg
# - Linux: /home/username/vcpkg
# - Mac: /Users/username/vcpkg

# 3. Install all required dependencies
.\vcpkg install openssl:x64-windows
.\vcpkg install sqlite3:x64-windows
.\vcpkg install imgui:x64-windows
.\vcpkg install raylib:x64-windows
.\vcpkg install glfw3:x64-windows
```

#### Method 2: Manual Installation
Install dependencies manually using system package managers or pre-built binaries:
- OpenSSL: [slproweb.com](https://slproweb.com/products/Win32OpenSSL.html)
- SQLite3: [sqlite.org](https://www.sqlite.org/download.html)
- Other libraries: Install via your preferred package manager

### 1. 📥 Clone & Setup
```bash
git clone https://github.com/LAIN-EXE666/LABRARY.git
cd LABRARY
```

### 2. 🔨 Build the Project

#### Option A: Using vcpkg
```bash
# Create build directory
mkdir build
cd build

# First, set your vcpkg location (example with actual paths):
# Windows Command Prompt:
set VCPKG_ROOT=D:\vcpkg

# Windows PowerShell:
$env:VCPKG_ROOT="D:\vcpkg"

# Linux/Mac:
# export VCPKG_ROOT="/home/user/vcpkg"

# Then configure with environment variable (RECOMMENDED):
cmake .. -DUSE_VCPKG=ON

# OR manually specify toolchain file (replace with YOUR actual vcpkg path):
cmake .. -DCMAKE_TOOLCHAIN_FILE=D:/vcpkg/scripts/buildsystems/vcpkg.cmake

# Build the project
cmake --build . --config Release
```

> ⚠️ **Important**: Replace `D:\vcpkg` with your actual vcpkg installation path!

#### Option B: Using system-installed dependencies
```bash
# Create build directory
mkdir build
cd build

# Configure (assumes dependencies are in system paths)
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the project
cmake --build . --config Release
```

#### Option C: Using environment variable
```bash
# Set VCPKG_ROOT environment variable, then:
mkdir build && cd build
cmake .. -DUSE_VCPKG=ON
cmake --build . --config Release
```

### 3. 🎮 Run the Application
```bash
# Navigate to build directory and run
.\Release\LABRARY.exe

# Or simply double-click LABRARY.exe in the build directory
```

> ✨ **Automatic Resource Copy**: The build system automatically copies all required resource files (fonts, art, databases) to the build output directory, so the executable can run standalone without needing the source directory.

### 4. 🎯 First-Time Setup
- The application will automatically create database files on first run
- Default administrator account: **admin** / **admin123**
- Default user account: **user** / **user123**

## 📁 Project Structure

```
LABRARY/                          # 🏠 Project Root (14MB - Optimized)
├── 📄 Configuration Files
│   ├── CMakeLists.txt           # CMake build configuration
│   ├── resources.rc             # Windows resource file
│   └── .gitignore               # Git ignore rules
│
├── 🔧 Development Environment
│   └── .vscode/                 # VSCode configuration
│       ├── launch.json          # Debug configuration
│       └── settings.json        # Editor settings
│
├── 💻 Source Code
│   ├── main.cpp                 # Application entry point & UI
│   ├── rlImGui.cpp              # ImGui-raylib integration
│   ├── src/                     # Core implementation modules
│   │   ├── BookManage.cpp       # Book management logic
│   │   ├── borrow_system.cpp    # Lending system implementation
│   │   └── logsystem.cpp        # Logging and authentication
│   └── include/                 # Header files
│       ├── BookManage.h
│       ├── borrow_system.h
│       ├── logsystem.h
│       └── [ImGui headers...]   # UI framework headers
│
├── 🎨 Assets & Resources
│   ├── artsrc/                  # Media assets
│   │   ├── logo.ico             # Application icon
│   │   ├── logo.png             # UI logo image
│   │   └── 不思議の国.ogg        # Background music
│   └── fonts/                   # Typography
│       └── lolita.ttf           # Chinese font support
│
└── 📊 Data & Documentation
    ├── date/                    # Database directory
    │   └── initialize_book.sql  # Database schema
    └── README.md                # This file
```

## 📖 User Guide

### 👤 User Roles & Permissions

#### 📚 Regular User Features
- 📖 **Browse Books**: View complete book catalog with search and filtering
- 🔍 **Advanced Search**: Find books by title, author, ISBN, or category
- 📋 **Borrow Management**: Borrow and return books with due date tracking
- 📊 **Personal History**: View personal borrowing history and current loans
- ⚙️ **Profile Settings**: Update personal information and preferences

#### 👨‍💼 Administrator Features
- 🎯 **All User Features**: Complete access to regular user capabilities
- 📚 **Book Management**: Add, edit, delete, and manage book inventory
- 👥 **User Administration**: Create, modify, and deactivate user accounts
- 📊 **System Analytics**: View borrowing statistics and system usage reports
- 🔍 **Audit Logs**: Complete access to system operation logs and history
- 🛠️ **Database Tools**: Database maintenance and backup operations
- ⚙️ **System Configuration**: Configure system settings and policies

### 🔐 Default Access Credentials
- **Administrator**: Username `admin` | Password `admin123`
- **Regular User**: Username `user` | Password `user123`

> ⚠️ **Security Note**: Change default passwords immediately after first login!

### 🗄️ Database Management

#### Automatic Initialization
The system creates and initializes all necessary database files on first run:
- **BookManage.db**: Book catalog and inventory
- **UserInfo.db**: User accounts and authentication
- **BorrowRecords.db**: Lending transaction history
- **Log.db**: System operation logs
- **LogSystem.db**: Authentication and security logs

#### Manual Reset
To reset the system to factory defaults:
1. Close the application
2. Delete all `.db` files from the `date/` directory
3. Restart the application (databases will be recreated)

---

## 🛠️ Development Guide

### 🔧 Build Configurations

#### Debug Mode (Development)
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug
```
- Full debug symbols and logging
- Development-time performance monitoring
- Detailed error reporting

#### Release Mode (Production)
```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```
- Optimized performance and minimal size
- Production-ready executables
- Enhanced security features

### 📝 Adding New Features

#### 1. Backend Logic
```cpp
// Include appropriate headers in include/
// Implement functionality in src/
// Follow existing naming conventions
```

#### 2. Database Integration
- Update SQL schemas in `date/initialize_book.sql`
- Implement database operations in relevant modules
- Ensure proper error handling and data validation

#### 3. UI Integration
- Add ImGui controls in `main.cpp`
- Follow the existing UI layout patterns
- Implement proper state management

### 🏗️ Architecture Overview

The system follows a modular architecture:
- **UI Layer**: ImGui-based interface in `main.cpp`
- **Business Logic**: Core functionality in `src/` modules
- **Data Layer**: SQLite database operations
- **Integration**: raylib + ImGui bridge in `rlImGui.cpp`

## 🔧 Troubleshooting & FAQ

### ❓ Common Issues & Solutions

#### **🚀 Application Won't Start**
**Problem**: Missing DLL errors or application crashes on startup

**Solution**: Ensure all required DLL files are in the executable directory:
```
raylib.dll           # Graphics framework
sqlite3.dll          # Database engine
libcrypto-3-x64.dll  # Encryption library
glfw3.dll            # Window management
```

#### **🔤 Text Display Issues**
**Problem**: Chinese characters not displaying correctly

**Solution**:
- Verify `fonts/lolita.ttf` exists in the fonts directory
- Check font file integrity (should be ~11MB)
- Restart the application after font verification

#### **🔨 Build Failures**
**Problem**: Compilation errors or missing header files

**Solution**:
- Verify all files in `include/` directory are present
- Check CMake installation (version 3.15+)
- Ensure C++17 compatible compiler is installed
- **Check dependency installation**: Make sure all required libraries are installed
  ```bash
  # With vcpkg, verify packages are installed:
  vcpkg list
  ```
- Clean build directory and rebuild:
  ```bash
  rm -rf build
  mkdir build && cd build && cmake .. && cmake --build .
  ```

#### **📦 Missing Dependencies**
**Problem**: CMake cannot find required packages (OpenSSL, ImGui, etc.)

**Solution**:
1. **Using vcpkg**: Ensure toolchain is specified correctly:
   ```bash
   # Method 1: Set environment variable (RECOMMENDED)
   # Windows Command Prompt:
   set VCPKG_ROOT=D:\vcpkg

   # Windows PowerShell:
   $env:VCPKG_ROOT="D:\vcpkg"

   # Linux/Mac:
   export VCPKG_ROOT="/path/to/vcpkg"

   # Then run:
   cmake .. -DUSE_VCPKG=ON

   # Method 2: Direct toolchain specification
   cmake .. -DCMAKE_TOOLCHAIN_FILE=D:/vcpkg/scripts/buildsystems/vcpkg.cmake
   ```

   > ⚠️ **Important**: Replace `D:\vcpkg` with YOUR actual vcpkg installation path

2. **Check package installation**:
   ```bash
   # List installed vcpkg packages
   vcpkg list

   # Install missing packages
   vcpkg install <package-name>:x64-windows
   ```

3. **Manual library paths**: If using manual installation, specify paths:
   ```bash
   cmake .. -DOpenSSL_ROOT=C:/OpenSSL-Win64
   ```

4. **Set VCPKG_ROOT environment variable**:
   ```bash
   # Windows Command Prompt
   set VCPKG_ROOT=D:\vcpkg

   # Windows PowerShell
   $env:VCPKG_ROOT="D:\vcpkg"

   # Linux/Mac
   export VCPKG_ROOT=/path/to/vcpkg
   ```

#### **💾 Database Issues**
**Problem**: Database operations failing or data corruption

**Solution**:
- Verify `date/` directory exists with write permissions
- Check disk space (minimum 50MB recommended)
- Reset database by deleting `.db` files and restarting
- Check `date/initialize_book.sql` exists and is readable

#### **🎵 Audio Issues**
**Problem**: Background music not playing

**Solution**:
- Verify `artsrc/不思議の国.ogg` file exists (963KB)
- Check system audio settings and volume
- Ensure audio drivers are properly installed

---

## 📄 License & Legal

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

### Third-Party Licenses
- **raylib**: Licensed under Zlib/libpng License
- **ImGui**: Licensed under MIT License
- **SQLite3**: Public Domain
- **FontAwesome Icons**: CC BY 4.0 License

---

## 🤝 Contributing Guidelines

We welcome contributions to improve LABRARY! Here's how you can help:

### 🐝 Reporting Issues
- Use the [GitHub Issues](https://github.com/yourusername/LABRARY/issues) page
- Provide detailed bug reports with steps to reproduce
- Include system information (OS, compiler, build type)

### 💡 Feature Requests
- Open an issue with the "enhancement" label
- Provide clear description of the proposed feature
- Explain the use case and benefits

### 🔧 Code Contributions
1. **Fork** the repository
2. **Create** a feature branch: `git checkout -b feature/amazing-feature`
3. **Commit** your changes: `git commit -m 'Add amazing feature'`
4. **Push** to the branch: `git push origin feature/amazing-feature`
5. **Open** a Pull Request with detailed description

### 📋 Code Standards
- Follow existing code style and naming conventions
- Add appropriate comments for complex logic
- Include error handling for all database operations
- Test thoroughly before submitting Pull Requests

---

## 📊 Project Statistics

- **Languages**: C++, CMake, SQL
- **Framework**: ImGui + raylib
- **Database**: SQLite3
- **Platform**: Windows 10/11
- **Project Size**: 14MB (optimized)
- **Lines of Code**: ~15,000 LOC
- **Build Time**: ~2 minutes (Release mode)

---

## 📋 Changelog

### 🎉 v1.0.0 (2024-12-20) - Initial Release

#### ✨ Features Added
- 📚 Complete book management system with CRUD operations
- 👥 Role-based user authentication and authorization
- 📖 Advanced lending system with due date tracking
- 📊 Comprehensive logging and audit trail
- 🎨 Modern ImGui-based graphical interface
- 🔊 Multimedia support (background music, custom icons)
- 🌐 Multi-language support (Chinese characters)
- 🔧 CMake build system for easy compilation

#### 🛠️ Technical Specifications
- **Architecture**: Modular C++17 with SQLite backend
- **UI Framework**: ImGui with raylib integration
- **Database**: Multiple SQLite databases for data separation
- **Build System**: CMake 3.15+ with Debug/Release configurations
- **Platform**: Optimized for Windows 10/11

#### 🔧 Development Tools
- **IDE Support**: VSCode configuration included
- **Debug Support**: Comprehensive logging and error reporting
- **Documentation**: Complete README with build instructions
- **Code Quality**: Clean, commented, and maintainable codebase

---

## 🙏 Acknowledgments

Special thanks to:
- **raylib team** for the amazing graphics library
- **ImGui developers** for the immediate mode GUI framework
- **SQLite team** for the reliable embedded database
- **FontAwesome** for the beautiful icon set
- All contributors and users who help improve this project

---

## 📞 Support & Contact

- **🐛 Bug Reports**: [GitHub Issues](https://github.com/yourusername/LABRARY/issues)
- **💡 Feature Requests**: [GitHub Discussions](https://github.com/yourusername/LABRARY/discussions)
- **📧 Email**: your.email@example.com
- **📖 Documentation**: [Wiki](https://github.com/yourusername/LABRARY/wiki)

---

<div align="center">

**⭐ Star this project if you find it helpful!**

**🔄 Fork and contribute to make it even better!**

---

*Built with ❤️ using C++, ImGui, and raylib*

*Last updated: December 20, 2024*

</div>
