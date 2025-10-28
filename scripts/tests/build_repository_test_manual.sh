#!/bin/bash

# 项目根目录
PROJECT_ROOT=$(dirname "$(dirname "$(dirname "$0")")")
PROJECT_ROOT=$(realpath "$PROJECT_ROOT")

# 输出目录
BIN_DIR="$PROJECT_ROOT/bin"

# 确保输出目录存在
mkdir -p "$BIN_DIR"

# 源文件
TEST_FILE="$PROJECT_ROOT/test_case/domain/charging_gun_repository_test.cpp"
CHARGING_GUN_CPP="$PROJECT_ROOT/src/domain/models/charginggun.cpp"
REPOSITORY_IMPL_CPP="$PROJECT_ROOT/src/domain/repositories/charginggunrepositoryimpl.cpp"
MEMORY_REPOSITORY_CPP="$PROJECT_ROOT/src/domain/repositories/memorycharginggunrepository.cpp"
LOG_MANAGER_CPP="$PROJECT_ROOT/src/infrastructure/logging/logmanager.cpp"
LOG_CONFIG_CPP="$PROJECT_ROOT/src/infrastructure/logging/logconfig.cpp"
LOG_UTILS_CPP="$PROJECT_ROOT/src/infrastructure/logging/logutils.cpp"
LOG_ADAPTER_CPP="$PROJECT_ROOT/src/infrastructure/logging/log_adapter.cpp"
STD_LOG_CONFIG_CPP="$PROJECT_ROOT/src/infrastructure/logging/StdLogConfig.cpp"
LOG_FACTORY_CPP="$PROJECT_ROOT/src/infrastructure/logging/LogFactory.cpp"
STD_LOG_FORMATTER_CPP="$PROJECT_ROOT/src/infrastructure/logging/StdLogFormatter.cpp"
ASYNC_LOGGER_CPP="$PROJECT_ROOT/src/infrastructure/logging/AsyncLogger.cpp"
CONSOLE_APPENDER_CPP="$PROJECT_ROOT/src/infrastructure/logging/ConsoleAppender.cpp"
FILE_APPENDER_CPP="$PROJECT_ROOT/src/infrastructure/logging/FileAppender.cpp"

# 输出文件
OUTPUT_FILE="$BIN_DIR/charging_gun_repository_test"

# 包含目录
INCLUDE_DIRS="-I$PROJECT_ROOT -I$PROJECT_ROOT/src -I$PROJECT_ROOT/src/domain -I$PROJECT_ROOT/src/domain/repositories -I$PROJECT_ROOT/src/domain/models -I$PROJECT_ROOT/api -I$PROJECT_ROOT/src/infrastructure"

# 编译选项
CXXFLAGS="-std=c++17 -Wall -Wextra -g"

# 链接选项
LDFLAGS="-lgtest -lgtest_main -pthread"

# 编译命令
echo "正在编译充电枪仓储测试..."
g++ $CXXFLAGS $INCLUDE_DIRS \
    $TEST_FILE \
    $CHARGING_GUN_CPP \
    $REPOSITORY_IMPL_CPP \
    $MEMORY_REPOSITORY_CPP \
    $LOG_MANAGER_CPP \
    $LOG_CONFIG_CPP \
    $LOG_UTILS_CPP \
    $LOG_ADAPTER_CPP \
    $STD_LOG_CONFIG_CPP \
    $LOG_FACTORY_CPP \
    $STD_LOG_FORMATTER_CPP \
    $ASYNC_LOGGER_CPP \
    $CONSOLE_APPENDER_CPP \
    $FILE_APPENDER_CPP \
    -o "$OUTPUT_FILE" \
    $LDFLAGS

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！可执行文件路径: $OUTPUT_FILE"
    echo "正在运行测试..."
    "$OUTPUT_FILE"
else
    echo "编译失败！"
    exit 1
fi