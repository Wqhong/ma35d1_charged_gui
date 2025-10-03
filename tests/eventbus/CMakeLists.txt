# 设置CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(EventBusTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Google Test库
find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

# 查找Qt库
find_package(Qt5 REQUIRED COMPONENTS Core)

# 添加事件总线源代码目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../api
)

# 添加测试源文件
set(TEST_SOURCES
    event_bus_test.cpp
)

# 添加事件总线源文件（用于测试）
set(EVENT_BUS_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common/eventbus.cpp
)

# 创建测试可执行文件
add_executable(event_bus_tests
    ${TEST_SOURCES}
    ${EVENT_BUS_SOURCES}
)

# 链接GTest库
target_link_libraries(event_bus_tests
    ${GTEST_BOTH_LIBRARIES}
    Qt5::Core
    pthread
)

# 添加测试目标
gtest_discover_tests(event_bus_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventBus"
        TIMEOUT 10
)

# 如果在Qt环境下，确保正确处理Qt的MOC
set_target_properties(event_bus_tests PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 为测试创建一个方便的目标
add_custom_target(run_event_bus_tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_bus_tests
    DEPENDS event_bus_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running EventBus tests..."
)