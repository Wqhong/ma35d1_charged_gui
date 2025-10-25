#!/bin/bash

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
reset="\033[0m"

# 项目根目录
PROJECT_ROOT="$(dirname "$(dirname "$(readlink -f "$0")")")"
BIN_DIR="${PROJECT_ROOT}/bin"
LOG_DIR="${PROJECT_ROOT}/logs/tests"

# 确保日志目录存在
mkdir -p "${LOG_DIR}"

# 测试程序列表（排除非测试程序）
TEST_PROGRAMS=(
    "charging_gun_test"
    "charging_gun_selection_test"
    "config_test"
    "errorhandling_test"
    "event_bus_test"
    "infra_test"
    "log_adapter_test"
    "logging_test"
    "shm_test"
    "communication_test"
)

# 运行单个测试的函数
run_test() {
    local test_name="$1"
    local test_path="${BIN_DIR}/${test_name}"
    local log_path="${LOG_DIR}/${test_name}.log"
    
    echo -e "${blue}[INFO] 运行测试: ${test_name}${reset}"
    
    if [ ! -f "${test_path}" ]; then
        echo -e "${red}[ERROR] 测试程序不存在: ${test_path}${reset}"
        return 1
    fi
    
    # 运行测试并记录输出
    echo "Running ${test_name}..." > "${log_path}"
    echo "Time: $(date)" >> "${log_path}"
    echo "------------------------" >> "${log_path}"
    
    if "${test_path}" >> "${log_path}" 2>&1; then
        # 检查输出中是否包含测试通过信息
        if grep -q "\[  PASSED  \]" "${log_path}" || grep -q "All tests passed" "${log_path}"; then
            echo -e "${green}[SUCCESS] ${test_name} 测试通过！${reset}"
            return 0
        else
            # 即使退出码为0，也要检查输出内容
            echo -e "${yellow}[WARNING] ${test_name} 退出码为0，但未找到明确的测试通过信息${reset}"
            return 0
        fi
    else
        echo -e "${red}[FAILED] ${test_name} 测试失败！请查看日志: ${log_path}${reset}"
        return 1
    fi
}

# 主函数
main() {
    echo -e "${blue}[INFO] 开始运行所有单元测试${reset}"
    echo -e "${blue}[INFO] 项目根目录: ${PROJECT_ROOT}${reset}"
    echo -e "${blue}[INFO] 测试程序目录: ${BIN_DIR}${reset}"
    echo -e "${blue}[INFO] 日志目录: ${LOG_DIR}${reset}"
    echo ""
    
    local total_tests=${#TEST_PROGRAMS[@]}
    local passed_tests=0
    local failed_tests=0
    local failed_list=()
    
    for test_program in "${TEST_PROGRAMS[@]}"; do
        if run_test "${test_program}"; then
            passed_tests=$((passed_tests + 1))
        else
            failed_tests=$((failed_tests + 1))
            failed_list+=("${test_program}")
        fi
        echo ""
    done
    
    # 显示汇总结果
    echo -e "${blue}[INFO] =================== 测试结果汇总 ===================${reset}"
    echo -e "${blue}[INFO] 总测试数: ${total_tests}${reset}"
    echo -e "${green}[SUCCESS] 通过测试数: ${passed_tests}${reset}"
    
    if [ ${failed_tests} -gt 0 ]; then
        echo -e "${red}[FAILED] 失败测试数: ${failed_tests}${reset}"
        echo -e "${red}[FAILED] 失败的测试列表:${reset}"
        for failed in "${failed_list[@]}"; do
            echo -e "${red}         - ${failed}${reset}"
        done
    else
        echo -e "${green}[SUCCESS] 所有测试都通过了！${reset}"
    fi
    
    echo -e "${blue}[INFO] ===================================================${reset}"
    
    # 返回整体结果
    if [ ${failed_tests} -gt 0 ]; then
        return 1
    else
        return 0
    fi
}

# 执行主函数
main "$@"