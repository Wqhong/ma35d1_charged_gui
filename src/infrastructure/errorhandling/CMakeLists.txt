# 错误处理库的CMakeLists.txt文件

# 确保最低CMake版本
cmake_minimum_required(VERSION 3.10)

# 设置库名称
set(LIB_NAME errorhandling)

# 收集源文件
set(SOURCES
    StdErrorHandler.cpp
    ErrorHandlerManager.cpp
)

# 收集头文件
set(HEADERS
    IErrorHandler.h
    StdErrorHandler.h
    ErrorHandlerManager.h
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

# 添加头文件路径
target_include_directories(${LIB_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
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
    DESTINATION include/infrastructure/errorhandling
)

# 添加错误处理演示程序（条件编译）
option(BUILD_ERROR_DEMO "Build Error Handling demo application" OFF)
if(BUILD_ERROR_DEMO)
    add_executable(error_demo
        error_demo.cpp
    )
    
    target_link_libraries(error_demo
        ${LIB_NAME}
    )
    
    set_target_properties(error_demo PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    
    # 安装演示程序
    install(TARGETS error_demo
        RUNTIME DESTINATION bin
    )
endif()