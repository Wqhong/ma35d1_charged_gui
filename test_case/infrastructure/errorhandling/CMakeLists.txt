# Error Handling Module Tests

cmake_minimum_required(VERSION 3.10)
project(ErrorHandlingTest)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files for the error handling module
set(ERROR_HANDLING_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/errorhandling/StdErrorHandler.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/errorhandling/ErrorHandlerManager.cpp
)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_CURRENT_SOURCE_DIR}/../../../bin/errorhandling_test"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_CURRENT_SOURCE_DIR}/../../../bin/error_handler_test"
    COMMENT "Removing old executable files"
)

add_executable(errorhandling_test
    error_handler_test.cpp
    error_handler_coverage_test.cpp
    ${ERROR_HANDLING_SOURCES}
)
add_dependencies(errorhandling_test clean_old_target)

# 启用覆盖率测试
if(ENABLE_COVERAGE)
    target_compile_options(errorhandling_test PRIVATE --coverage)
    target_link_options(errorhandling_test PRIVATE --coverage)
endif()

# Add include directories
target_include_directories(errorhandling_test
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/errorhandling
        ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
        ${GTEST_INCLUDE_DIRS}
)

# 查找GTest包
find_package(GTest REQUIRED)

# Link libraries
target_link_libraries(errorhandling_test
    PRIVATE
        GTest::GTest
        GTest::Main
        pthread
)

# Add test
add_test(
    NAME errorhandling_test
    COMMAND errorhandling_test
)

# Set output directory
set_target_properties(errorhandling_test
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../../bin
)