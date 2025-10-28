#!/bin/bash
# 启用错误时立即退出
set -e

# 构建充电枪仓储测试脚本

# 获取脚本所在目录的绝对路径
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

# 获取项目根目录
PROJECT_ROOT="$(dirname "$(dirname "$SCRIPT_DIR")")"

# 测试源码目录
TEST_SRC_DIR="$PROJECT_ROOT/test_case/domain"

# 项目源码目录
SRC_DIR="$PROJECT_ROOT/src"

# 构建输出目录
BUILD_DIR="$PROJECT_ROOT/build/tests"

# 日志目录
LOG_DIR="$PROJECT_ROOT/logs/tests"

# 确保输出目录存在
mkdir -p "$BUILD_DIR"
mkdir -p "$LOG_DIR"

# 编译命令
GTEST_INCLUDE="/usr/include/gtest"
GTEST_LIB="/usr/lib/x86_64-linux-gnu"
MOCKS_DIR="$PROJECT_ROOT/test_case/mocks"

# 编译测试文件
TEST_FILE="charging_gun_repository_test.cpp"
TEST_EXECUTABLE="$BUILD_DIR/charging_gun_repository_test"

# 编译命令 - 使用模拟的日志管理器，避免Qt依赖
# 使用预处理来避免包含真实的logmanager.h
COMPILE_CMD="g++ -std=c++11 \
    -I$MOCKS_DIR -I$GTEST_INCLUDE -I$PROJECT_ROOT -I$PROJECT_ROOT/src -I$PROJECT_ROOT/api \
    -DUSE_LOGMANAGER_MOCK=1 \
    -include $MOCKS_DIR/logmanager_mock.h \
    $TEST_SRC_DIR/$TEST_FILE \
    $SRC_DIR/domain/models/charginggun.cpp \
    $SRC_DIR/domain/repositories/charginggunrepositoryimpl.cpp \
    $SRC_DIR/domain/repositories/memorycharginggunrepository.cpp \
    -L$GTEST_LIB -lgtest -lgtest_main -lpthread -o $TEST_EXECUTABLE"

# 执行编译
echo "编译充电枪仓储测试: $TEST_FILE"
$COMPILE_CMD 2>&1 | tee "$LOG_DIR/build_charging_gun_repository_test.log"

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功: $TEST_EXECUTABLE"
    
    # 检查可执行文件是否存在
    if [ ! -f "$TEST_EXECUTABLE" ]; then
        echo "错误: 可执行文件不存在!"
        exit 1
    fi
    
    # 暂时注释掉运行测试，先确认编译是否成功
    echo "编译成功完成！可执行文件位于: $TEST_EXECUTABLE"
    echo "可执行文件大小: $(ls -lh $TEST_EXECUTABLE | awk '{print $5}')"
    echo "测试已编译完成，可手动运行: $TEST_EXECUTABLE"
    exit 0
else
    echo "编译失败!"
    exit 1
fi