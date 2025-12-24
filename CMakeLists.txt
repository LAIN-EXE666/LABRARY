cmake_minimum_required (VERSION 3.15)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project (LABRARY)

# Option to enable vcpkg integration (users can set this via -DUSE_VCPKG=ON)
option(USE_VCPKG "Use vcpkg for package management" OFF)

if(USE_VCPKG)
  # Try to find vcpkg toolchain in common locations
  if(DEFINED ENV{VCPKG_ROOT})
    set(VCPKG_TOOLCHAIN "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
  elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg/scripts/buildsystems/vcpkg.cmake")
    set(VCPKG_TOOLCHAIN "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg/scripts/buildsystems/vcpkg.cmake")
  else()
    message(WARNING "USE_VCPKG is enabled but vcpkg toolchain not found. "
                    "Please set VCPKG_ROOT environment variable or run cmake with: "
                    "-DCMAKE_TOOLCHAIN_FILE=path/to/vcpkg/scripts/buildsystems/vcpkg.cmake")
  endif()

  if(EXISTS "${VCPKG_TOOLCHAIN}")
    message(STATUS "Using vcpkg toolchain: ${VCPKG_TOOLCHAIN}")
  endif()
endif()

set(CMAKE_CXX_STANDARD 20)

# Find required packages
find_package(OpenSSL REQUIRED)
find_package(unofficial-sqlite3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

# Print package information for user reference
message(STATUS "OpenSSL found: ${OPENSSL_VERSION}")
message(STATUS "SQLite3 found: unofficial-sqlite3")
message(STATUS "ImGui found: CONFIG")
message(STATUS "Raylib found: CONFIG")
message(STATUS "GLFW3 found: CONFIG")
message(STATUS "OpenGL found: ${OPENGL_VERSION}")

file(GLOB_RECURSE SOURCE_FILES "src/*.cpp" "include/*.h")
add_executable (LABRARY "main.cpp" "rlImGui.cpp" "include/logsystem.h" "src/logsystem.cpp" "include/bookmanage.h" "src/bookmanage.cpp" ${SOURCE_FILES} "include/borrow_system.h" "src/borrow_system.cpp" "include/resource_manager.h" "src/resource_manager.cpp" "resources.rc")


target_include_directories(LABRARY PRIVATE "${PROJECT_SOURCE_DIR}/include")
target_include_directories(LABRARY PRIVATE ${OPENSSL_INCLUDE_DIR})
target_link_libraries(LABRARY OpenSSL::SSL OpenSSL::Crypto)
target_link_libraries(LABRARY unofficial::sqlite3::sqlite3)
target_link_libraries(LABRARY raylib)
target_link_libraries(LABRARY imgui::imgui)
target_link_libraries(LABRARY glfw)
target_link_libraries(LABRARY OpenGL::GL)

target_compile_definitions(LABRARY  PRIVATE WIN32 IMGUI_IMPL_OPENGL_RENDERER IMGUI_IMPL_OPENGL_LOADER_GLAD)

if (MSVC)
  target_compile_options(LABRARY PRIVATE /utf-8)
endif()

if (WIN32)
  set_target_properties(LABRARY PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET LABRARY PROPERTY CXX_STANDARD 20)
endif()

# Copy resource directories to build directory after build
add_custom_command(TARGET LABRARY POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/artsrc"
        "$<TARGET_FILE_DIR:LABRARY>/artsrc"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/fonts"
        "$<TARGET_FILE_DIR:LABRARY>/fonts"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/date"
        "$<TARGET_FILE_DIR:LABRARY>/date"
    COMMENT "Copying resource files to build directory..."
)

# Print build output directory information
message(STATUS "Executable will be copied to: $<TARGET_FILE_DIR:LABRARY>")
message(STATUS "Resource directories (artsrc, fonts, date) will be copied alongside the executable")
