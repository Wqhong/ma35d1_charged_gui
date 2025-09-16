#!/bin/bash

# 一键构建脚本: 先完成ARM交叉编译构建，再完成Linux本地构建，最后构建测试进程

# 脚本目录
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# 项目根目录
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

# 创建bin目录（如果不存在）
mkdir -p "$PROJECT_ROOT/bin"

# ================ ARM交叉编译构建 ================
echo -e "\033[33m开始ARM交叉编译构建...\033[0m"

# 依次执行检查、配置和构建
${SCRIPT_DIR}/arm.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/arm.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/arm.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建失败，终止构建\033[0m"
    exit 1
fi

echo -e "\033[32mARM交叉编译构建完成！可执行文件位于 bin 目录下 (文件名为 ArmChargerGUI)\033[0m"

# ================ Linux本地构建 ================
echo -e "\033[33m开始Linux本地构建...\033[0m"

# 依次执行检查、配置和构建
${SCRIPT_DIR}/local.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/local.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/local.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建失败，终止构建\033[0m"
    exit 1
fi

echo -e "\033[32mLinux本地构建完成！可执行文件位于 bin 目录下 (文件名为 LinuxChargerGUI)\033[0m"

# ================ 构建测试进程 ================
echo -e "\033[33m开始构建测试进程...\033[0m"

# 依次执行检查、配置和构建Linux本地测试进程
${SCRIPT_DIR}/test_build.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31m测试进程构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/test_build.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31m测试进程构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/test_build.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31m测试进程构建失败，终止构建\033[0m"
    exit 1
fi

# 尝试构建ARM测试进程（允许失败，继续构建流程）
echo -e "\033[33m尝试构建ARM测试进程...\033[0m"

# 先清理之前的构建文件
${SCRIPT_DIR}/test_build.sh clean

# 配置和构建ARM测试进程
BUILD_TYPE=arm ${SCRIPT_DIR}/test_build.sh configure
if [ $? -eq 0 ]; then
    BUILD_TYPE=arm ${SCRIPT_DIR}/test_build.sh build
    if [ $? -ne 0 ]; then
        echo -e "\033[31mARM测试进程构建失败，但继续构建流程\033[0m"
    else
        # 检查是否已生成ARM测试进程可执行文件
        if [ -f "$PROJECT_ROOT/bin/ArmControlTest" ]; then
            echo -e "\033[32mARM测试进程构建成功！可执行文件位于 bin 目录下 (文件名为 ArmControlTest)\033[0m"
        fi
    fi
else
    echo -e "\033[31mARM测试进程配置失败，但继续构建流程\033[0m"
fi

# 清理测试进程构建目录文件，但保留bin目录中的可执行文件
# 只清理构建目录，不清理源代码目录
if [ -d "$PROJECT_ROOT/build/test" ]; then
    cd "$PROJECT_ROOT/build/test"
    # 手动删除中间文件，保留CMakeLists.txt和重要配置文件
    rm -f CMakeCache.txt Makefile cmake_install.cmake
    if [ -d "CMakeFiles" ]; then
        rm -rf CMakeFiles
    fi
    cd - > /dev/null
fi

# 显示构建结果
echo -e "\033[34m构建完成！生成的可执行文件如下：\033[0m"
echo -e "\033[34m- Linux本地GUI进程: ./bin/LinuxChargerGUI\033[0m"
echo -e "\033[34m- ARM平台GUI进程: ./bin/ArmChargerGUI (需在ARM设备上运行)\033[0m"
echo -e "\033[34m- Linux测试进程: ./bin/LinuxControlTest\033[0m"
echo -e "\033[34m- ARM测试进程: ./bin/ArmControlTest (需在ARM设备上运行)\033[0m"
echo -e "\033[34m使用方式: 先运行对应平台的测试进程，再运行GUI进程\033[0m"