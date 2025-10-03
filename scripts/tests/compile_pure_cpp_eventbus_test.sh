#!/bin/bash

# 设置项目根目录
PROJECT_ROOT="$(realpath "$(dirname "$(dirname "$(dirname "$0")")")")"

# 设置输出目录
OUTPUT_DIR="${PROJECT_ROOT}/bin"

# 确保输出目录存在
mkdir -p "${OUTPUT_DIR}"

# 编译命令 - 直接使用g++编译纯C++代码
COMPILE_CMD="g++ \
    -std=c++17 \
    -I${PROJECT_ROOT}/src \
    ${PROJECT_ROOT}/tests/eventbus/pure_cpp_eventbus_test.cpp \
    -lpthread \
    -o ${OUTPUT_DIR}/pure_cpp_eventbus_test"

# 执行编译
echo "执行编译命令: ${COMPILE_CMD}"

if eval $COMPILE_CMD; then
    echo "[SUCCESS] 纯C++ EventBus测试编译成功！可执行文件位于: ${OUTPUT_DIR}/pure_cpp_eventbus_test"
    
    # 运行测试
    echo -e "\n===== 运行纯C++ EventBus测试 ====="
    "${OUTPUT_DIR}/pure_cpp_eventbus_test"
    
    # 检查测试结果
    if [ $? -eq 0 ]; then
        echo "[SUCCESS] 纯C++ EventBus测试运行成功！"
        exit 0
    else
        echo "[ERROR] 纯C++ EventBus测试运行失败！"
        exit 1
    fi
else
    echo "[ERROR] 纯C++ EventBus测试编译失败！"
    exit 1
fi