#!/bin/bash

# EventBus单元测试构建脚本（重构版）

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
LINUX_EVENTBUS_TEST_BUILD_DIR="${BUILD_DIR}/linux_eventbus_test"

# 日志目录和文件
LOG_DIR="${PROJECT_ROOT}/logs/tests"
LOG_FILE="${LOG_DIR}/eventbus_test.log"

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
    echo "[INFO] $1" >> "${LOG_FILE}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
    echo "[ERROR] $1" >> "${LOG_FILE}"
}

echo_success() {
    echo -e "${green}[SUCCESS] $1${reset}"
    echo "[SUCCESS] $1" >> "${LOG_FILE}"
}

# 清理构建目录
clean_build() {
    rm -rf "${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
    echo_info "清理构建目录完成"
}

# 检查必要的依赖
check_dependencies() {
    # 检查Qt是否安装
    if ! command -v qmake &> /dev/null; then
        echo_error "未找到qmake，请确保Qt已正确安装"
        return 1
    fi
    
    # 检查CMake是否安装
    if ! command -v cmake &> /dev/null; then
        echo_error "未找到cmake，请确保CMake已正确安装"
        return 1
    fi
    
    # 检查测试目录是否存在
    if [ ! -d "${PROJECT_ROOT}/test_case/eventbus" ]; then
        echo_error "测试目录不存在: ${PROJECT_ROOT}/test_case/eventbus"
        return 1
    fi
    
    return 0
}

# 构建Linux版本的EventBus测试
build_linux_eventbus_test() {
    # 确保日志目录存在
    mkdir -p "${LOG_DIR}"
    touch "${LOG_FILE}"
    echo "========= EventBus测试构建日志 - $(date) =========" > "${LOG_FILE}"
    
    # 检查依赖
    if ! check_dependencies; then
        return 1
    fi
    
    echo_info "开始构建Linux版本的EventBus测试"
    
    mkdir -p "${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    cd "${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    
    # 获取Qt配置信息
    QT_INCLUDE=$(qmake -query QT_INSTALL_HEADERS)
    QT_LIB=$(qmake -query QT_INSTALL_LIBS)
    echo_info "使用Qt包含路径: ${QT_INCLUDE}"
    echo_info "使用Qt库路径: ${QT_LIB}"
    
    # 添加Qt环境变量到CMake
    export CMAKE_PREFIX_PATH="${QT_LIB}/cmake:${CMAKE_PREFIX_PATH}"
    
    # 运行CMake配置
    echo_info "正在配置CMake..."
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF "${PROJECT_ROOT}/test_case/eventbus" 2>&1 | tee -a "${LOG_FILE}"
    if [ $? -ne 0 ]; then
        echo_error "Linux EventBus测试配置失败！"
        echo_error "详细信息请查看日志: ${LOG_FILE}"
        return 1
    fi
    
    # 构建测试
    echo_info "正在构建测试..."
    cmake --build . -j$(nproc) 2>&1 | tee -a "${LOG_FILE}"
    if [ $? -ne 0 ]; then
        echo_error "Linux EventBus测试构建失败！"
        echo_error "详细信息请查看日志: ${LOG_FILE}"
        return 1
    fi
    
    echo_success "Linux EventBus测试构建成功！"
    echo_success "测试可执行文件位于: ${LINUX_EVENTBUS_TEST_BUILD_DIR}"
    
    # 运行测试
    echo_info "正在运行测试..."
    echo "\n========= 测试结果 =========" >> "${LOG_FILE}"
    
    # 运行event_bus_test
    echo "\n----- EventBus测试结果 -----" >> "${LOG_FILE}"
    ${PROJECT_ROOT}/bin/event_bus_test 2>&1 | tee -a "${LOG_FILE}"
    EVENT_BUS_RESULT=$?
    
    # 运行event_pool_test
    echo "\n----- EventPool测试结果 -----" >> "${LOG_FILE}"
    ${PROJECT_ROOT}/bin/event_pool_test 2>&1 | tee -a "${LOG_FILE}"
    EVENT_POOL_RESULT=$?
    
    # 综合测试结果
    if [ ${EVENT_BUS_RESULT} -eq 0 ] && [ ${EVENT_POOL_RESULT} -eq 0 ]; then
        echo_success "所有测试通过！"
        TEST_RESULT=0
    else
        echo_error "测试失败！"
        TEST_RESULT=1
    fi
    
    echo_info "测试日志已保存至: ${LOG_FILE}"
    return ${TEST_RESULT}
}

# 显示帮助信息
show_help() {
    echo -e "\n${blue}EventBus单元测试构建脚本${reset}"
    echo -e "使用方法: $0 [选项]\n"
    echo -e "选项:\n"
    echo -e "  --linux      构建并运行Linux版本的EventBus测试"
    echo -e "  --clean      清理构建目录"
    echo -e "  --help       显示此帮助信息\n"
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
                if ! build_linux_eventbus_test; then
                    exit 1
                fi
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