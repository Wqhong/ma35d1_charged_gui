#!/bin/bash
# 启用错误时立即退出
set -e

# 手动运行所有测试可执行文件

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
yellow="\033[33m"
reset="\033[0m"

# 项目根目录
SCRIPT_PATH=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT_PATH")
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 可执行文件目录
BIN_DIR="${PROJECT_ROOT}/bin"

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
}

echo_success() {
    echo -e "${green}[SUCCESS] $1${reset}"
}

# 检查可执行文件目录
if [ ! -d "${BIN_DIR}" ]; then
    echo_error "可执行文件目录不存在: ${BIN_DIR}"
    exit 1
fi

# 测试可执行文件列表
test_executables=("charging_gun_test" "communication_test" "config_test" "errorhandling_test" "infra_coverage_test" "infra_test" "log_adapter_test" "logging_test" "shm_test")

# 进入可执行文件目录
cd "${BIN_DIR}"

# 运行每个测试
failed_tests=0
for test_exec in "${test_executables[@]}"; do
    if [ -f "${test_exec}" ] && [ -x "${test_exec}" ]; then
        echo_info "运行测试: ${test_exec}"
        ./${test_exec}
        if [ $? -ne 0 ]; then
            echo_error "测试 ${test_exec} 执行失败！"
            failed_tests=$((failed_tests + 1))
        else
            echo_success "测试 ${test_exec} 执行成功！"
        fi
    else
        echo_error "测试可执行文件不存在或不可执行: ${test_exec}"
        failed_tests=$((failed_tests + 1))
    fi
echo ""
done

# 总结结果
echo_info "===== 测试执行总结 ====="
if [ $failed_tests -eq 0 ]; then
    echo_success "所有测试执行成功！"
    exit 0
else
    echo_error "有${failed_tests}个测试执行失败！"
    exit 1
fi