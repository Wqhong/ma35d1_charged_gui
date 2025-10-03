#!/bin/bash

# 设置项目根目录
PROJECT_ROOT="$(realpath "$(dirname "$(dirname "$(dirname "$0")")")")"

# 设置输出目录
OUTPUT_DIR="${PROJECT_ROOT}/bin"
BUILD_DIR="${PROJECT_ROOT}/build/no_lambda_eventbus_test"

# 确保输出目录存在
mkdir -p "${OUTPUT_DIR}"
mkdir -p "${BUILD_DIR}"

# 切换到构建目录
cd "${BUILD_DIR}"

# 使用cmake配置，指向eventbus测试目录
cmake \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_COMPILER=g++ \
    -DQt5_DIR=/usr/lib/x86_64-linux-gnu/cmake/Qt5 \
    "${PROJECT_ROOT}/tests/eventbus"

# 编译特定的无Lambda测试目标
make no_lambda_eventbus_tests -j$(nproc)

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "[SUCCESS] No Lambda EventBus测试构建完成！"
    # 复制可执行文件到bin目录
    cp no_lambda_eventbus_tests "${OUTPUT_DIR}"
else
    echo "[ERROR] No Lambda EventBus测试构建失败！"
    exit 1
fi