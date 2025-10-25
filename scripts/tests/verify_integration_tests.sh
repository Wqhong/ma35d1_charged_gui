#!/bin/bash
# 启用错误时立即退出
set -e

# 集成测试验证脚本

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
reset="\033[0m"

# 项目根目录
SCRIPT_PATH=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT_PATH")
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 目录路径
INTEGRATION_DIR="${PROJECT_ROOT}/test_case/integration"
BIN_DIR="${PROJECT_ROOT}/bin"

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
}

# 验证集成测试构建结果
verify_integration_tests() {
    echo_info "开始验证集成测试文件结构..."
    
    # 验证文件是否存在
    if [ -f "${INTEGRATION_DIR}/CMakeLists.txt" ]; then
        echo_info "✓ CMakeLists.txt 存在"
    else
        echo_error "✗ CMakeLists.txt 不存在"
        return 1
    fi
    
    if [ -f "${INTEGRATION_DIR}/infra_test.cpp" ]; then
        echo_info "✓ infra_test.cpp 存在"
    else
        echo_error "✗ infra_test.cpp 不存在"
        return 1
    fi
    
    if [ -f "${INTEGRATION_DIR}/event_bus_integration_test.cpp" ]; then
        echo_info "✓ event_bus_integration_test.cpp 存在"
    else
        echo_error "✗ event_bus_integration_test.cpp 不存在"
        return 1
    fi
    
    if [ -f "${INTEGRATION_DIR}/log_system_integration_test.cpp" ]; then
        echo_info "✓ log_system_integration_test.cpp 存在"
    else
        echo_error "✗ log_system_integration_test.cpp 不存在"
        return 1
    fi
    
    # 检查test_case/CMakeLists.txt是否包含integration子目录
    if grep -q "add_subdirectory(integration)" "${PROJECT_ROOT}/test_case/CMakeLists.txt"; then
        echo_info "✓ test_case/CMakeLists.txt 正确包含了integration子目录"
    else
        echo_error "✗ test_case/CMakeLists.txt 未包含integration子目录"
        return 1
    fi
    
    # 输出集成测试目录的完整结构
    echo_info "集成测试目录结构:"
    ls -la "${INTEGRATION_DIR}"
    
    echo_info "集成测试验证完成！"
    return 0
}

# 执行验证函数
verify_integration_tests
exit_code=$?

exit $exit_code