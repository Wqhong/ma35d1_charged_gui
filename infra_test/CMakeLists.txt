# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(InfrastructureTest)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 构建选项 - 是否为ARM平台构建
option(BUILD_FOR_ARM "Build for ARM platform" OFF)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 设置包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${ROOT_DIR}/src/common
    ${ROOT_DIR}/src/log
    ${ROOT_DIR}/src/communication
)

# 查找所需的库
find_package(GTest REQUIRED)

# 查找Qt库
find_package(Qt5 REQUIRED COMPONENTS Core)
include_directories(${Qt5Core_INCLUDE_DIRS})

# 基础设施层测试源文件
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/infra_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/event_bus_integration_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/log_system_integration_test.cpp
)

# 公共组件源文件
source_group(TREE ${ROOT_DIR}/src/common FILES
    ${ROOT_DIR}/src/common/eventbus.cpp
)

# 日志系统源文件
source_group(TREE ${ROOT_DIR}/src/log FILES
    ${ROOT_DIR}/src/log/logmanager.cpp
    ${ROOT_DIR}/src/log/logconfig.cpp
    ${ROOT_DIR}/src/log/logutils.cpp
)

# 创建基础设施层测试可执行文件
if(BUILD_FOR_ARM)
    add_executable(ArmInfraTest
        ${CMAKE_CURRENT_SOURCE_DIR}/infra_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/event_bus_integration_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/log_system_integration_test.cpp
        ${ROOT_DIR}/src/common/eventbus.cpp
        ${ROOT_DIR}/src/log/logmanager.cpp
        ${ROOT_DIR}/src/log/logconfig.cpp
        ${ROOT_DIR}/src/log/logutils.cpp
    )
else()
    add_executable(LinuxInfraTest
        ${CMAKE_CURRENT_SOURCE_DIR}/infra_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/event_bus_integration_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/log_system_integration_test.cpp
        ${ROOT_DIR}/src/common/eventbus.cpp
        ${ROOT_DIR}/src/log/logmanager.cpp
        ${ROOT_DIR}/src/log/logconfig.cpp
        ${ROOT_DIR}/src/log/logutils.cpp
    )
endif()

# 链接库
if(BUILD_FOR_ARM)
    target_link_libraries(ArmInfraTest pthread
        ${Qt5Core_LIBRARIES}
    )

    # 为Qt启用自动moc处理
    source_group("Generated Files" FILES ${CMAKE_CURRENT_BINARY_DIR}/*.moc)
    set_target_properties(ArmInfraTest PROPERTIES AUTOMOC ON)
else()
    target_link_libraries(LinuxInfraTest pthread GTest::GTest GTest::Main
        ${Qt5Core_LIBRARIES}
    )

    # 为Qt启用自动moc处理
    source_group("Generated Files" FILES ${CMAKE_CURRENT_BINARY_DIR}/*.moc)
    set_target_properties(LinuxInfraTest PROPERTIES AUTOMOC ON)
endif()