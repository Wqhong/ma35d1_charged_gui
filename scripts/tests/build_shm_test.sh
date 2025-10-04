#!/bin/bash

# 共享内存测试构建脚本

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
reset="\033[0m"

# 项目根目录
SCRIPT_PATH=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT_PATH")
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 构建目录
BUILD_DIR="${PROJECT_ROOT}/build"
LINUX_SHM_TEST_BUILD_DIR="${BUILD_DIR}/linux_shm_test"

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
}

# 清理构建目录
clean_build() {
    rm -rf "${LINUX_SHM_TEST_BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
}

# 构建Linux版本的共享内存测试
build_linux_shm_test() {
    mkdir -p "${LINUX_SHM_TEST_BUILD_DIR}"
    cd "${LINUX_SHM_TEST_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/test_case/shm"
    if [ $? -ne 0 ]; then
        echo_error "Linux 共享内存测试配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux 共享内存测试构建失败！"
        return 1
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