cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(SharedMemoryTests)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 构建选项 - 是否为ARM平台构建
option(BUILD_FOR_ARM "Build for ARM platform" OFF)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 根据构建平台确定目标文件名
if(BUILD_FOR_ARM)
    set(TARGET_NAME arm_shm_test)
else()
    set(TARGET_NAME shm_test)
endif()

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ArmShmTest"
    COMMENT "Removing old executable files"
)

# 检查是否跳过测试
option(SKIP_TESTS "跳过测试构建，仅编译共享内存管理器" OFF)

# 输出目录设置
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)

# 设置包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${ROOT_DIR}/src/common
    ${ROOT_DIR}/src/infrastructure/logging
    ${ROOT_DIR}/src/communication
)

# 查找所需的库
find_package(GTest REQUIRED)

# 测试源文件
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_manager_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_interface_test.cpp
)

# 共享内存相关源文件
source_group(TREE ${ROOT_DIR}/src/communication FILES
    ${ROOT_DIR}/src/communication/ma35_shm.cpp
)

# 日志系统源文件
source_group(TREE ${ROOT_DIR}/src/infrastructure/logging FILES
    ${ROOT_DIR}/src/infrastructure/logging/logmanager.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logconfig.cpp
    ${ROOT_DIR}/src/infrastructure/logging/logutils.cpp
)

# 创建测试可执行文件
if(BUILD_FOR_ARM)
    add_executable(arm_shm_test
        ${ROOT_DIR}/src/communication/ma35_shm.cpp
        ${ROOT_DIR}/src/infrastructure/logging/logmanager.cpp
        ${ROOT_DIR}/src/infrastructure/logging/logconfig.cpp
        ${ROOT_DIR}/src/infrastructure/logging/logutils.cpp
    )
    add_dependencies(arm_shm_test clean_old_target)
    
    if(NOT SKIP_TESTS)
        # 如果不跳过测试，添加测试文件
        target_sources(arm_shm_test PRIVATE 
            ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_manager_test.cpp
            ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_interface_test.cpp
        )
        find_package(GTest QUIET)
        if(GTest_FOUND)
            target_link_libraries(arm_shm_test GTest::GTest GTest::Main)
        endif()
    endif()
else()
    add_executable(shm_test
        ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_manager_test.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/shared_memory_interface_test.cpp
        ${ROOT_DIR}/src/communication/ma35_shm.cpp
        ${ROOT_DIR}/src/infrastructure/logging/logmanager.cpp
        ${ROOT_DIR}/src/infrastructure/logging/logconfig.cpp
        ${ROOT_DIR}/src/infrastructure/logging/logutils.cpp
    )
    add_dependencies(shm_test clean_old_target)
endif()

# 链接库
if(BUILD_FOR_ARM)
    target_link_libraries(ArmShmTest pthread rt)
    
    # 如果找到Qt
    if(Qt5Core_FOUND)
        target_link_libraries(ArmShmTest ${Qt5Core_LIBRARIES})
    endif()
else()
    target_link_libraries(shm_test pthread GTest::GTest GTest::Main rt)
    
    # 如果找到Qt
    if(Qt5Core_FOUND)
        target_link_libraries(shm_test ${Qt5Core_LIBRARIES})
    endif()
endif()

# 添加测试
if(NOT SKIP_TESTS)
    if(BUILD_FOR_ARM)
        add_test(NAME ArmShmTest COMMAND ArmShmTest)
    else()
        add_test(NAME shm_test COMMAND shm_test)
    endif()
    
    # 启用测试发现
    enable_testing()
endif()

# 设置编译选项
if(BUILD_FOR_ARM)
    target_compile_options(ArmShmTest PRIVATE 
        -Wall 
        -Wextra 
        -pedantic 
        -Werror 
    )
    
    # 如果是Debug模式，添加调试符号
    target_compile_definitions(ArmShmTest PRIVATE
        $<$<CONFIG:Debug>:DEBUG>
    )
else()
    target_compile_options(shm_test PRIVATE 
        -Wall 
        -Wextra 
        -pedantic 
        -Werror 
    )
    
    # 如果是Debug模式，添加调试符号
    target_compile_definitions(shm_test PRIVATE
        $<$<CONFIG:Debug>:DEBUG>
    )
endif()