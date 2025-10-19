# Error Handling Module Tests

cmake_minimum_required(VERSION 3.10)
project(ErrorHandlingTest)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置项目根目录
set(PROJECT_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR}/../../)

# Add source files for the error handling module
set(ERROR_HANDLING_SOURCES
    ${PROJECT_ROOT_DIR}/src/infrastructure/errorhandling/StdErrorHandler.cpp
    ${PROJECT_ROOT_DIR}/src/infrastructure/errorhandling/ErrorHandlerManager.cpp
)

add_executable(error_handler_test
    error_handler_test.cpp
    error_handler_coverage_test.cpp
    ${ERROR_HANDLING_SOURCES}
)

# 启用覆盖率测试
if(ENABLE_COVERAGE)
    target_compile_options(error_handler_test PRIVATE --coverage)
    target_link_options(error_handler_test PRIVATE --coverage)
endif()

# Add include directories
target_include_directories(error_handler_test
    PRIVATE
        ${PROJECT_ROOT_DIR}/src/infrastructure/errorhandling
        ${GTEST_INCLUDE_DIRS}
)

# 查找GTest包
find_package(GTest REQUIRED)

# Link libraries
target_link_libraries(error_handler_test
    PRIVATE
        GTest::GTest
        GTest::Main
        pthread
)

# Add test
add_test(
    NAME error_handler_test
    COMMAND error_handler_test
)

# Set output directory
set_target_properties(error_handler_test
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${PROJECT_ROOT_DIR}/bin
)