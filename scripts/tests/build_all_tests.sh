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
}

# 构建所有Linux版本的单元测试
build_all_linux_tests() {
    echo_info "开始构建所有Linux版本的单元测试..."
    
    # 定义测试列表
    local tests=("build_eventbus_test.sh" "build_errorhandling_test.sh" "build_log_test.sh" "build_shm_test.sh" "build_config_test.sh" "build_infra_coverage_test.sh" "build_integration_tests.sh")
    local test_names=("EventBus测试" "ErrorHandling测试" "Log系统测试" "共享内存测试" "配置系统测试" "基础设施覆盖率测试" "集成测试")
    local failed_tests=0
    
    # 遍历所有测试并构建
    for i in "${!tests[@]}"; do
        local test_script="${SCRIPT_DIR}/${tests[$i]}"
        local test_name="${test_names[$i]}"
        
        echo_info "\n===== 构建${test_name} ====="
        if "$test_script" --linux; then
            echo_info "${test_name}构建成功！"
        else
            echo_error "${test_name}构建失败！"
            failed_tests=$((failed_tests + 1))
        fi
    done
    
    echo_info "\n===== 所有单元测试构建完成 ====="
    
    if [ $failed_tests -eq 0 ]; then
        echo_info "所有单元测试构建成功！"
        
        # 构建Linux GUI版本以验证整体项目编译正常
        echo_info "\n===== 构建Linux GUI版本以验证整体项目编译正常 ======"
        cd "${SCRIPT_DIR}/../"
        if ./build.sh --linux-gui; then
            echo_info "Linux GUI版本构建成功！"
            return 0
        else
            echo_error "Linux GUI版本构建失败！请检查代码变更是否影响了整体编译。"
            return 1
        fi
    else
        echo_error "有${failed_tests}个测试构建失败！"
        return 1
    fi
}

# 清理所有单元测试构建目录
clean_all_builds() {
    echo_info "开始清理所有单元测试构建目录..."
    
    # 定义测试列表
    local tests=("build_eventbus_test.sh" "build_errorhandling_test.sh" "build_log_test.sh" "build_shm_test.sh" "build_config_test.sh" "build_infra_coverage_test.sh" "build_integration_tests.sh")
    local test_names=("EventBus测试" "ErrorHandling测试" "Log系统测试" "共享内存测试" "配置系统测试" "基础设施覆盖率测试" "集成测试")
    
    # 遍历所有测试并清理
    for i in "${!tests[@]}"; do
        local test_script="${SCRIPT_DIR}/${tests[$i]}"
        local test_name="${test_names[$i]}"
        
        echo_info "清理${test_name}构建目录..."
        "$test_script" --clean
    done
    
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
    case "$1" in
        --linux)
            build_all_linux_tests
            ;;
        --clean)
            clean_all_builds
            ;;
        --help)
            show_help
            ;;
        *)
            echo_error "无效的参数: $1"
            show_help
            exit 1
            ;;
    esac
}

# 执行主函数
main "$@"