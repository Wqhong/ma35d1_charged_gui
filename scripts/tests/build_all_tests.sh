#!/bin/bash

# 启用错误时立即退出
set -e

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
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 确保bin目录存在
BIN_DIR="${PROJECT_ROOT}/bin"
mkdir -p "${BIN_DIR}"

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
    
    # 清理旧的测试可执行文件
    echo_info "清理旧的测试可执行文件..."
    rm -f "${BIN_DIR}"/*_test*
    
    # 构建根目录的EventBus测试
    echo_info "
===== 构建根目录EventBus测试 ====="
    if ! ${SCRIPT_DIR}/build_root_eventbus_test.sh; then
        echo_error "根目录EventBus测试构建失败！立即停止脚本执行。"
        exit 1
    fi
    echo_info "根目录EventBus测试构建成功！"
    
    # 构建领域层测试（生成charging_gun_test和log_adapter_test）
    echo_info "\n===== 构建领域层测试 (输出: charging_gun_test, log_adapter_test) ====="
    if ! "${SCRIPT_DIR}/build_domain_test.sh" --linux; then
        echo_error "领域层测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "领域层测试构建成功！"
    
    # 构建ErrorHandling测试 (输出: errorhandling_test)
    echo_info "\n===== 构建ErrorHandling测试 (输出: errorhandling_test) ====="
    if ! "${SCRIPT_DIR}/build_errorhandling_test.sh" --linux; then
        echo_error "ErrorHandling测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "ErrorHandling测试构建成功！"
    
    # 构建日志系统测试 (输出: logging_test)
    echo_info "\n===== 构建日志系统测试 (输出: logging_test) ====="
    if ! "${SCRIPT_DIR}/build_logging_test.sh" --linux; then
        echo_error "日志系统测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "日志系统测试构建成功！"
    
    # 构建共享内存测试 (输出: shm_test)
    echo_info "\n===== 构建共享内存测试 (输出: shm_test) ====="
    if ! "${SCRIPT_DIR}/build_shm_test.sh" --linux; then
        echo_error "共享内存测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "共享内存测试构建成功！"
    
    # 构建配置系统测试 (输出: config_test)
    echo_info "\n===== 构建配置系统测试 (输出: config_test) ====="
    if ! "${SCRIPT_DIR}/build_config_test.sh" --linux; then
        echo_error "配置系统测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "配置系统测试构建成功！"
    
    # 构建通信模块测试 (输出: communication_test)
    echo_info "\n===== 构建通信模块测试 (输出: communication_test) ====="
    if ! "${SCRIPT_DIR}/build_communication_test.sh"; then
        echo_error "通信模块测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "通信模块测试构建成功！"
    
    # 基础设施覆盖率测试直接在CMakeLists.txt中构建
    
    # 构建集成测试
    echo_info "\n===== 构建集成测试 (输出: infra_test) ====="
    if ! "${SCRIPT_DIR}/build_integration_tests.sh" --linux; then
        echo_error "集成测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "集成测试构建成功！"
    
    # 构建充电枪仓储测试 (输出: charging_gun_repository_test)
    echo_info "\n===== 构建充电枪仓储测试 (输出: charging_gun_repository_test) ====="
    if ! "${SCRIPT_DIR}/build_charging_gun_repository_test.sh"; then
        echo_error "充电枪仓储测试构建失败！立即停止脚本执行。"
        return 1
    fi
    echo_info "充电枪仓储测试构建成功！"
    
    echo_info "\n===== 所有单元测试构建完成 ====="
    
    echo_info "所有测试构建均成功！"
    echo_info "测试可执行文件列表:"
    ls -la "${BIN_DIR}" | grep "_test"
    
    echo_info "\n===== 构建和可执行文件对应关系 ====="
    echo_info "1. build_root_eventbus_test.sh   -> event_bus_test"
    echo_info "2. build_domain_test.sh          -> charging_gun_test, log_adapter_test"
    echo_info "3. build_errorhandling_test.sh   -> errorhandling_test"
    echo_info "4. build_logging_test.sh         -> logging_test"
    echo_info "5. build_shm_test.sh             -> shm_test"
    echo_info "6. build_config_test.sh          -> config_test"
    echo_info "7. build_communication_test.sh   -> communication_test"
    echo_info "8. build_infra_coverage_test.sh  -> infra_coverage_test"
    echo_info "9. build_integration_tests.sh    -> infra_test"
    echo_info "10. build_charging_gun_repository_test.sh -> charging_gun_repository_test"
    return 0
}

# 清理所有单元测试构建目录
clean_all_builds() {
    echo_info "开始清理所有单元测试构建目录..."
    
    # 清理所有构建脚本的构建目录
    local build_scripts=(
        "build_root_eventbus_test.sh"
        "build_domain_test.sh"
        "build_errorhandling_test.sh"
        "build_logging_test.sh"
        "build_shm_test.sh"
        "build_config_test.sh"
        "build_communication_test.sh"
        "build_infra_coverage_test.sh"
        "build_integration_tests.sh"
        "build_charging_gun_repository_test.sh"
    )
    
    for script in "${build_scripts[@]}"; do
        if [ -f "${SCRIPT_DIR}/${script}" ]; then
            echo_info "清理$(echo "${script}" | sed 's/build_//' | sed 's/\.sh//')测试构建目录..."
            "${SCRIPT_DIR}/${script}" --clean
        else
            echo_info "警告: 脚本 ${script} 不存在，跳过清理"
        fi
    done
    
    # 清理bin目录中的测试可执行文件
    echo_info "清理bin目录中的测试可执行文件..."
    rm -f "${BIN_DIR}"/*_test*
    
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
            if ! build_all_linux_tests; then
                echo_error "构建所有Linux版本单元测试失败！"
                exit 1
            fi
            ;;
        --clean)
            if ! clean_all_builds; then
                echo_error "清理所有单元测试构建目录失败！"
                exit 1
            fi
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
}

# 执行主函数
main "$@"