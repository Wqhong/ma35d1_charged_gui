# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(ChargerTest)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 构建选项 - 是否为ARM平台构建
option(BUILD_FOR_ARM "Build for ARM platform" OFF)

# 如果是ARM平台构建
if(BUILD_FOR_ARM)
    message("-- 配置ARM构建...")
    
    # 只有在实际的交叉编译环境中才设置特定的架构选项
    # 检查是否使用了ARM交叉编译器
    if(CMAKE_CXX_COMPILER MATCHES "aarch64" OR CMAKE_CXX_COMPILER MATCHES "arm")
        # 根据编译器自动设置架构选项
        if(CMAKE_CXX_COMPILER MATCHES "aarch64")
            message("-- 检测到aarch64编译器，设置相应的编译选项")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv8-a")
        elseif(CMAKE_CXX_COMPILER MATCHES "arm")
            message("-- 检测到arm编译器，设置相应的编译选项")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv7-a")
        endif()
    else()
        message("-- 在非交叉编译环境中，跳过ARM特定编译选项设置")
    endif()
endif()

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 设置当前目录为include目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# 创建测试程序可执行文件 (使用自定义实现)
set(TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/custom_charger_control.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/charger_control_base.cpp
)

if(BUILD_FOR_ARM)
    add_executable(ArmControlTest ${TEST_SOURCES})
else()
    add_executable(LinuxControlTest ${TEST_SOURCES})
endif()

# 链接 pthread 库
if(BUILD_FOR_ARM)
    target_link_libraries(ArmControlTest pthread)
else()
    target_link_libraries(LinuxControlTest pthread)
endif()