#!/bin/bash

# 项目根目录
PROJECT_ROOT="$(cd "$(dirname "$0")"/../../ && pwd)"

# 输出目录
OUTPUT_DIR="$PROJECT_ROOT/build/tests"
mkdir -p "$OUTPUT_DIR"

# 源文件路径
TEST_FILE="$PROJECT_ROOT/tests/eventbus/minimal_object_subscription_test.cpp"
EVENTBUS_FILE="$PROJECT_ROOT/src/common/eventbus.cpp"

# Qt5 相关配置
QT_INCLUDE="$(pkg-config --cflags Qt5Core)"
QT_LIBS="$(pkg-config --libs Qt5Core)"

# 编译命令
COMPILE_CMD="g++ -std=c++17 $TEST_FILE $EVENTBUS_FILE -o $OUTPUT_DIR/minimal_object_subscription_test $QT_INCLUDE $QT_LIBS -fPIC -DQT_NO_DEBUG_OUTPUT"

# 执行编译
echo "[INFO] 编译最小化对象级别订阅测试..."
if eval $COMPILE_CMD; then
    echo "[SUCCESS] 编译成功！"
    echo "[INFO] 运行测试..."
    cd "$PROJECT_ROOT"
    "$OUTPUT_DIR/minimal_object_subscription_test"
    exit $?
else
    echo "[ERROR] 编译失败！"
    exit 1
fi