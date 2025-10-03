#!/bin/bash

# 构建脚本 - 用于生成不同的可执行文件
# 用法: ./build_all.sh [options]
# 选项:
#   --linux-gui       构建Linux GUI版本
#   --arm-gui         构建ARM GUI版本
#   --linux-test      构建Linux测试版本
#   --arm-test        构建ARM测试版本
#   --linux-infra-test 构建Linux基础设施层测试
#   --arm-infra-test   构建ARM基础设施层测试
#   --all             构建所有版本
#   --clean           清理所有构建目录
#   --help            显示帮助信息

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
LINUX_INFRA_TEST_BUILD_DIR="${BUILD_DIR}/linux_infra_test"
ARM_INFRA_TEST_BUILD_DIR="${BUILD_DIR}/arm_infra_test"

# 输出目录
BIN_DIR="${PROJECT_ROOT}/bin"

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
    echo -e "${blue}用法: ./build_all.sh [options]${reset}"
    echo -e "${yellow}选项:${reset}"
    echo -e "  ${green}--linux-gui${reset}       构建Linux GUI版本"
    echo -e "  ${green}--arm-gui${reset}         构建ARM GUI版本"
    echo -e "  ${green}--linux-test${reset}      构建Linux测试版本"
    echo -e "  ${green}--arm-test${reset}        构建ARM测试版本"
    echo -e "  ${green}--linux-infra-test${reset} 构建Linux基础设施层测试"
    echo -e "  ${green}--arm-infra-test${reset}   构建ARM基础设施层测试"
    echo -e "  ${green}--all${reset}             构建所有版本"
    echo -e "  ${green}--clean${reset}           清理所有构建目录"
    echo -e "  ${green}--help${reset}            显示帮助信息"
    echo -e "\n${yellow}环境变量:${reset}"
    echo -e "  ${green}SDK_PATH${reset}       指定ARM工具链路径 (默认: /opt/aarch64-nuvoton-linux-gnu_sdk-buildroot)"
    echo -e "  ${green}CROSS_COMPILE${reset}  指定交叉编译工具链前缀 (默认: aarch64-nuvoton-linux-gnu-)"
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
    echo_info "正在清理构建目录..."
    rm -rf "${BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
    echo_info "构建目录清理完成！"
}

# 创建必要的目录
create_directories() {
    mkdir -p "${BUILD_DIR}"
    mkdir -p "${BIN_DIR}"
}

# 构建Linux GUI版本
build_linux_gui() {
    echo_info "正在构建Linux GUI版本..."
    mkdir -p "${LINUX_GUI_BUILD_DIR}"
    cd "${LINUX_GUI_BUILD_DIR}"
    cmake -DQT_DIR="/usr/lib/x86_64-linux-gnu/cmake/Qt5" -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/src"
    if [ $? -ne 0 ]; then
        echo_error "Linux GUI版本配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux GUI版本构建失败！"
        return 1
    fi
    echo_info "Linux GUI版本构建完成！"
    return 0
}

# 构建ARM GUI版本
build_arm_gui() {
    echo_info "正在构建ARM GUI版本..."
    
    # 保存原始PATH环境变量
    local original_path="$PATH"
    
    # 初始化ARM构建环境
    init_arm_env
    local env_status=$?
    
    # 检查ARM构建环境是否初始化成功
    if [ $env_status -ne 0 ]; then
        echo_error "ARM构建环境初始化失败，跳过ARM GUI版本构建。"
        return 0  # 返回成功以便继续构建其他版本
    fi
    
    # 检查ARM编译器是否存在
    local gcc_path
    gcc_path=$(check_compiler "${CROSS_COMPILE}gcc")
    local gcc_status=$?
    
    local gpp_path
    gpp_path=$(check_compiler "${CROSS_COMPILE}g++")
    local gpp_status=$?
    
    # 如果工具链不存在，无法进行ARM构建
    if [ $gcc_status -ne 0 ] || [ $gpp_status -ne 0 ]; then
        echo_error "ARM GUI版本构建需要${CROSS_COMPILE}工具链。"
        echo_error "跳过ARM GUI版本构建。"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 0  # 返回成功以便继续构建其他版本
    fi
    
    mkdir -p "${ARM_GUI_BUILD_DIR}"
    cd "${ARM_GUI_BUILD_DIR}"
    
    # 配置CMake参数，使用绝对路径指定编译器
    CMAKE_ARGS="-DCMAKE_C_COMPILER=${gcc_path} -DCMAKE_CXX_COMPILER=${gpp_path} \
                -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=ON"
    
    # 添加sysroot参数
    SYSROOT="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
    if [ -d "${SYSROOT}" ]; then
        CMAKE_ARGS="${CMAKE_ARGS} -DCMAKE_SYSROOT=${SYSROOT}"
        echo_info "使用SYSROOT: ${SYSROOT}"
    fi
    
    # 添加CMAKE_FIND_ROOT_PATH_MODE参数确保正确查找库文件
    CMAKE_ARGS="${CMAKE_ARGS} \
                -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
                -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
                -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY"
    
    echo_info "执行CMake配置: cmake ${CMAKE_ARGS} ${PROJECT_ROOT}/src"
    eval cmake ${CMAKE_ARGS} "${PROJECT_ROOT}/src"
    if [ $? -ne 0 ]; then
        echo_error "ARM GUI版本配置失败！"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 1
    fi
    
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "ARM GUI版本构建失败！"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 1
    fi
    
    echo_info "ARM GUI版本构建完成！"
    # 恢复原始PATH环境变量
    export PATH="$original_path"
    return 0
}

# 构建Linux测试版本
build_linux_test() {
    echo_info "正在构建Linux测试版本..."
    mkdir -p "${LINUX_TEST_BUILD_DIR}"
    cd "${LINUX_TEST_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/simu_test"
    if [ $? -ne 0 ]; then
        echo_error "Linux测试版本配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux测试版本构建失败！"
        return 1
    fi
    echo_info "Linux测试版本构建完成！"
    return 0
}

# 构建ARM测试版本
build_arm_test() {
    echo_info "正在构建ARM测试版本..."
    
    # 保存原始PATH环境变量
    local original_path="$PATH"
    
    # 初始化ARM构建环境
    init_arm_env
    local env_status=$?
    
    # 检查ARM构建环境是否初始化成功
    if [ $env_status -ne 0 ]; then
        echo_error "ARM构建环境初始化失败，跳过ARM测试版本构建。"
        return 0  # 返回成功以便继续构建其他版本
    fi
    
    # 检查ARM编译器是否存在
    local gcc_path
    gcc_path=$(check_compiler "${CROSS_COMPILE}gcc")
    local gcc_status=$?
    
    local gpp_path
    gpp_path=$(check_compiler "${CROSS_COMPILE}g++")
    local gpp_status=$?
    
    # 如果工具链不存在，无法进行ARM构建
    if [ $gcc_status -ne 0 ] || [ $gpp_status -ne 0 ]; then
        echo_error "ARM测试版本构建需要${CROSS_COMPILE}工具链。"
        echo_error "跳过ARM测试版本构建。"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 0  # 返回成功以便继续构建其他版本
    fi
    
    mkdir -p "${ARM_TEST_BUILD_DIR}"
    cd "${ARM_TEST_BUILD_DIR}"
    
    # 配置CMake参数，使用绝对路径指定编译器
    CMAKE_ARGS="-DCMAKE_C_COMPILER=${gcc_path} -DCMAKE_CXX_COMPILER=${gpp_path} \
                -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=ON"
    
    # 添加sysroot参数
    SYSROOT="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
    if [ -d "${SYSROOT}" ]; then
        CMAKE_ARGS="${CMAKE_ARGS} -DCMAKE_SYSROOT=${SYSROOT}"
        echo_info "使用SYSROOT: ${SYSROOT}"
    fi
    
    # 添加CMAKE_FIND_ROOT_PATH_MODE参数确保正确查找库文件
    CMAKE_ARGS="${CMAKE_ARGS} \
                -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
                -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
                -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY"
    
    echo_info "执行CMake配置: cmake ${CMAKE_ARGS} ${PROJECT_ROOT}/simu_test"
    eval cmake ${CMAKE_ARGS} "${PROJECT_ROOT}/simu_test"
    if [ $? -ne 0 ]; then
        echo_error "ARM测试版本配置失败！"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 1
    fi
    
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "ARM测试版本构建失败！"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 1
    fi
    
    echo_info "ARM测试版本构建完成！"
    # 恢复原始PATH环境变量
    export PATH="$original_path"
    return 0
}

# 构建Linux基础设施层测试
build_linux_infra_test() {
    echo_info "正在构建Linux基础设施层测试..."
    mkdir -p "${LINUX_INFRA_TEST_BUILD_DIR}"
    cd "${LINUX_INFRA_TEST_BUILD_DIR}"
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/infra_test"
    if [ $? -ne 0 ]; then
        echo_error "Linux基础设施层测试配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux基础设施层测试构建失败！"
        return 1
    fi
    echo_info "Linux基础设施层测试构建完成！"
    return 0
}

# 构建ARM基础设施层测试
build_arm_infra_test() {
    echo_info "正在构建ARM基础设施层测试..."
    
    # 保存原始PATH环境变量
    local original_path="$PATH"
    
    # 初始化ARM构建环境
    init_arm_env
    local env_status=$?
    
    # 检查ARM构建环境是否初始化成功
    if [ $env_status -ne 0 ]; then
        echo_error "ARM构建环境初始化失败，跳过ARM基础设施层测试构建。"
        return 0  # 返回成功以便继续构建其他版本
    fi
    
    # 检查ARM编译器是否存在
    local gcc_path
    gcc_path=$(check_compiler "${CROSS_COMPILE}gcc")
    local gcc_status=$?
    
    local gpp_path
    gpp_path=$(check_compiler "${CROSS_COMPILE}g++")
    local gpp_status=$?
    
    # 如果工具链不存在，无法进行ARM构建
    if [ $gcc_status -ne 0 ] || [ $gpp_status -ne 0 ]; then
        echo_error "ARM基础设施层测试构建需要${CROSS_COMPILE}工具链。"
        echo_error "跳过ARM基础设施层测试构建。"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 0  # 返回成功以便继续构建其他版本
    fi
    
    mkdir -p "${ARM_INFRA_TEST_BUILD_DIR}"
    cd "${ARM_INFRA_TEST_BUILD_DIR}"
    
    # 配置CMake参数，使用绝对路径指定编译器
    CMAKE_ARGS="-DCMAKE_C_COMPILER=${gcc_path} -DCMAKE_CXX_COMPILER=${gpp_path} \
                -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=ON"
    
    # 添加sysroot参数
    SYSROOT="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
    if [ -d "${SYSROOT}" ]; then
        CMAKE_ARGS="${CMAKE_ARGS} -DCMAKE_SYSROOT=${SYSROOT}"
        echo_info "使用SYSROOT: ${SYSROOT}"
    fi
    
    # 添加CMAKE_FIND_ROOT_PATH_MODE参数确保正确查找库文件
    CMAKE_ARGS="${CMAKE_ARGS} \
                -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
                -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
                -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY"
    
    echo_info "执行CMake配置: cmake ${CMAKE_ARGS} ${PROJECT_ROOT}/infra_test"
    eval cmake ${CMAKE_ARGS} "${PROJECT_ROOT}/infra_test"
    if [ $? -ne 0 ]; then
        echo_error "ARM基础设施层测试配置失败！"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 1
    fi
    
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "ARM基础设施层测试构建失败！"
        # 恢复原始PATH环境变量
        export PATH="$original_path"
        return 1
    fi
    
    echo_info "ARM基础设施层测试构建完成！"
    # 恢复原始PATH环境变量
    export PATH="$original_path"
    return 0
}

# 构建所有版本
build_all() {
    echo_info "正在构建所有版本..."
    build_linux_gui || return 1
    build_arm_gui || return 1
    build_linux_test || return 1
    build_arm_test || return 1
    build_linux_infra_test || return 1
    build_arm_infra_test || return 1
    echo_info "所有版本构建完成！"
    return 0
}

# 显示构建结果
display_results() {
    echo -e "\n${yellow}构建结果：${reset}"
    echo -e "${blue}可执行文件列表：${reset}"
    ls -la "${BIN_DIR}" | grep -v '\.\.' || echo_warn "无生成的可执行文件"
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
            --linux-gui)
                build_linux_gui && display_results
                shift
                ;;
            --arm-gui)
                build_arm_gui && display_results
                shift
                ;;
            --linux-test)
                build_linux_test && display_results
                shift
                ;;
            --arm-test)
                build_arm_test && display_results
                shift
                ;;
            --linux-infra-test)
                build_linux_infra_test && display_results
                shift
                ;;
            --arm-infra-test)
                build_arm_infra_test && display_results
                shift
                ;;
            --all)
                build_all && display_results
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