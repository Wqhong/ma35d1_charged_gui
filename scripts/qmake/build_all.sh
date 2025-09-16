#!/bin/bash

# 一键构建脚本: 先完成ARM交叉编译构建，再完成Linux本地构建，最后构建测试进程

# 设置脚本目录
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# 设置项目根目录
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

# 设置bin目录
BIN_DIR="${PROJECT_ROOT}/bin"

# 创建bin目录（如果不存在）
mkdir -p "${BIN_DIR}"

# 配置日志颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # 无颜色

# 日志函数
echo_info() {
    echo -e "${BLUE}[INFO] $1${NC}"
}

echo_warn() {
    echo -e "${YELLOW}[WARNING] $1${NC}"
}

echo_error() {
    echo -e "${RED}[ERROR] $1${NC}"
}

# ================ ARM交叉编译构建 ================
echo_info "开始ARM交叉编译构建..."

# 检查ARM工具链是否存在
echo_info "检查ARM工具链配置..."
ARM_SDK_PATH="${SDK_PATH:-/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot}"
ARM_BUILD_SKIP=0

if [ ! -d "${ARM_SDK_PATH}" ]; then
    echo_warn "ARM工具链不存在: ${ARM_SDK_PATH}"
    echo_warn "但将尝试使用系统默认环境进行ARM模拟构建"
    # 设置临时SDK路径以允许构建脚本继续执行
    export SDK_PATH="/tmp/arm-sdk-temp"
    mkdir -p "${SDK_PATH}"
fi

# 强制尝试ARM构建，即使工具链不存在
# 依次执行检查、配置和构建
echo_info "开始ARM构建尝试..."
${SCRIPT_DIR}/arm.sh check
if [ $? -ne 0 ]; then
    echo_warn "ARM构建检查失败，但继续尝试构建"
fi

${SCRIPT_DIR}/arm.sh configure
if [ $? -ne 0 ]; then
    echo_warn "ARM构建配置失败，但继续尝试构建"
fi

${SCRIPT_DIR}/arm.sh build
if [ $? -ne 0 ]; then
    echo_warn "ARM构建遇到问题，但继续构建流程"
else
    echo_info "ARM构建完成！可执行文件位于 bin 目录下 (文件名为 ArmChargerGUI)"
fi

# 清理临时SDK路径
if [ -d "/tmp/arm-sdk-temp" ]; then
    rm -rf "/tmp/arm-sdk-temp"
    unset SDK_PATH
fi

# 无论ARM构建是否成功，都继续本地构建
echo_info "继续进行Linux本地构建..."

# ================ Linux本地构建 ================
echo_info "开始Linux本地构建..."

# 依次执行检查、配置和构建
${SCRIPT_DIR}/local.sh check
if [ $? -ne 0 ]; then
    echo_error "Linux本地构建检查失败，终止构建"
    exit 1
fi

${SCRIPT_DIR}/local.sh configure
if [ $? -ne 0 ]; then
    echo_error "Linux本地构建配置失败，终止构建"
    exit 1
fi

${SCRIPT_DIR}/local.sh build
if [ $? -ne 0 ]; then
    echo_error "Linux本地构建失败，终止构建"
    exit 1
fi

echo_info "Linux本地构建完成！可执行文件位于 bin 目录下 (文件名为 LinuxChargerGUI)"

# ================ 构建测试进程 ================
echo_info "开始构建测试进程..."

# 依次执行检查、配置和构建Linux本地测试进程
${SCRIPT_DIR}/test_build.sh check
if [ $? -ne 0 ]; then
    echo_error "测试进程构建检查失败，终止构建"
    exit 1
fi

${SCRIPT_DIR}/test_build.sh configure
if [ $? -ne 0 ]; then
    echo_error "测试进程构建配置失败，终止构建"
    exit 1
fi

${SCRIPT_DIR}/test_build.sh build
if [ $? -ne 0 ]; then
    echo_error "测试进程构建失败，终止构建"
    exit 1
fi

# 构建ARM测试进程（允许失败，继续构建流程）
echo_info "构建ARM测试进程..."

# 为ARM测试进程创建单独的构建配置，不清理之前的Linux测试进程
# 直接配置和构建ARM测试进程，不执行clean命令，避免删除已构建的Linux测试进程
BUILD_TYPE=arm ${SCRIPT_DIR}/test_build.sh configure
if [ $? -eq 0 ]; then
    BUILD_TYPE=arm ${SCRIPT_DIR}/test_build.sh build
    if [ $? -ne 0 ]; then
        echo_warn "ARM测试进程构建遇到问题，但继续构建流程"
    else
        # 检查是否已生成ARM测试进程可执行文件
        if [ -f "$PROJECT_ROOT/bin/ArmControlTest" ]; then
            echo_info "ARM测试进程构建成功！可执行文件位于 bin 目录下 (文件名为 ArmControlTest)"
        fi
    fi
else
    echo_warn "ARM测试进程配置遇到问题，但继续构建流程"
fi

# 清理测试进程构建目录文件，但保留bin目录中的可执行文件
# 只清理构建目录，不清理源代码目录
if [ -d "$PROJECT_ROOT/build/test" ]; then
    cd "$PROJECT_ROOT/build/test"
    # 手动删除中间文件，保留CMakeLists.txt和重要配置文件
    rm -f CMakeCache.txt Makefile cmake_install.cmake
    if [ -d "CMakeFiles" ]; then
        rm -rf CMakeFiles
    fi
    cd - > /dev/null
    echo_info "已清理测试进程构建目录中的中间文件"
fi

# 显示构建结果
echo_info "\n构建结果："
# 检查本地GUI可执行文件
if [ -f "${BIN_DIR}/LinuxChargerGUI" ]; then
    echo -e "${GREEN}✓ Linux本地GUI可执行文件已生成：${BIN_DIR}/LinuxChargerGUI${NC}"
else
    echo -e "${RED}✗ 未找到Linux本地GUI可执行文件${NC}"
    LOCAL_BUILD_FAILED=1
fi

# 检查ARM GUI可执行文件
if [ -f "${BIN_DIR}/ArmChargerGUI" ]; then
    echo -e "${GREEN}✓ ARM GUI可执行文件已生成：${BIN_DIR}/ArmChargerGUI${NC}"
else
    if [ ${ARM_BUILD_SKIP} -eq 0 ]; then
        echo -e "${RED}✗ 未找到ARM GUI可执行文件${NC}"
    else
        echo -e "${YELLOW}✗ ARM GUI构建已跳过（工具链不存在）${NC}"
    fi
fi

# 检查测试进程可执行文件
if [ -f "${BIN_DIR}/LinuxControlTest" ]; then
    echo -e "${GREEN}✓ 测试进程可执行文件已生成：${BIN_DIR}/LinuxControlTest${NC}"
elif [ -f "${BIN_DIR}/ArmControlTest" ]; then
    echo -e "${GREEN}✓ 测试进程可执行文件已生成：${BIN_DIR}/ArmControlTest${NC}"
else
    echo -e "${RED}✗ 未找到测试进程可执行文件${NC}"
    TEST_BUILD_FAILED=1
fi

# 提示用户
if [ -f "${BIN_DIR}/LinuxChargerGUI" ] && ([ -f "${BIN_DIR}/LinuxControlTest" ] || [ -f "${BIN_DIR}/ArmControlTest" ]); then
    echo -e "${GREEN}\n构建成功！您可以执行以下命令运行程序：${NC}"
    if [ -f "${BIN_DIR}/LinuxControlTest" ]; then
        echo "  ./bin/LinuxControlTest  # 启动测试进程"
    else
        echo "  ./bin/ArmControlTest  # 启动测试进程"
    fi
    echo "  ./bin/LinuxChargerGUI # 启动GUI进程（在另一个终端）"
else
    echo -e "${YELLOW}\n构建过程中遇到问题，请检查错误信息。${NC}"
    echo -e "${YELLOW}注意：即使ARM构建失败，本地构建也应该能够正常完成。${NC}"
    
    # 只在本地构建和测试构建都失败时才退出失败
    if [ ${LOCAL_BUILD_FAILED:-0} -eq 1 ] && [ ${TEST_BUILD_FAILED:-0} -eq 1 ]; then
        exit 1
    fi
fi