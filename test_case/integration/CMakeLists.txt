cmake_minimum_required(VERSION 3.10)

# 项目名称
project(IntegrationTests)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 设置目标文件名
set(TARGET_NAME infra_test)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMENT "Removing old executable files"
)

# 设置包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${ROOT_DIR}/src/common
    ${ROOT_DIR}/src/infrastructure/logging
    ${ROOT_DIR}/src/communication
)

# 查找所需的库
find_package(GTest REQUIRED)

# 查找Qt库
find_package(Qt5 REQUIRED COMPONENTS Core)
include_directories(${Qt5Core_INCLUDE_DIRS})

# 创建基础设施层测试可执行文件
add_executable(infra_test
    ${CMAKE_CURRENT_SOURCE_DIR}/infra_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/event_bus_integration_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/log_system_integration_test.cpp
    ${ROOT_DIR}/src/infrastructure/eventbus/EventBus.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logmanager.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logconfig.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logutils.cpp
)
add_dependencies(infra_test clean_old_target)

# 链接库
target_link_libraries(infra_test PRIVATE
    pthread
    ${Qt5Core_LIBRARIES}
    GTest::GTest
    GTest::Main
)

    # 为Qt启用自动moc处理
source_group("Generated Files" FILES ${CMAKE_CURRENT_BINARY_DIR}/*.moc)
set_target_properties(infra_test PROPERTIES AUTOMOC ON)