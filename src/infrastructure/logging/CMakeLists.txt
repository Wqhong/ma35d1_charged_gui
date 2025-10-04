# 日志系统CMakeLists.txt

# 添加日志系统的头文件路径
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# 日志系统的源文件
set(LOGGING_SOURCES
    LogFactory.cpp
    StdLogger.cpp
    StdLogConfig.cpp
)

# 日志系统的头文件
set(LOGGING_HEADERS
    ILogger.h
    ILogConfig.h
    LogFactory.h
    StdLogger.h
    StdLogConfig.h
)

# 创建日志系统静态库
add_library(logging STATIC ${LOGGING_SOURCES} ${LOGGING_HEADERS})

# 设置库的输出目录
set_target_properties(logging PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 设置编译选项
if(MSVC)
    # Windows平台编译选项
    target_compile_options(logging PRIVATE /W4 /WX)
else()
    # Linux/UNIX平台编译选项
    target_compile_options(logging PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

# 设置C++标准
set_target_properties(logging PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# 链接必要的库
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Linux平台需要链接的库
    target_link_libraries(logging pthread)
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