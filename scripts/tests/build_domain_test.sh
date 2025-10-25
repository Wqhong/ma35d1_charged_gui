#!/bin/bash

# 启用错误时立即退出
set -e

# 领域层单元测试构建脚本
# 用法: ./build_domain_test.sh [options]
# 选项:
#   --linux      构建Linux版本的领域层单元测试
#   --clean      清理构建目录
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
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
}

# 显示帮助信息
show_help() {
    echo -e "${blue}用法: ./build_domain_test.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux${reset}      构建Linux版本的领域层单元测试（输出为charging_gun_test和log_adapter_test）"
    echo -e "  ${green}--clean${reset}      清理构建目录"
    echo -e "  ${green}--help${reset}       显示帮助信息"
}

# 清理构建目录
clean_build() {
    echo_info "清理领域层单元测试构建目录..."
    rm -rf "${PROJECT_ROOT}/build/test_case/domain"
    rm -f "${PROJECT_ROOT}/bin/domain_test"
    rm -f "${PROJECT_ROOT}/bin/charging_gun_test"
    rm -f "${PROJECT_ROOT}/bin/log_adapter_test"
    echo_info "清理完成！"
}

# 构建Linux版本的领域层单元测试
build_linux() {
    echo_info "开始构建Linux版本的领域层单元测试..."
    
    # 创建构建目录
    mkdir -p "${PROJECT_ROOT}/build/test_case/domain"
    cd "${PROJECT_ROOT}/build/test_case/domain"
    
    # 执行CMake
    echo_info "运行CMake配置..."
    cmake "${PROJECT_ROOT}/test_case/domain" || {
        echo_error "CMake配置失败！"
        return 1
    }
    
    # 执行make
    echo_info "开始编译..."
    make || {
        echo_error "编译失败！"
        return 1
    }
    
    # 检查可执行文件是否生成
    local success=true
    local charging_gun_test="${PROJECT_ROOT}/bin/charging_gun_test"
    local log_adapter_test="${PROJECT_ROOT}/bin/log_adapter_test"
    
    if [ ! -f "${charging_gun_test}" ]; then
        echo_error "充电枪测试可执行文件未生成！"
        success=false
    fi
    
    if [ ! -f "${log_adapter_test}" ]; then
        echo_error "日志适配器测试可执行文件未生成！"
        success=false
    fi
    
    if [ "$success" = true ]; then
        echo_info "${green}Linux版本的领域层单元测试构建成功！${reset}"
        echo_info "充电枪测试可执行文件: ${charging_gun_test}"
        echo_info "日志适配器测试可执行文件: ${log_adapter_test}"
        return 0
    else
        return 1
    fi
}

# 处理命令行参数
if [ $# -eq 0 ]; then
    show_help
    exit 1
fi

while [ $# -gt 0 ]; do
    case "$1" in
        --linux)
            build_linux
            exit $?
            ;;
        --clean)
            clean_build
            exit 0
            ;;
        --help)
            show_help
            exit 0
            ;;
        *)
            echo_error "未知选项: $1"
            show_help
            exit 1
            ;;
    esac
    shift
done