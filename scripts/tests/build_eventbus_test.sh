#!/bin/bash

# EventBus单元测试构建脚本
# 注意: 单元测试（使用GTest的代码）只在X86 Linux环境下执行
# 用法: ./build_eventbus_test.sh [options]
# 选项:
#   --linux      构建Linux版本的EventBus测试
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

# 构建目录
BUILD_DIR="${PROJECT_ROOT}/build"
LINUX_EVENTBUS_TEST_BUILD_DIR="${BUILD_DIR}/linux_eventbus_test"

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
    echo -e "${blue}用法: ./build_eventbus_test.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux${reset}      构建Linux版本的EventBus测试"
    echo -e "  ${green}--clean${reset}      清理构建目录"
    echo -e "  ${green}--help${reset}       显示帮助信息"
    echo -e "\n${yellow}注意:${reset}"
    echo -e "  单元测试（使用GTest的代码）只在X86 Linux环境下执行"
    echo -e "  ARM版本的测试请使用build_all.sh脚本"
}

# 清理构建目录
clean_build() {
    echo_info "正在清理EventBus测试构建目录..."
    rm -rf "${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
    echo_info "EventBus测试构建目录清理完成！"
}

# 构建Linux版本的EventBus测试
build_linux_eventbus_test() {
    echo_info "正在构建Linux版本的EventBus测试..."
    mkdir -p "${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    cd "${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/test_case/eventbus"
    if [ $? -ne 0 ]; then
        echo_error "Linux EventBus测试配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux EventBus测试构建失败！"
        return 1
    fi
    echo_info "Linux EventBus测试构建完成！"
    return 0
}

# 显示构建结果
display_results() {
    echo -e "\n${yellow}构建结果：${reset}"
    echo -e "${blue}可执行文件列表：${reset}"
    ls -la "${PROJECT_ROOT}/bin" | grep event_bus_tests || echo_warn "无生成的可执行文件"
}

# 运行测试
run_tests() {
    echo_info "正在运行EventBus测试..."
    # 确保日志目录存在
    mkdir -p "${PROJECT_ROOT}/logs/tests"
    cd "${PROJECT_ROOT}/bin"
    ./event_bus_tests > "${PROJECT_ROOT}/logs/tests/event_bus_tests.log" 2>&1
    if [ $? -ne 0 ]; then
        echo_error "EventBus测试执行失败！"
        return 1
    fi
    echo_info "EventBus测试执行完成！"
    echo_info "测试日志已保存至: ${PROJECT_ROOT}/logs/tests/event_bus_tests.log"
    return 0
}

# 主函数
main() {
    # 确保目录存在
    mkdir -p "${BUILD_DIR}"
    
    # 如果没有参数，显示帮助信息
    if [ $# -eq 0 ]; then
        show_help
        exit 0
    fi

    # 处理命令行参数
    while [ $# -gt 0 ]; do
        case "$1" in
            --linux)
                build_linux_eventbus_test && display_results && run_tests
                shift
                ;;
            --clean)
                clean_build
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