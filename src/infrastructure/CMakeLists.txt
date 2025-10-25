# 基础设施模块总的CMakeLists.txt文件

# 确保最低CMake版本
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(infrastructure)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加子模块
subdirs(
    logging
    eventbus
    config
    errorhandling
    communication
)

# 创建一个接口库，用于整合所有基础设施模块
add_library(infrastructure INTERFACE)

# 包含所有子模块的头文件路径
target_include_directories(infrastructure INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接所有子模块
target_link_libraries(infrastructure INTERFACE
    logging
    eventbus
    config
    errorhandling
    communication
)

# 安装头文件
install(FILES infrastructure.h
    DESTINATION include/infrastructure
)