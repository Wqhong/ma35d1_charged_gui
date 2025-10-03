#!/bin/bash

# 项目根目录
PROJECT_ROOT="$(cd "$(dirname "$0")"/../../ && pwd)"

# 输出目录
OUTPUT_DIR="$PROJECT_ROOT/build/tests"
mkdir -p "$OUTPUT_DIR"

# 源文件路径
TEST_FILE="$PROJECT_ROOT/tests/eventbus/event_bus_test.cpp"
EVENTBUS_FILE="$PROJECT_ROOT/src/common/eventbus.cpp"

# Qt5 相关配置
QT_INCLUDE="$(pkg-config --cflags Qt5Core)"
QT_LIBS="$(pkg-config --libs Qt5Core)"

# gtest 相关配置
GTEST_INCLUDE="$(pkg-config --cflags gtest)"
GTEST_LIBS="$(pkg-config --libs gtest gtest_main pthread)"

# 编译命令
COMPILE_CMD="g++ -std=c++17 $TEST_FILE $EVENTBUS_FILE -o $OUTPUT_DIR/event_bus_test $QT_INCLUDE $GTEST_INCLUDE $QT_LIBS $GTEST_LIBS -fPIC -DQT_NO_DEBUG_OUTPUT"

# 执行编译
echo "[INFO] 编译 EventBus 单元测试..."
if eval $COMPILE_CMD; then
    echo "[SUCCESS] EventBus 单元测试编译成功！"
    echo "[INFO] 运行 EventBus 单元测试..."
    cd "$PROJECT_ROOT"
    "$OUTPUT_DIR/event_bus_test"
    echo "[INFO] EventBus 单元测试运行完成！"
else
    echo "[ERROR] EventBus 单元测试编译失败！"
    exit 1
fi