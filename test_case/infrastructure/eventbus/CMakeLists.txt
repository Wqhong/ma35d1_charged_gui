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
set(TARGET_NAME eventbus_test)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/event_bus_test"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/event_pool_test"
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
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/eventbus
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
)

# 添加重构后的事件总线源文件
set(EVENT_BUS_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/eventbus/eventbus.cpp
)

# === EventBus测试 ===
# 单独构建每个测试文件，避免多个main函数冲突

# 测试文件1
add_executable(event_bus_test event_bus_test.cpp ${EVENT_BUS_SOURCES})
add_dependencies(event_bus_test clean_old_target)
target_include_directories(event_bus_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../api
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/eventbus
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
)
target_link_libraries(event_bus_test PRIVATE
    ${GTEST_BOTH_LIBRARIES}
    GTest::GTest
    GTest::Main
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)
set_target_properties(event_bus_test PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
target_compile_options(event_bus_test PRIVATE -pthread)
gtest_discover_tests(event_bus_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventBus"
        TIMEOUT 10
)

# 测试文件2
add_executable(new_event_bus_test new_event_bus_test.cpp ${EVENT_BUS_SOURCES})
add_dependencies(new_event_bus_test clean_old_target)
target_include_directories(new_event_bus_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../api
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/eventbus
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
)
target_link_libraries(new_event_bus_test PRIVATE
    ${GTEST_BOTH_LIBRARIES}
    GTest::GTest
    GTest::Main
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)
set_target_properties(new_event_bus_test PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
target_compile_options(new_event_bus_test PRIVATE -pthread)
gtest_discover_tests(new_event_bus_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventBus"
        TIMEOUT 10
)

# 测试文件3
add_executable(event_pool_test event_pool_test.cpp ${EVENT_BUS_SOURCES})
add_dependencies(event_pool_test clean_old_target)
target_include_directories(event_pool_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../api
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/eventbus
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
)
target_link_libraries(event_pool_test PRIVATE
    ${GTEST_BOTH_LIBRARIES}
    GTest::GTest
    GTest::Main
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)
set_target_properties(event_pool_test PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
target_compile_options(event_pool_test PRIVATE -pthread)
gtest_discover_tests(event_pool_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventBus"
        TIMEOUT 10
)

# 测试文件4
add_executable(event_bus_enhanced_test event_bus_enhanced_test.cpp ${EVENT_BUS_SOURCES})
add_dependencies(event_bus_enhanced_test clean_old_target)
target_include_directories(event_bus_enhanced_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../api
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/eventbus
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
)
target_link_libraries(event_bus_enhanced_test PRIVATE
    ${GTEST_BOTH_LIBRARIES}
    GTest::GTest
    GTest::Main
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)
set_target_properties(event_bus_enhanced_test PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
target_compile_options(event_bus_enhanced_test PRIVATE -pthread)
gtest_discover_tests(event_bus_enhanced_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        LABELS "EventBus"
        TIMEOUT 10
)

# 允许测试在没有GUI的环境中运行
if(DEFINED ENV{DISPLAY})
    message(STATUS "DISPLAY environment variable is set, GUI tests may run")
else()
    message(STATUS "DISPLAY environment variable is not set, running without GUI")
    add_definitions(-DQT_QPA_PLATFORM=offscreen)
endif()

# === 便捷目标 ===
# 为EventBus测试创建一个方便的目标
add_custom_target(run_all_eventbus_tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_bus_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/new_event_bus_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_pool_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_bus_enhanced_test
    DEPENDS event_bus_test new_event_bus_test event_pool_test event_bus_enhanced_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running all EventBus tests..."
)

# 为单个测试创建便捷目标
add_custom_target(run_event_bus_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_bus_test
    DEPENDS event_bus_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running event_bus_test..."
)

add_custom_target(run_new_event_bus_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/new_event_bus_test
    DEPENDS new_event_bus_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running new_event_bus_test..."
)

add_custom_target(run_event_pool_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_pool_test
    DEPENDS event_pool_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running event_pool_test..."
)

add_custom_target(run_event_bus_enhanced_test
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/event_bus_enhanced_test
    DEPENDS event_bus_enhanced_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running event_bus_enhanced_test..."
)