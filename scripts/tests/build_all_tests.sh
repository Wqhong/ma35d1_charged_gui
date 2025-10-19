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
    
    # 构建EventBus测试
    echo_info "\n===== 构建EventBus测试 ====="
    if ! "${SCRIPT_DIR}/build_eventbus_test.sh" --linux; then
        echo_error "EventBus测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "EventBus测试构建成功！"
    
    # 构建领域层测试
    echo_info "\n===== 构建领域层测试 ====="
    if ! "${SCRIPT_DIR}/build_domain_test.sh" --linux; then
        echo_error "领域层测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "领域层测试构建成功！"
    
    # 构建ErrorHandling测试
    echo_info "\n===== 构建ErrorHandling测试 ====="
    if ! "${SCRIPT_DIR}/build_errorhandling_test.sh" --linux; then
        echo_error "ErrorHandling测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "ErrorHandling测试构建成功！"
    
    # 构建新日志系统接口测试
    echo_info "\n===== 构建新日志系统接口测试 ====="
    if ! "${SCRIPT_DIR}/build_logging_test.sh" --linux; then
        echo_error "新日志系统接口测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "新日志系统接口测试构建成功！"
    
    # 构建共享内存测试
    echo_info "\n===== 构建共享内存测试 ====="
    if ! "${SCRIPT_DIR}/build_shm_test.sh" --linux; then
        echo_error "共享内存测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "共享内存测试构建成功！"
    
    # 构建配置系统测试
    echo_info "\n===== 构建配置系统测试 ====="
    if ! "${SCRIPT_DIR}/build_config_test.sh" --linux; then
        echo_error "配置系统测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "配置系统测试构建成功！"
    
    # 构建通信模块测试
    echo_info "\n===== 构建通信模块测试 ====="
    if ! "${SCRIPT_DIR}/build_communication_test.sh" --linux; then
        echo_error "通信模块测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "通信模块测试构建成功！"
    
    # 构建基础设施覆盖率测试
    echo_info "\n===== 构建基础设施覆盖率测试 ====="
    if ! "${SCRIPT_DIR}/build_infra_coverage_test.sh" --linux; then
        echo_error "基础设施覆盖率测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "基础设施覆盖率测试构建成功！"
    
    # 构建集成测试
    echo_info "\n===== 构建集成测试 ====="
    if ! "${SCRIPT_DIR}/build_integration_tests.sh" --linux; then
        echo_error "集成测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "集成测试构建成功！"
    
    echo_info "\n===== 所有单元测试构建完成 ====="
    
    echo_info "所有测试构建均成功！"
    return 0
}

# 清理所有单元测试构建目录
clean_all_builds() {
    echo_info "开始清理所有单元测试构建目录..."
    
    # 清理EventBus测试构建目录
    echo_info "清理EventBus测试构建目录..."
    "${SCRIPT_DIR}/build_eventbus_test.sh" --clean
    
    # 清理ErrorHandling测试构建目录
    echo_info "清理ErrorHandling测试构建目录..."
    "${SCRIPT_DIR}/build_errorhandling_test.sh" --clean
    
    # 清理新日志系统接口测试构建目录
    echo_info "清理新日志系统接口测试构建目录..."
    "${SCRIPT_DIR}/build_logging_test.sh" --clean
    
    # 清理共享内存测试构建目录
    echo_info "清理共享内存测试构建目录..."
    "${SCRIPT_DIR}/build_shm_test.sh" --clean
    
    # 清理配置系统测试构建目录
    echo_info "清理配置系统测试构建目录..."
    "${SCRIPT_DIR}/build_config_test.sh" --clean
    
    # 清理通信模块测试构建目录
    echo_info "清理通信模块测试构建目录..."
    "${SCRIPT_DIR}/build_communication_test.sh" --clean
    
    # 清理基础设施覆盖率测试构建目录
    echo_info "清理基础设施覆盖率测试构建目录..."
    "${SCRIPT_DIR}/build_infra_coverage_test.sh" --clean
    
    # 清理集成测试构建目录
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