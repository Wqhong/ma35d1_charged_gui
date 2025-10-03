# 日志系统测试的CMakeLists.txt

# 设置CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(LogSystemTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 查找Google Test库
find_package(GTest REQUIRED)

# 添加日志系统的源代码目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)

# 添加测试源文件
file(GLOB TEST_SOURCES "*.cpp")

# 添加日志系统的源文件
file(GLOB LOG_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../../src/log/*.cpp")

# 排除示例文件
list(FILTER LOG_SOURCES EXCLUDE REGEX ".*logexample\.cpp$")

# 创建测试可执行文件
add_executable(log_system_tests ${TEST_SOURCES} ${LOG_SOURCES})

# 链接Google Test库
target_link_libraries(log_system_tests GTest::GTest GTest::Main pthread)

# 添加测试
add_test(NAME LogSystemTests COMMAND log_system_tests)

# 设置测试的工作目录
set_tests_properties(LogSystemTests PROPERTIES
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)