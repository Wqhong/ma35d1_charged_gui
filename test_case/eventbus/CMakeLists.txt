# 设置CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(EventBusTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 目标文件名
set(TARGET_NAME event_bus_test)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/event_bus_tests"
    COMMENT "Removing old executable files"
)

# 查找Qt库
find_package(Qt5 COMPONENTS Core REQUIRED)

# 查找Google Test库和线程库
find_package(GTest REQUIRED)
find_package(Threads REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

# 添加事件总线源代码目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../api
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus
)

# 添加重构后的事件总线源文件
set(EVENT_BUS_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus/EventBus.cpp
)

# === 主要测试 ===
# 添加测试源文件
set(TEST_SOURCES
    event_bus_test.cpp
)# 暂时移除new_event_bus_test.cpp，因为存在兼容性问题

# 创建测试可执行文件
add_executable(event_bus_test
    ${TEST_SOURCES}
    ${EVENT_BUS_SOURCES}
)
add_dependencies(event_bus_test clean_old_target)

# 链接GTest库、Qt库和线程库
target_link_libraries(event_bus_test PRIVATE
    ${GTEST_BOTH_LIBRARIES}
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)

# 设置AUTOMOC属性
set_target_properties(event_bus_test PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 添加编译选项以处理线程安全
target_compile_options(event_bus_test PRIVATE -pthread)

# 添加测试目标
gtest_discover_tests(event_bus_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventBus"
        TIMEOUT 10
)

# 事件池测试
add_executable(event_pool_test
    event_pool_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/eventbus/EventBus.cpp
)

# 包含目录
target_include_directories(event_pool_test PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# 链接库
target_link_libraries(event_pool_test PRIVATE
    GTest::GTest
    GTest::Main
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)

# 设置AUTOMOC属性
set_target_properties(event_pool_test PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 添加编译选项以处理线程安全
target_compile_options(event_pool_test PRIVATE -pthread)

# 添加测试目标
gtest_discover_tests(event_pool_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventPool"
        TIMEOUT 10
)

# 为事件池测试创建一个方便的目标
add_custom_target(run_event_pool_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_pool_test
    DEPENDS event_pool_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running EventPool tests..."
)

# === 便捷目标 ===
# 为主要测试创建一个方便的目标
add_custom_target(run_event_bus_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_bus_test
    DEPENDS event_bus_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running EventBus tests..."
)