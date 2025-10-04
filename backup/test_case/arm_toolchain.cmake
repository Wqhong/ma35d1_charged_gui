# ARM交叉编译工具链配置文件
# 用于配置CMake使用ARM架构的交叉编译器

# 设置系统名称、处理器和版本
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_SYSTEM_VERSION 1)

# 配置交叉编译器前缀
# 优先使用环境变量中设置的CROSS_COMPILE，如果没有则使用默认值
if(DEFINED ENV{CROSS_COMPILE})
    set(CROSS_COMPILE_PREFIX $ENV{CROSS_COMPILE})
else()
    # 尝试自动检测系统中可用的ARM交叉编译器
    find_program(AARCH64_GCC NAMES aarch64-linux-gnu-gcc aarch64-none-linux-gnu-gcc)
    if(AARCH64_GCC)
        get_filename_component(CROSS_COMPILE_BIN_DIR ${AARCH64_GCC} DIRECTORY)
        get_filename_component(CROSS_COMPILE_PREFIX ${AARCH64_GCC} NAME_WE)
        string(REGEX REPLACE "-gcc$" "-" CROSS_COMPILE_PREFIX ${CROSS_COMPILE_PREFIX})
        set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
        set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
        set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
        set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
    else()
        # 默认使用常见的ARM编译器前缀
        set(CROSS_COMPILE_PREFIX "aarch64-linux-gnu-")
    endif()
endif()

# 设置C、C++和链接器
set(CMAKE_C_COMPILER ${CROSS_COMPILE_PREFIX}gcc)
set(CMAKE_CXX_COMPILER ${CROSS_COMPILE_PREFIX}g++)
set(CMAKE_ASM_COMPILER ${CROSS_COMPILE_PREFIX}gcc)
set(CMAKE_LINKER ${CROSS_COMPILE_PREFIX}ld)

# 设置搜索路径策略
# 对于程序，不要在目标根目录中查找（使用主机工具）
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
# 对于库、头文件和包，只在目标根目录中查找
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# ARM特定的编译标志
set(ARM_COMPILE_FLAGS "-march=armv8-a -mtune=cortex-a57 -mfpu=neon-fp-armv8 -mfloat-abi=hard")

# 将ARM编译标志添加到C和C++标志
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${ARM_COMPILE_FLAGS}" CACHE STRING "C compiler flags" FORCE)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${ARM_COMPILE_FLAGS}" CACHE STRING "CXX compiler flags" FORCE)

# 设置构建ARM版本的标志
set(BUILD_FOR_ARM ON CACHE BOOL "Build for ARM architecture" FORCE)

# 可选：设置Qt5库路径（如果需要）
if(DEFINED ENV{Qt5_DIR})
    set(Qt5_DIR $ENV{Qt5_DIR} CACHE PATH "Qt5 installation directory" FORCE)
endif()