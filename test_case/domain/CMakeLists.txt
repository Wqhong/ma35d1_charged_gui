cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(DomainTests)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 添加测试
add_executable(charging_gun_test
    charging_gun_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models/charginggun.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging/logmanager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging/logconfig.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging/logutils.cpp
)

# 添加头文件搜索路径
target_include_directories(charging_gun_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging
)

# 链接库
target_link_libraries(charging_gun_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
)

# 设置编译选项
if(CMAKE_COMPILER_IS_GNUCXX)
    target_compile_options(charging_gun_test PRIVATE -Wall -Wextra -pedantic)
endif()

# 设置测试输出目录
set_target_properties(charging_gun_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../bin
)

# 添加测试
enable_testing()
add_test(NAME charging_gun_test COMMAND charging_gun_test)