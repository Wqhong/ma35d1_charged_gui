cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(SharedMemoryTests)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../ ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 设置目标文件名
set(TARGET_NAME shm_test)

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
    ${ROOT_DIR}/src/infrastructure/communication
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/persistence
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mocks
)

# 查找所需的库
find_package(GTest REQUIRED)

# 创建测试可执行文件
add_executable(shm_test
    ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_manager_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_interface_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/communication/ma35_shm.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/logging/logmanager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/logging/logconfig.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/infrastructure/logging/logutils.cpp
)
add_dependencies(shm_test clean_old_target)

# 链接库
target_link_libraries(shm_test PRIVATE
    GTest::GTest
    GTest::Main
)

# 链接额外的库
find_package(Qt5 COMPONENTS Core QUIET)

target_link_libraries(shm_test PRIVATE
    pthread
    rt
)

# 如果找到Qt
if(Qt5Core_FOUND)
    target_link_libraries(shm_test PRIVATE ${Qt5Core_LIBRARIES})
endif()

# 添加测试
enable_testing()
add_test(NAME shm_test COMMAND shm_test)

# 设置编译选项
target_compile_options(shm_test PRIVATE 
    -Wall 
    -Wextra 
    -pedantic 
    -Werror 
)
    target_compile_definitions(shm_test PRIVATE
        $<$<CONFIG:Debug>:DEBUG>
    )