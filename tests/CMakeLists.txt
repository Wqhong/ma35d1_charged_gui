cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(Tests)

# 包含子目录中的测试
# CMakeLists.txt for tests directory

# 包含子目录中的测试
add_subdirectory(eventbus)
add_subdirectory(log)
add_subdirectory(shm)
add_subdirectory(integration)
add_subdirectory(config)