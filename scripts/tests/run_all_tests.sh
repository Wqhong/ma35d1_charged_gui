#!/bin/bash

# 所有单元测试总执行脚本
# 用法: ./run_all_tests.sh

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

# 预期的测试数量
EXPECTED_TEST_COUNT=7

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

# 显示帮助信息
show_help() {
    echo -e "${blue}用法: ./run_all_tests.sh${reset}"
    echo -e "${yellow}描述: 一键执行所有单元测试可执行文件${reset}"
    echo -e "${yellow}特性:${reset}"
    echo -e "  ${green}• 校验可执行文件数量是否符合预期${reset}"
    echo -e "  ${green}• 遍历执行所有单元测试可执行文件${reset}"
    echo -e "  ${green}• 当出现执行失败时，立即停止${reset}"
}

# 运行所有单元测试
run_all_tests() {
    echo_info "开始执行所有单元测试..."
    
    # 检查可执行文件目录是否存在
    if [ ! -d "${BIN_DIR}" ]; then
        echo_error "可执行文件目录不存在: ${BIN_DIR}"
        echo_error "请先使用build_all_tests.sh构建所有测试"
        return 1
    fi
    
    # 进入可执行文件目录
    cd "${BIN_DIR}"
    
    # 获取实际的可执行文件列表（排除目录、非可执行文件和GUI可执行文件）
    local test_executables=()
    for file in *; do
        if [ -f "$file" ] && [ -x "$file" ] && [ "$file" != "ArmChargerGUI" ] && [ "$file" != "LinuxChargerGUI" ]; then
            test_executables+=("$file")
        fi
    done
    
    # 校验可执行文件数量
    local actual_count=${#test_executables[@]}
    echo_info "预期可执行文件数量: ${EXPECTED_TEST_COUNT}"
    echo_info "实际可执行文件数量: ${actual_count}"
    
    if [ $actual_count -ne $EXPECTED_TEST_COUNT ]; then
        echo_error "可执行文件数量不符合预期！"
        echo_error "预期: ${EXPECTED_TEST_COUNT}, 实际: ${actual_count}"
        echo_error "当前可执行文件列表: ${test_executables[*]}"
        return 1
    fi
    
    echo_success "可执行文件数量校验通过！"
    
    # 遍历执行所有测试
    local failed_tests=0
    
    echo_info "\n===== 开始执行所有单元测试 ======"
    
    for test_exec in "${test_executables[@]}"; do
        echo_info "\n===== 执行测试: ${test_exec} ======"
        
        # 执行测试并捕获退出码
        if ./"$test_exec"; then
            echo_success "测试 ${test_exec} 执行成功！"
        else
            echo_error "测试 ${test_exec} 执行失败！退出码: $?"
            failed_tests=$((failed_tests + 1))
            echo_error "检测到测试失败，立即停止执行！"
            return 1
        fi
    done
    
    echo_info "\n===== 所有单元测试执行完成 ======"
    
    if [ $failed_tests -eq 0 ]; then
        echo_success "所有单元测试执行成功！"
        return 0
    else
        echo_error "有${failed_tests}个测试执行失败！"
        return 1
    fi
}

# 主函数
main() {
    # 如果有参数，显示帮助信息
    if [ $# -gt 0 ]; then
        show_help
        exit 0
    fi
    
    # 执行所有测试
    run_all_tests
    local exit_code=$?
    
    exit $exit_code
}

# 执行主函数
main "$@"