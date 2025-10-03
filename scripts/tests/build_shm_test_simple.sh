#!/bin/bash

# 简化的共享内存测试构建脚本
# 仅用于测试共享内存管理器的编译

# 设置项目根目录
SCRIPT_PATH=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT_PATH")
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 创建构建目录
BUILD_DIR="${PROJECT_ROOT}/build/linux_shm_test_simple"
mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

# 设置编译命令
COMPILE_CMD="g++ -std=c++17 -Wall -Wextra -pedantic -I${PROJECT_ROOT}/src/communication \
    ${PROJECT_ROOT}/tests/shm/shared_memory_manager_test.cpp \
    ${PROJECT_ROOT}/src/communication/ma35_shm.cpp \
    -lgtest -lgtest_main -pthread -lrt -o LinuxShmTest"

# 执行编译
 echo "正在编译共享内存测试..."
 echo "编译命令: ${COMPILE_CMD}"
 eval ${COMPILE_CMD}

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "编译成功！可执行文件位于: ${BUILD_DIR}/LinuxShmTest"
    # 复制到bin目录
    mkdir -p "${PROJECT_ROOT}/bin"
    cp LinuxShmTest "${PROJECT_ROOT}/bin/"
    echo "已复制到: ${PROJECT_ROOT}/bin/LinuxShmTest"
else
    echo "编译失败！"
    exit 1
fi