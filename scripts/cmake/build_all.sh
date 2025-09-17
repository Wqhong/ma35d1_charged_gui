#!/bin/bash

# 构建脚本 - 用于生成四个不同的可执行文件
# 用法: ./build_all.sh [options]
# 选项:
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
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 构建目录
BUILD_DIR="${PROJECT_ROOT}/build"
LINUX_GUI_BUILD_DIR="${BUILD_DIR}/linux_gui"
ARM_GUI_BUILD_DIR="${BUILD_DIR}/arm_gui"
LINUX_TEST_BUILD_DIR="${BUILD_DIR}/linux_test"
ARM_TEST_BUILD_DIR="${BUILD_DIR}/arm_test"

# 输出目录
BIN_DIR="${PROJECT_ROOT}/bin"

# 显示帮助信息
show_help() {
    echo -e "${blue}用法: ./build_all.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux-gui${reset}    构建Linux GUI版本"
    echo -e "  ${green}--arm-gui${reset}      构建ARM GUI版本"
    echo -e "  ${green}--linux-test${reset}   构建Linux测试版本"
    echo -e "  ${green}--arm-test${reset}     构建ARM测试版本"
    echo -e "  ${green}--all${reset}          构建所有版本"
    echo -e "  ${green}--clean${reset}        清理所有构建目录"
    echo -e "  ${green}--help${reset}         显示帮助信息"
}

# 清理构建目录
clean_build() {
    echo -e "${blue}正在清理构建目录...${reset}"
    rm -rf "${BUILD_DIR}"
    echo -e "${green}构建目录清理完成！${reset}"
}

# 构建Linux GUI版本
build_linux_gui() {
    echo -e "${blue}正在构建Linux GUI版本...${reset}"
    mkdir -p "${LINUX_GUI_BUILD_DIR}"
    cd "${LINUX_GUI_BUILD_DIR}"
    cmake -DQT_DIR="/usr/lib/x86_64-linux-gnu/cmake/Qt5" -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/src"
    if [ $? -ne 0 ]; then
        echo -e "${red}Linux GUI版本配置失败！${reset}"
        exit 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo -e "${red}Linux GUI版本构建失败！${reset}"
        exit 1
    fi
    echo -e "${green}Linux GUI版本构建完成！${reset}"
}

# 构建ARM GUI版本
build_arm_gui() {
    echo -e "${blue}正在构建ARM GUI版本...${reset}"
    mkdir -p "${ARM_GUI_BUILD_DIR}"
    cd "${ARM_GUI_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=ON "${PROJECT_ROOT}/src"
    if [ $? -ne 0 ]; then
        echo -e "${red}ARM GUI版本配置失败！${reset}"
        exit 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo -e "${red}ARM GUI版本构建失败！${reset}"
        exit 1
    fi
    echo -e "${green}ARM GUI版本构建完成！${reset}"
}

# 构建Linux测试版本
build_linux_test() {
    echo -e "${blue}正在构建Linux测试版本...${reset}"
    mkdir -p "${LINUX_TEST_BUILD_DIR}"
    cd "${LINUX_TEST_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF -DBUILD_LINUX_TEST=ON "${PROJECT_ROOT}/src"
    if [ $? -ne 0 ]; then
        echo -e "${red}Linux测试版本配置失败！${reset}"
        exit 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo -e "${red}Linux测试版本构建失败！${reset}"
        exit 1
    fi
    echo -e "${green}Linux测试版本构建完成！${reset}"
}

# 构建ARM测试版本
build_arm_test() {
    echo -e "${blue}正在构建ARM测试版本...${reset}"
    mkdir -p "${ARM_TEST_BUILD_DIR}"
    cd "${ARM_TEST_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=ON -DBUILD_ARM_TEST=ON "${PROJECT_ROOT}/src"
    if [ $? -ne 0 ]; then
        echo -e "${red}ARM测试版本配置失败！${reset}"
        exit 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo -e "${red}ARM测试版本构建失败！${reset}"
        exit 1
    fi
    echo -e "${green}ARM测试版本构建完成！${reset}"
}

# 构建所有版本
build_all() {
    echo -e "${blue}正在构建所有版本...${reset}"
    build_linux_gui
    build_arm_gui
    build_linux_test
    build_arm_test
    echo -e "${green}所有版本构建完成！${reset}"
}

# 显示构建结果
display_results() {
    echo -e "\n${yellow}构建结果：${reset}"
    echo -e "${blue}可执行文件列表：${reset}"
    ls -la "${BIN_DIR}" | grep -v '\.\.'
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
            --linux-gui)
                build_linux_gui
                display_results
                shift
                ;;
            --arm-gui)
                build_arm_gui
                display_results
                shift
                ;;
            --linux-test)
                build_linux_test
                display_results
                shift
                ;;
            --arm-test)
                build_arm_test
                display_results
                shift
                ;;
            --all)
                build_all
                display_results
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
                echo -e "${red}无效的参数: $1${reset}"
                show_help
                exit 1
                ;;
        esac
    done
}

# 执行主函数
main "$@"