# 通信模块测试的CMakeLists.txt

# CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(CommunicationTest LANGUAGES CXX)

# 设置项目根目录
get_filename_component(PROJECT_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)

# 设置测试名称
set(TEST_NAME communication_interface_test)

# 查找必要的包
find_package(Qt5 COMPONENTS Core Test REQUIRED)
find_package(GTest REQUIRED)

# 设置通信模块源文件
set(COMMUNICATION_SOURCES
    mock_communication.cpp
    communication_interface_test.cpp
)# 设置源文件
set(SOURCES
    communication_interface_test.cpp
    ${COMMUNICATION_SOURCES}
)   # 可以添加其他测试源文件

# 添加测试可执行文件
add_executable(${TEST_NAME} ${COMMUNICATION_SOURCES})

# 链接依赖
target_link_libraries(${TEST_NAME} PRIVATE
    GTest::gtest_main
)

# 添加包含目录
target_include_directories(${TEST_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src/communication
        ${CMAKE_SOURCE_DIR}/test_case/include
)

# 添加测试到CTest
gtest_discover_tests(${TEST_NAME})

# 设置编译选项
target_compile_options(${TEST_NAME}
    PRIVATE
        -Wall
        -Wextra
        -Werror
        $<$<CXX_COMPILER_ID:GNU>:-Wpedantic>
)