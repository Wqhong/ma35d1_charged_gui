#!/bin/bash

# 设置项目根目录
PROJECT_ROOT="$(realpath "$(dirname "$(dirname "$(dirname "$0")")")")"

# 设置输出目录
OUTPUT_DIR="${PROJECT_ROOT}/bin"

# 确保输出目录存在
mkdir -p "${OUTPUT_DIR}"

# 编译命令 - 直接使用g++编译
# 包含必要的Qt头文件路径
# 链接必要的Qt库
# 添加-fpermissive以放宽一些编译限制
# 定义宏以跳过一些检查

COMPILE_CMD="g++ \
    -std=c++17 \
    -fPIC \
    -I${PROJECT_ROOT}/src \
    -I/usr/include/x86_64-linux-gnu/qt5 \
    -I/usr/include/x86_64-linux-gnu/qt5/QtCore \
    ${PROJECT_ROOT}/tests/eventbus/raw_eventbus_test.cpp \
    ${PROJECT_ROOT}/src/common/eventbus.cpp \
    -lQt5Core \
    -lpthread \
    -fpermissive \
    -DQT_NO_DEBUG_OUTPUT \
    -o ${OUTPUT_DIR}/raw_eventbus_test"

# 执行编译
echo "执行编译命令: ${COMPILE_CMD}"

if eval $COMPILE_CMD; then
    echo "[SUCCESS] Raw EventBus测试编译成功！可执行文件位于: ${OUTPUT_DIR}/raw_eventbus_test"
    exit 0
else
    echo "[ERROR] Raw EventBus测试编译失败！"
    exit 1
fi