# 日志系统单元测试的CMake配置文件

# 设置CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(LoggingInterfaceTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../ ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 目标文件名
set(TARGET_NAME logging_test)

# 查找Google Test库
find_package(GTest REQUIRED)

# 添加日志系统的源代码目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/logging)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../src)

# 添加测试源文件
file(GLOB TEST_SOURCES "*.cpp")

# 确保包含所有的测试文件
set(TEST_SOURCES ${TEST_SOURCES}
    ${CMAKE_CURRENT_SOURCE_DIR}/legacy_log_manager_compatibility_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/log_manager_test.cpp
)

# 添加日志系统的源文件
file(GLOB LOG_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/logging/*.cpp")

# 排除示例文件和测试文件
list(FILTER LOG_SOURCES EXCLUDE REGEX ".*(logexample|log_demo|logging_test)\.cpp$")

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/logging_interface_test"
    COMMENT "Removing old executable files"
)

# 创建测试可执行文件
add_executable(logging_test ${TEST_SOURCES} ${LOG_SOURCES})
add_dependencies(logging_test clean_old_target)

# 链接Google Test库
target_link_libraries(logging_test GTest::GTest GTest::Main pthread)

# 设置编译选项
target_compile_options(logging_test PRIVATE
    -Wall
    -Wextra
    -pedantic
    -g
    -O0
)

# 设置C++标准
set_target_properties(logging_test PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

# 添加测试到CTest
gtest_discover_tests(logging_test)

# 可选的测试运行配置
# 如需在构建后自动运行测试，请取消下面的注释
# option(RUN_TESTS_AFTER_BUILD "Run tests automatically after building" OFF)
#
# if(RUN_TESTS_AFTER_BUILD)
#     add_custom_command(
#         TARGET logging_interface_test
#         POST_BUILD
#         COMMAND ${CMAKE_COMMAND} -E echo "Running logging interface tests..."
#         COMMAND $<TARGET_FILE:logging_interface_test>
#         WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
#         COMMENT "Running logging interface tests"
#     )
# endif()