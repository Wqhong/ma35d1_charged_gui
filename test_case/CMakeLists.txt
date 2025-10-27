cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(Tests)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Widgets Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 包含子目录中的测试 - 按照四层架构组织
add_subdirectory(domain)
add_subdirectory(integration)
add_subdirectory(infrastructure)
add_subdirectory(api)
add_subdirectory(application)
add_subdirectory(presentation)
add_subdirectory(mocks)
add_subdirectory(utils)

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
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../bin
)