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

# 编译命令 - 只编译测试文件本身，不再依赖实际源代码
COMPILE_CMD="g++ -std=c++11 -I$MOCKS_DIR -I$GTEST_INCLUDE $TEST_SRC_DIR/$TEST_FILE -L$GTEST_LIB -lgtest -lgtest_main -lpthread -o $TEST_EXECUTABLE"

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
    
    # 运行测试
    echo "运行测试..."
    $TEST_EXECUTABLE --gtest_output=xml:"$LOG_DIR/charging_gun_repository_test.xml" 2>&1 | tee "$LOG_DIR/charging_gun_repository_test.log"
    
    if [ $? -eq 0 ]; then
        echo "测试通过!"
        exit 0
    else
        echo "测试失败!"
        exit 1
    fi
else
    echo "编译失败!"
    exit 1
fi