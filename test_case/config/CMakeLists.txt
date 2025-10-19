# 配置管理系统测试的CMakeLists.txt

# 设置CMake最低版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(ConfigSystemTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 目标文件名
set(TARGET_NAME config_test)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config_system_test"
    COMMENT "Removing old executable files"
)

# 查找Google Test库
find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

# 添加配置管理的源代码目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/config
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
)

# 添加测试源文件，包含所有测试文件
set(TEST_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/config_manager_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/config_manager_coverage_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/config_validator_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/config_source_test.cpp"
)

# 添加配置管理的源文件和相关依赖（排除测试文件、演示文件）
file(GLOB CONFIG_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/config/*.cpp"
)
# 过滤掉演示文件
list(FILTER CONFIG_SOURCES EXCLUDE REGEX ".*config_demo\.cpp$")

# 添加基础设施的其他源文件（如果需要）
file(GLOB INFRASTRUCTURE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/*.cpp")
list(FILTER INFRASTRUCTURE_SOURCES EXCLUDE REGEX ".*config.*\.cpp$")

# 创建测试可执行文件，排除包含main函数的测试文件
add_executable(config_test 
    ${CMAKE_CURRENT_SOURCE_DIR}/config_manager_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/config_manager_coverage_test.cpp
    ${CONFIG_SOURCES} 
    ${INFRASTRUCTURE_SOURCES}
)
add_dependencies(config_test clean_old_target)

# 链接必要的库
target_link_libraries(config_test pthread ${GTEST_LIBRARIES} ${GTEST_MAIN_LIBRARIES})

# 添加测试
add_test(NAME config_test COMMAND config_test)

# 设置测试属性
set_tests_properties(config_test PROPERTIES
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)