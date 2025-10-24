#!/bin/bash

# 统一构建入口脚本
# 用法: ./build.sh [options]
# 选项:
#   --linux        构建Linux GUI版本和单元测试
#   --linux-gui    构建Linux GUI版本
#   --arm-gui      构建ARM GUI版本
#   --linux-test   构建Linux测试版本
#   --arm-test     构建ARM测试版本
#   --all          构建所有版本
#   --clean        清理所有构建目录
#   --help         显示帮助信息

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
    echo -e "${blue}用法: ./build.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux${reset}        构建Linux GUI版本和单元测试"
    echo -e "  ${green}--linux-gui${reset}    构建Linux GUI版本"
    echo -e "  ${green}--arm-gui${reset}      构建ARM GUI版本"
    echo -e "  ${green}--linux-test${reset}   构建Linux测试版本"
    echo -e "  ${green}--arm-test${reset}     构建ARM测试版本"
    echo -e "  ${green}--all${reset}          构建所有版本"
    echo -e "  ${green}--clean${reset}        清理所有构建目录"
    echo -e "  ${green}--help${reset}         显示帮助信息"
    echo -e "\n${yellow}环境变量:${reset}"
    echo -e "  ${green}SDK_PATH${reset}       指定ARM工具链路径 (默认: /opt/aarch64-nuvoton-linux-gnu_sdk-buildroot)"
    echo -e "  ${green}CROSS_COMPILE${reset}  指定交叉编译工具链前缀 (默认: aarch64-nuvoton-linux-gnu-)"
}

# 创建必要的目录
create_directories() {
    mkdir -p "${PROJECT_ROOT}/build"
    mkdir -p "${PROJECT_ROOT}/bin"
}

# 清理构建目录
clean_build() {
    echo_info "正在清理构建目录..."
    rm -rf "${PROJECT_ROOT}/build"
    echo_info "构建目录清理完成！"
}

# 调用cmake构建脚本
build_target() {
    local target_type=$1
    local build_script="${SCRIPT_DIR}/cmake/build_all.sh"
    
    if [ ! -f "$build_script" ]; then
        echo_error "构建脚本不存在: $build_script"
        return 1
    fi
    
    # 在构建前自动清理，除了--clean和--help参数
    if [[ "$target_type" != "--clean" && "$target_type" != "--help" ]]; then
        echo_info "构建前自动清理构建目录..."
        rm -rf "${PROJECT_ROOT}/build"
        create_directories
    fi
    
    chmod +x "$build_script"
    "$build_script" "$target_type"
    return $?
}

# 主函数
main() {
    # 确保目录存在
    create_directories
    
    # 如果没有参数，显示帮助信息
    if [ $# -eq 0 ]; then
        show_help
        exit 0
    fi

    # 处理命令行参数
    while [ $# -gt 0 ]; do
        case "$1" in
            --linux)
                # 构建Linux GUI版本和单元测试
                echo_info "构建Linux GUI版本和单元测试..."
                if ! bash "${SCRIPT_DIR}/tests/build_all_tests.sh" --linux; then
                    echo_error "单元测试构建失败！"
                    exit 1
                fi
                build_target "--linux-gui"
                exit $?
                ;;
            --linux-gui)
                # 仅构建Linux GUI可执行文件（必须构建）
                echo_info "仅构建Linux GUI可执行文件..."
                # 无论GUI是否存在，都要构建GUI进程
                echo_info "开始构建Linux GUI..."
                build_target "--linux-gui"
                build_result=$?
                
                # 检查测试进程是否存在，不存在时才构建测试进程
                if [ ! -f "${PROJECT_ROOT}/bin/LinuxControlTest" ]; then
                    echo_info "Linux测试进程不存在，开始构建测试进程..."
                    build_target "--linux-test"
                else
                    echo_info "Linux测试进程已存在，跳过构建测试进程..."
                fi
                exit $build_result
                ;;
            --arm-gui)
                build_target "--arm-gui"
                exit $?
                ;;
            --linux-test)
                build_target "--linux-test"
                exit $?
                ;;
            --arm-test)
                build_target "--arm-test"
                exit $?
                ;;
            --all)
                # 构建所有版本时，先构建单元测试
                echo_info "构建所有版本之前先构建单元测试..."
                if ! bash "${SCRIPT_DIR}/tests/build_all_tests.sh" --linux; then
                    echo_error "单元测试构建失败！"
                    exit 1
                fi
                build_target "--all"
                exit $?
                ;;
            --clean)
                build_target "--clean"
                exit $?
                ;;
            --help)
                build_target "--help"
                exit $?
                ;;
            *)
                echo_error "无效的参数: $1"
                show_help
                exit 1
                ;;
        esac
        shift
    done
}

# 执行主函数
main "$@"