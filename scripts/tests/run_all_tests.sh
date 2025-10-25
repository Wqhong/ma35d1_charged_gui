#!/bin/bash
# 启用错误时立即退出
set -e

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
EXPECTED_TEST_COUNT=9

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
    echo -e "${yellow}描述: 一键执行所有以_test结尾的单元测试可执行文件${reset}"
    echo -e "${yellow}特性:${reset}"
    echo -e "  ${green}• 只执行后缀为_test的可执行文件${reset}"
    echo -e "  ${green}• 校验可执行文件数量${reset}"
    echo -e "  ${green}• 遍历执行所有符合条件的单元测试${reset}"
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
    
    # 获取实际的可执行文件列表（只包含_test结尾的可执行文件）
    local test_executables=()
    for file in *_test; do
        if [ -f "$file" ] && [ -x "$file" ]; then
            test_executables+=("$file")
        fi
    done
    
    # 显示找到的_test可执行文件数量
    local actual_count=${#test_executables[@]}
    echo_info "找到的_test可执行文件数量: ${actual_count}"
    echo_info "当前可执行文件列表: ${test_executables[*]}"
    
    if [ $actual_count -eq 0 ]; then
        echo_error "没有找到_test结尾的可执行文件！"
        echo_error "请先使用build_all_tests.sh构建所有测试"
        return 1
    fi
    
    echo_success "可执行文件数量校验通过！"
    
    # 遍历执行所有测试
    local failed_tests=0
    
    echo_info "\n===== 开始执行所有单元测试 ======"
    
    for test_exec in "${test_executables[@]}"; do
        echo_info "\n===== 执行测试: ${test_exec} ======"
        
        # 创建临时文件存储测试输出
        local test_output="$(mktemp)"
        
        # 执行测试并捕获输出和退出码
        if ./"$test_exec" > "$test_output" 2>&1; then
            echo_success "测试 ${test_exec} 执行成功！"
        else
            local exit_code=$?
            echo_error "测试 ${test_exec} 执行失败！退出码: $exit_code"
            
            # 显示关键失败信息
            echo_error "\n===== 测试失败详细信息 ======"
            
            # 查找并显示失败的测试用例
            local failed_cases=$(grep -A 2 "FAILED" "$test_output" || echo "未找到具体失败用例信息")
            echo_error "失败的测试用例:\n${failed_cases}"
            
            # 查找并显示错误信息
            local error_msgs=$(grep -B 2 -A 3 "error:" "$test_output" | grep -v "FAILED" || echo "未找到详细错误信息")
            if [ -n "${error_msgs}" ]; then
                echo_error "\n错误详情:\n${error_msgs}"
            fi
            
            # 显示最后几行输出，可能包含摘要信息
            echo_error "\n测试结束摘要:" 
            tail -n 10 "$test_output" | while read line; do echo_error "${line}"; done
            
            echo_error "\n检测到测试失败，立即停止执行！"
            
            # 清理临时文件
            rm -f "$test_output"
            return 1
        fi
        
        # 清理临时文件
        rm -f "$test_output"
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