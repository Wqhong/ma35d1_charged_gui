# 配置管理系统测试的CMakeLists.txt

# 设置CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(ConfigSystemTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 目标文件名
set(TARGET_NAME config_system_test)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config_system_tests"
    COMMENT "Removing old executable files"
)

# 查找Google Test库
find_package(GTest REQUIRED)

# 添加配置管理的源代码目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common/config
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
)

# 添加测试源文件
file(GLOB TEST_SOURCES "*.cpp")

# 添加配置管理的源文件
file(GLOB CONFIG_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../../src/common/config/*.cpp")

# 创建测试可执行文件
add_executable(config_system_test ${TEST_SOURCES} ${CONFIG_SOURCES})
add_dependencies(config_system_test clean_old_target)

# 链接Google Test库
target_link_libraries(config_system_test GTest::GTest GTest::Main pthread)

# 添加测试
add_test(NAME ConfigSystemTests COMMAND config_system_test)

# 设置测试的工作目录
set_tests_properties(ConfigSystemTests PROPERTIES
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)