# 通信模块的CMakeLists.txt

# 创建通信模块库
add_library(communication STATIC
    ipcclient.cpp
    ma35_communication_manager.cpp
    ma35_shm.cpp
    ma35_hwmonitor.cpp
    ma35_watchdog.cpp
    icommunication.cpp
    ipc_communication_adapter.cpp
)

# 添加头文件到库中，使它们能够被其他模块访问
set(COMMUNICATION_HEADERS
    ipcclient.h
    ma35_communication_manager.h
    ma35_frame.h
    ma35_shm.h
    ma35_hwmonitor.h
    ma35_watchdog.h
    icommunication.h
    ipc_communication_adapter.h
)

# 设置库属性
target_sources(communication PRIVATE ${COMMUNICATION_HEADERS})

# 设置自动MOC（Qt元对象编译器）
set_target_properties(communication PROPERTIES
    AUTOMOC ON
    # 确保MOC文件被正确生成到指定目录
    AUTOGEN_BUILD_DIR ${CMAKE_CURRENT_BINARY_DIR}/autogen
)

# 链接Qt库和系统库
target_link_libraries(communication PRIVATE
    Qt5::Core
    rt  # 用于shm_open等共享内存函数
)

# 设置包含目录
target_include_directories(communication PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/api
)

# 设置编译选项
target_compile_options(communication PRIVATE
    -Wall
    -Wextra
    -Werror
    $<$<CXX_COMPILER_ID:GNU>:-Wpedantic>
)