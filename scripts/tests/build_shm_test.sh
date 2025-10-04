#!/bin/bash

# 共享内存测试构建脚本
# 注意: 单元测试（使用GTest的代码）只在X86 Linux环境下执行
# 用法: ./build_shm_test.sh [options]
# 选项:
#   --linux      构建Linux版本的共享内存测试（包含单元测试）
#   --clean      清理构建目录
#   --help       显示帮助信息

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
yellow="\033[33m"
reset="\033[0m"

# 项目根目录
PROJECT_ROOT="$(pwd)"

# 构建目录
BUILD_DIR="${PROJECT_ROOT}/build"
LINUX_SHM_TEST_BUILD_DIR="${BUILD_DIR}/linux_shm_test"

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
    echo -e "${blue}用法: ./build_shm_test.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux${reset}      构建Linux版本的共享内存测试（包含单元测试）"
    echo -e "  ${green}--clean${reset}      清理构建目录"
    echo -e "  ${green}--help${reset}       显示帮助信息"
    echo -e "\n${yellow}注意:${reset}"
    echo -e "  单元测试（使用GTest的代码）只在X86 Linux环境下执行"
    echo -e "  ARM版本的测试请使用build_all.sh脚本并会自动跳过单元测试部分"
}

# 检查编译器是否存在
check_compiler() {
    local compiler_name="$1"
    local compiler_path
    
    # 直接检查SDK路径下的编译器
    if [ -d "${SDK_PATH}/bin" ] && [ -x "${SDK_PATH}/bin/${compiler_name}" ]; then
        compiler_path="${SDK_PATH}/bin/${compiler_name}"
        echo_info "找到编译器: $compiler_path" >&2
        echo "$compiler_path"
        return 0
    fi
    
    # 检查系统PATH中的编译器
    compiler_path=$(which "$compiler_name" 2>/dev/null)
    if [ -z "$compiler_path" ]; then
        echo_error "编译器 $compiler_name 未找到！" >&2
        echo_warn "请确保工具链已正确安装且在PATH环境变量中。" >&2
        echo_warn "或者通过环境变量指定工具链路径：" >&2
        echo_warn "  export SDK_PATH=/path/to/your/arm-toolchain" >&2
        return 1
    fi
    echo_info "找到编译器: $compiler_path" >&2
    echo "$compiler_path"
    return 0
}

# 初始化ARM构建环境
init_arm_env() {
    # ARM构建配置 - 使用用户提供的工具链路径
    : ${SDK_PATH:="/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot"}
    : ${CROSS_COMPILE:="aarch64-nuvoton-linux-gnu-"}
    
    echo_info "设置ARM构建环境..." >&2
    echo_info "SDK_PATH=${SDK_PATH}" >&2
    echo_info "CROSS_COMPILE=${CROSS_COMPILE}" >&2
    
    # 检查SDK路径是否存在
    if [ ! -d "${SDK_PATH}" ]; then
        echo_error "ARM工具链路径不存在: ${SDK_PATH}" >&2
        echo_error "请检查工具链是否正确安装" >&2
        return 1
    fi
    
    # 将工具链bin目录添加到PATH
    if [ -d "${SDK_PATH}/bin" ]; then
        export PATH="${SDK_PATH}/bin:${PATH}"
    fi
    
    if [ -d "${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin" ]; then
        export PATH="${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin:${PATH}"
    fi
    
    return 0
}

# 清理构建目录
clean_build() {
    echo_info "正在清理共享内存测试构建目录..."
    rm -rf "${LINUX_SHM_TEST_BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
    echo_info "共享内存测试构建目录清理完成！"
}

# 构建Linux版本的共享内存测试
build_linux_shm_test() {
    echo_info "正在构建Linux版本的共享内存测试..."
    mkdir -p "${LINUX_SHM_TEST_BUILD_DIR}"
    cd "${LINUX_SHM_TEST_BUILD_DIR}"
    # 只构建shm子目录的测试
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF -DCMAKE_EXE_LINKER_FLAGS="-lrt" "${PROJECT_ROOT}/test_case/shm"
    if [ $? -ne 0 ]; then
        echo_error "Linux共享内存测试配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux共享内存测试构建失败！"
        return 1
    fi
    echo_info "Linux共享内存测试构建完成！"
    return 0
}

# 显示构建结果
display_results() {
    echo -e "\n${yellow}构建结果：${reset}"
    echo -e "${blue}可执行文件列表：${reset}"
    ls -la "${PROJECT_ROOT}/bin" | grep -v '\.\.' || echo_warn "无生成的可执行文件"
}

# 运行测试
run_tests() {
    echo_info "正在运行共享内存测试..."
    # 确保日志目录存在
    mkdir -p "${PROJECT_ROOT}/logs/tests"
    cd "${PROJECT_ROOT}/bin"
    ./LinuxShmTest > "${PROJECT_ROOT}/logs/tests/shm_test.log" 2>&1
    if [ $? -ne 0 ]; then
        echo_error "共享内存测试执行失败！"
        return 1
    fi
    echo_info "共享内存测试执行完成！"
    echo_info "测试日志已保存至: ${PROJECT_ROOT}/logs/tests/shm_test.log"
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
                build_linux_shm_test && display_results && run_tests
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