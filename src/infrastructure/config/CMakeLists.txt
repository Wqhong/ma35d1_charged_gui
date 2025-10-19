# 配置管理库的CMakeLists.txt文件

# 确保最低CMake版本
cmake_minimum_required(VERSION 3.10)

# 设置库名称
set(LIB_NAME config)

# 收集源文件
set(SOURCES
    ConfigManager.cpp
    ConfigSource.cpp
    ConfigValidator.cpp
)

# 收集头文件
set(HEADERS
    IConfigManager.h
    ConfigManager.h
    ConfigSource.h
    ConfigValidator.h
)

# 添加库目标
add_library(${LIB_NAME} STATIC
    ${SOURCES}
    ${HEADERS}
)

# 设置C++标准
set_target_properties(${LIB_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# 包含Qt头文件
find_package(Qt5 COMPONENTS Core REQUIRED)

# 添加头文件路径
target_include_directories(${LIB_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${Qt5Core_INCLUDE_DIRS}
)

# 链接Qt库
target_link_libraries(${LIB_NAME} PRIVATE
    Qt5::Core
)

# 平台特定设置
if(WIN32)
    # Windows平台特定设置
    target_compile_definitions(${LIB_NAME} PRIVATE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
elseif(UNIX AND NOT APPLE)
    # Linux平台特定设置
    target_compile_definitions(${LIB_NAME} PRIVATE
        LINUX
    )
    # 链接pthread库
    target_link_libraries(${LIB_NAME} PRIVATE pthread)
endif()

# 设置编译选项
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${LIB_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
    )
endif()

# 设置输出目录
set_target_properties(${LIB_NAME} PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# 安装规则
install(TARGETS ${LIB_NAME}
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(FILES ${HEADERS}
    DESTINATION include/infrastructure/config
)

# 添加配置管理演示程序（条件编译）
option(BUILD_CONFIG_DEMO "Build Config demo application" OFF)
if(BUILD_CONFIG_DEMO)
    add_executable(config_demo
        config_demo.cpp
    )
    
    target_link_libraries(config_demo
        ${LIB_NAME}
        Qt5::Core
    )
    
    set_target_properties(config_demo PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endif()

# 添加配置管理测试程序
option(BUILD_CONFIG_TEST "Build Config test application" ON)
if(BUILD_CONFIG_TEST)
    add_executable(config_test
        config_test.cpp
    )
    
    target_link_libraries(config_test
        ${LIB_NAME}
        Qt5::Core
    )
    
    set_target_properties(config_test PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endif()