# 设置项目名称
project(InfraCoverageTest)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Widgets Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 添加日志系统子目录
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging logging)

# 添加覆盖测试目标
add_executable(infra_coverage_test
    infra_coverage_test.cpp
)

# 添加事件总线批处理测试目标
add_executable(EventBusBatchTest
    EventBusBatchTest.cpp
)

# 包含头文件目录
target_include_directories(infra_coverage_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/config
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/errorhandling
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging
    ${GTEST_INCLUDE_DIRS}
)

# 链接库
target_link_libraries(infra_coverage_test PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::Test
    GTest::GTest
    GTest::Main
    pthread
    logging
)

# 设置编译选项
if(CMAKE_COMPILER_IS_GNUCXX)
    target_compile_options(infra_coverage_test PRIVATE -Wall -Wextra -pedantic)
endif()

# 启用测试
enable_testing()

# 添加测试
add_test(NAME infra_coverage_test COMMAND infra_coverage_test)

# 设置测试输出目录
set_target_properties(infra_coverage_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../bin
)

# 创建事件总线库
add_library(eventbus_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus/EventBus.cpp
)

# 为eventbus_lib添加Qt5依赖
target_link_libraries(eventbus_lib PRIVATE Qt5::Core)

# 测试EventBusBatchTest - 修复版本
add_executable(EventBusBatchTest 
    EventBusBatchTest.cpp
)
set_target_properties(EventBusBatchTest PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    COMPILE_FLAGS "-fpermissive"
)

# 为库文件设置包含目录
target_include_directories(eventbus_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus
)

# 添加Qt5依赖
target_link_libraries(EventBusBatchTest PRIVATE
    eventbus_lib
    Qt5::Core
    gtest
    pthread
)

# 添加包含目录 - 使用绝对路径
target_include_directories(EventBusBatchTest PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus
    ${GTEST_INCLUDE_DIRS}
)

# 链接必要的库
target_link_libraries(EventBusBatchTest PRIVATE
    ${GTEST_LIBRARIES}
    Qt5::Core
    pthread
)

# 添加测试
add_test(NAME EventBusBatchTest COMMAND EventBusBatchTest)