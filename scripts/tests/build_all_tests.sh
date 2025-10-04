#!/bin/bash

# 所有单元测试总构建脚本
# 用法: ./build_all_tests.sh [options]
# 选项:
#   --linux      构建所有Linux版本的单元测试
#   --clean      清理所有单元测试构建目录
#   --help       显示帮助信息

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
yellow="\033[33m"
reset="\033[0m"

# 项目根目录
SCRIPT_PATH=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT_PATH")

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
}

echo_warn() {
    echo -e "${yellow}[WARNING] $1${reset}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
}

# 显示帮助信息
show_help() {
    echo -e "${blue}用法: ./build_all_tests.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux${reset}      构建所有Linux版本的单元测试"
    echo -e "  ${green}--clean${reset}      清理所有单元测试构建目录"
    echo -e "  ${green}--help${reset}       显示帮助信息"
    echo -e "\n${yellow}注意:${reset}"
    echo -e "  单元测试（使用GTest的代码）只在X86 Linux环境下执行"
}

# 构建所有Linux版本的单元测试
build_all_linux_tests() {
    echo_info "开始构建所有Linux版本的单元测试..."
    
    # 定义一个函数来构建单个测试并处理结果
    build_test() {
        local test_name="$1"
        local script_path="$2"
        
        echo_info "\n===== 构建${test_name} ====="
        if "$script_path" --linux; then
            echo_info "${test_name}构建成功！"
            return 0
        else
            echo_error "${test_name}构建失败！"
            return 1
        fi
    }
    
    # 构建各个测试模块
    local failed_tests=0
    
    build_test "EventBus测试" "${SCRIPT_DIR}/build_eventbus_test.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    build_test "ErrorHandling测试" "${SCRIPT_DIR}/build_errorhandling_test.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    build_test "Log系统测试" "${SCRIPT_DIR}/build_log_test.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    build_test "共享内存测试" "${SCRIPT_DIR}/build_shm_test.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    build_test "配置系统测试" "${SCRIPT_DIR}/build_config_test.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    build_test "基础设施覆盖率测试" "${SCRIPT_DIR}/build_infra_coverage_test.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    build_test "集成测试" "${SCRIPT_DIR}/build_integration_tests.sh"
    if [ $? -ne 0 ]; then
        failed_tests=$((failed_tests + 1))
    fi
    
    echo_info "\n===== 所有单元测试构建完成 ====="
    
    if [ $failed_tests -eq 0 ]; then
        echo_info "所有单元测试构建成功！"
        return 0
    else
        echo_error "有${failed_tests}个测试构建失败！"
        return 1
    fi
}

# 清理所有单元测试构建目录
clean_all_builds() {
    echo_info "开始清理所有单元测试构建目录..."
    
    # 清理各个测试模块的构建目录
    echo_info "清理EventBus测试构建目录..."
    "${SCRIPT_DIR}/build_eventbus_test.sh" --clean
    
    echo_info "清理ErrorHandling测试构建目录..."
    "${SCRIPT_DIR}/build_errorhandling_test.sh" --clean
    
    echo_info "清理Log系统测试构建目录..."
    "${SCRIPT_DIR}/build_log_test.sh" --clean
    
    echo_info "清理共享内存测试构建目录..."
    "${SCRIPT_DIR}/build_shm_test.sh" --clean
    
    echo_info "清理配置系统测试构建目录..."
    "${SCRIPT_DIR}/build_config_test.sh" --clean
    
    echo_info "清理基础设施覆盖率测试构建目录..."
    "${SCRIPT_DIR}/build_infra_coverage_test.sh" --clean
    
    echo_info "清理集成测试构建目录..."
    "${SCRIPT_DIR}/build_integration_tests.sh" --clean
    
    echo_info "所有单元测试构建目录清理完成！"
}

# 主函数
main() {
    # 如果没有参数，显示帮助信息
    if [ $# -eq 0 ]; then
        show_help
        exit 0
    fi

    # 处理命令行参数
    while [ $# -gt 0 ]; do
        case "$1" in
            --linux)
                build_all_linux_tests
                shift
                ;;
            --clean)
                clean_all_builds
                shift
                ;;
            --help)
                show_help
                exit 0
                ;;
            *)
                echo_error "无效的参数: $1"
                show_help
                exit 1
                ;;
        esac
    done
}

# 执行主函数
main "$@"