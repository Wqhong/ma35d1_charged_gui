# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(ChargerTest)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 构建选项 - 是否为ARM平台构建
option(BUILD_FOR_ARM "Build for ARM platform" OFF)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 根据构建平台确定目标文件名
if(BUILD_FOR_ARM)
    set(TARGET_NAME ArmControlTest)
else()
    set(TARGET_NAME LinuxControlTest)
endif()

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMENT "Removing old executable: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
)

# 设置包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${ROOT_DIR}/api
    ${ROOT_DIR}/src/api
    ${ROOT_DIR}/src/infrastructure/logging
)

# 创建测试程序可执行文件 (使用自定义实现)
set(TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/custom_charger_control.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/charger_control_base.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logmanager.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logconfig.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logutils.cpp
)

if(BUILD_FOR_ARM)
    add_executable(ArmControlTest ${TEST_SOURCES})
    add_dependencies(ArmControlTest clean_old_target)
else()
    add_executable(LinuxControlTest ${TEST_SOURCES})
    add_dependencies(LinuxControlTest clean_old_target)
endif()

# 链接 pthread 库
if(BUILD_FOR_ARM)
    target_link_libraries(ArmControlTest pthread)
else()
    target_link_libraries(LinuxControlTest pthread)
endif()