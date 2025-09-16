# 测试进程qmake项目文件

# 项目配置
TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
CONFIG -= qt  # 不使用Qt框架

# 目标名称设置
TARGET = LinuxControlTest

# 检测Qt版本
QT_VERSION_MAJOR = 5

# 编译选项
QMAKE_CXXFLAGS += -std=c++11 -pthread -Wall -Wextra

# 源文件
SOURCES += chargercontroltest.cpp

# 根据BUILD_TYPE配置交叉编译
contains(BUILD_TYPE, arm) {
    # ARM交叉编译配置
    message("配置ARM交叉编译...")
    
    # 检查交叉编译器是否存在
    CROSS_COMPILE_PREFIX = $$(CROSS_COMPILE_PREFIX)
    isEmpty(CROSS_COMPILE_PREFIX): CROSS_COMPILE_PREFIX = aarch64-linux-gnu-
    
    # 设置交叉编译器
    QMAKE_CXX = $$CROSS_COMPILE_PREFIX g++
    
    # 检查交叉编译器是否存在
    compilerCheck = $$system(command -v $$QMAKE_CXX >/dev/null 2>&1 && echo yes || echo no)
    equals(compilerCheck, no) {
        message("警告: ARM交叉编译器 $$QMAKE_CXX 未找到，将跳过ARM测试进程构建")
        CONFIG += skip_build
    } else {
        # 设置ARM架构编译选项
        contains(CROSS_COMPILE_PREFIX, aarch64) {
            # 64位ARM架构
            QMAKE_CXXFLAGS += -march=armv8-a
        } else:contains(CROSS_COMPILE_PREFIX, arm-linux-gnueabihf) {
            # 32位ARM架构，带硬件浮点
            QMAKE_CXXFLAGS += -march=armv7-a -mtune=cortex-a9 -mfpu=neon -mfloat-abi=hard
        } else {
            # 默认ARM架构选项
            QMAKE_CXXFLAGS += -march=armv7-a
        }
        
        # 设置ARM目标名称
        TARGET = ArmControlTest
    }
} else {
    # 本地Linux编译
    message("配置本地Linux编译...")
    TARGET = LinuxControlTest
}

# 配置输出目录，使用绝对路径确保可执行文件输出到正确位置
DESTDIR = $$PWD/../bin

# 跳过构建的特殊配置
contains(CONFIG, skip_build) {
    message("跳过ARM测试进程构建")
    TARGET = skip_build
    # 重定义链接命令，只输出消息而不执行实际构建
    QMAKE_LINK = echo "ARM交叉编译器未找到，跳过构建ARM测试进程"
}