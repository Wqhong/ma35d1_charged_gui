cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(DomainTests)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 直接设置输出目录到项目根目录的bin文件夹
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../../bin)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 添加测试用例目录
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging ${CMAKE_CURRENT_BINARY_DIR}/logging)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/domain_test"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/charging_gun_test"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/log_adapter_test"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/charging_gun_selection_test"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/charging_gun_repository_test"
    COMMENT "Removing old executable files"
)

# 充电枪测试
add_executable(charging_gun_test
    charging_gun_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models/charginggun.cpp
)
add_dependencies(charging_gun_test clean_old_target)

# 充电枪测试的头文件搜索路径
target_include_directories(charging_gun_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# 链接充电枪测试库
target_link_libraries(charging_gun_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
)

# 日志适配器测试
add_executable(log_adapter_test
    log_adapter_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging/log_adapter.cpp
)
add_dependencies(log_adapter_test clean_old_target)

# 日志适配器测试的头文件搜索路径
target_include_directories(log_adapter_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# 链接日志适配器测试库
target_link_libraries(log_adapter_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
)

# 设置编译选项
function(set_test_compile_options TARGET)
    target_compile_options(${TARGET} PRIVATE
        -Wall
        -Wextra
        -pedantic
    )
    # 输出目录已在全局设置
endfunction()

# 充电枪选择测试
add_executable(charging_gun_selection_test
    charging_gun_selection_test.cpp
)
add_dependencies(charging_gun_selection_test clean_old_target)

# 充电枪选择测试的头文件搜索路径
target_include_directories(charging_gun_selection_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/statemanagement
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/ui/mainwindow
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/business
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# 链接充电枪选择测试库
target_link_libraries(charging_gun_selection_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
)

set_test_compile_options(charging_gun_test)
set_test_compile_options(log_adapter_test)
set_test_compile_options(charging_gun_selection_test)

# 添加测试
enable_testing()
add_test(NAME charging_gun_test COMMAND charging_gun_test)
add_test(NAME log_adapter_test COMMAND log_adapter_test)
add_test(NAME charging_gun_selection_test COMMAND charging_gun_selection_test)

# 添加便捷目标
add_custom_target(run_domain_tests
    COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_CURRENT_SOURCE_DIR}/../../bin bash -c "./charging_gun_test && ./log_adapter_test && ./charging_gun_selection_test && ./charging_gun_repository_test"
    DEPENDS charging_gun_test log_adapter_test charging_gun_selection_test charging_gun_repository_test
    COMMENT "Running all domain tests..."
)

# 添加便捷目标
add_custom_target(run_domain_test
    COMMAND domain_test
    DEPENDS domain_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../bin
    COMMENT "Running domain tests..."
)

# 便捷目标：运行充电枪仓储测试
add_custom_target(run_repository_test
    COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/../../bin/charging_gun_repository_test
    DEPENDS charging_gun_repository_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../bin
    COMMENT "Running charging_gun_repository_test..."
)

# 充电枪仓储测试
add_executable(charging_gun_repository_test
    charging_gun_repository_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models/charginggun.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/repositories/charginggunrepositoryimpl.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/repositories/memorycharginggunrepository.cpp
)
add_dependencies(charging_gun_repository_test clean_old_target)

# 设置充电枪仓储测试的编译选项
set_test_compile_options(charging_gun_repository_test)

# 链接依赖项
target_link_libraries(charging_gun_repository_test
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
)

# 设置头文件搜索路径
target_include_directories(charging_gun_repository_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/repositories
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/domain/models
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/infrastructure/logging
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# 将测试添加到CTest
add_test(NAME charging_gun_repository_test COMMAND charging_gun_repository_test)