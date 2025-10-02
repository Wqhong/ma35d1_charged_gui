# 日志系统的CMake构建配置

# 定义日志系统的源文件
set(LOG_SOURCES
    logmanager.cpp
    logconfig.cpp
    logutils.cpp
)

# 定义日志系统的头文件
set(LOG_HEADERS
    logmanager.h
    logconfig.h
    logmacros.h
)

# 创建日志系统静态库
add_library(log_manager STATIC
    ${LOG_SOURCES}
    ${LOG_HEADERS}
)

# 设置日志库的包含目录
target_include_directories(log_manager PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接必要的库
find_package(Qt5 COMPONENTS Core) # 查找Qt5Core组件
if(Qt5Core_FOUND)
    target_link_libraries(log_manager PRIVATE Qt5::Core)
    target_compile_definitions(log_manager PRIVATE QT_CORE_LIB)
endif()

# 添加日志示例程序
add_executable(log_example
    logexample.cpp
)

# 链接日志库
target_link_libraries(log_example PRIVATE log_manager)

# 如果有Qt，也链接Qt库
if(Qt5Core_FOUND)
    target_link_libraries(log_example PRIVATE Qt5::Core)
endif()

# 设置编译选项
target_compile_options(log_manager PRIVATE
    -Wall
    -Wextra
    -pedantic
)

target_compile_options(log_example PRIVATE
    -Wall
    -Wextra
    -pedantic
)

# 安装规则
install(TARGETS log_manager
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${LOG_HEADERS}
    DESTINATION include/log
)