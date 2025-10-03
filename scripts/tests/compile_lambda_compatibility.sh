#!/bin/bash

# 项目根目录
PROJECT_ROOT="$(cd "$(dirname "$0")"/../../ && pwd)"

# 输出目录
OUTPUT_DIR="$PROJECT_ROOT/build/tests"
mkdir -p "$OUTPUT_DIR"

# 源文件路径
TEST_FILE="$PROJECT_ROOT/tests/eventbus/lambda_compatibility_test.cpp"

# 编译命令
COMPILE_CMD="g++ -std=c++17 $TEST_FILE -o $OUTPUT_DIR/lambda_compatibility_test -pthread"

# 执行编译
echo "[INFO] 编译lambda兼容性测试程序..."
if eval $COMPILE_CMD; then
    echo "[SUCCESS] 编译成功！"
    echo "[INFO] 运行lambda兼容性测试..."
    cd "$PROJECT_ROOT"
    "$OUTPUT_DIR/lambda_compatibility_test"
    exit $?
else
    echo "[ERROR] 编译失败！"
    exit 1
fi