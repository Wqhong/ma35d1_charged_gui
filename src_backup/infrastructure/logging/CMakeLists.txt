# 日志系统的CMake构建配置

# 定义日志系统的源文件
set(LOG_SOURCES
    logutils.cpp
    logmanager.cpp
    logconfig.cpp
    StdLogger.cpp
    StdLogConfig.cpp
    LogFactory.cpp
    log_adapter.cpp
    StdLogFormatter.cpp
    AsyncLogger.cpp
    ConsoleAppender.cpp
    FileAppender.cpp
)

# 定义日志系统的头文件 - 仅使用新的日志系统
set(LOG_HEADERS
    new_logmacros.h
    ILogger.h
    ILogConfig.h
    StdLogger.h
    StdLogConfig.h
    LogFactory.h
    log_adapter.h
    ILogFormatter.h
    StdLogFormatter.h
    AsyncLogger.h
    ConsoleAppender.h
    FileAppender.h
    ILogAppender.h
    LogEvent.h
)

# 创建日志系统静态库
add_library(logging STATIC
    ${LOG_SOURCES}
    ${LOG_HEADERS}
)

# 设置日志库的包含目录
target_include_directories(logging PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接必要的库
find_package(Qt5 COMPONENTS Core)
if(Qt5Core_FOUND)
    target_link_libraries(logging PRIVATE Qt5::Core)
    target_compile_definitions(logging PRIVATE QT_CORE_LIB)
endif()

# 设置编译选项
target_compile_options(logging PRIVATE
    -Wall
    -Wextra
    -pedantic
)

# 设置C++标准
set_target_properties(logging PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# 链接必要的库
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Linux平台需要链接的库
    target_link_libraries(logging PRIVATE pthread)
endif()

# 构建日志系统示例程序
if(BUILD_DEMO)
    add_executable(log_demo log_demo.cpp)
    target_link_libraries(log_demo logging)
    set_target_properties(log_demo PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
endif()

# 构建日志系统测试程序
if(BUILD_LOG_TEST)
    # 查找Google Test
    find_package(GTest REQUIRED)
    
    # 添加测试程序
    add_executable(logging_test logging_test.cpp)
    
    # 链接必要的库
    target_link_libraries(logging_test
        logging
        GTest::GTest
        GTest::Main
    )
    
    # 设置测试程序的属性
    set_target_properties(logging_test PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    
    # 启用测试
    enable_testing()
    add_test(NAME LoggingTest COMMAND logging_test)
endif()