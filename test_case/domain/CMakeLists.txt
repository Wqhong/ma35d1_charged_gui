cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(DomainTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 添加测试用例目录
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging ${CMAKE_CURRENT_BINARY_DIR}/logging)

# 添加充电枪测试
add_executable(charging_gun_test
    charging_gun_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models/charginggun.cpp
)

# 添加日志适配器测试
add_executable(log_adapter_test
    log_adapter_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging/log_adapter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../test_case/include/test_utils.cpp
)

# 添加充电枪测试的头文件搜索路径
target_include_directories(charging_gun_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging
)

# 添加日志适配器测试的头文件搜索路径
target_include_directories(log_adapter_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# 链接充电枪测试库
target_link_libraries(charging_gun_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
)

# 链接日志适配器测试库
target_link_libraries(log_adapter_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
)

# 设置编译选项
target_compile_options(charging_gun_test PRIVATE
    -Wall
    -Wextra
    -pedantic
)

target_compile_options(log_adapter_test PRIVATE
    -Wall
    -Wextra
    -pedantic
)

# 设置测试输出目录
set_target_properties(charging_gun_test log_adapter_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../bin
)

# 添加测试
enable_testing()
add_test(NAME charging_gun_test COMMAND charging_gun_test)
add_test(NAME log_adapter_test COMMAND log_adapter_test)