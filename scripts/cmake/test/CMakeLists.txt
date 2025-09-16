# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(ChargerTest)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置源文件
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../simu_test/chargercontroltest.cpp
)

# 构建选项 - 是否为ARM平台构建
option(BUILD_FOR_ARM "Build for ARM platform" OFF)

# 如果是ARM平台构建，设置交叉编译工具链
if(BUILD_FOR_ARM)
    message("-- 配置ARM交叉编译...")
    # 设置交叉编译器前缀（默认为aarch64-linux-gnu-）
    if(NOT DEFINED CMAKE_C_COMPILER)
        set(CMAKE_C_COMPILER ${CROSS_COMPILE_PREFIX}gcc CACHE FILEPATH "C compiler" FORCE)
    endif()
    if(NOT DEFINED CMAKE_CXX_COMPILER)
        set(CMAKE_CXX_COMPILER ${CROSS_COMPILE_PREFIX}g++ CACHE FILEPATH "C++ compiler" FORCE)
    endif()
    # 根据架构设置编译选项
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv8-a")
    elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "arm")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv7-a")
    endif()
endif()

# 输出目录设置
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../../bin)

# 创建可执行文件
if(BUILD_FOR_ARM)
    add_executable(ArmControlTest ${SOURCES})
    # 添加include目录
    target_include_directories(ArmControlTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../include)
else()
    add_executable(LinuxControlTest ${SOURCES})
    # 添加include目录
    target_include_directories(LinuxControlTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../include)
endif()

# 链接 pthread 库
if(BUILD_FOR_ARM)
    target_link_libraries(ArmControlTest pthread)
else()
    target_link_libraries(LinuxControlTest pthread)
endif()