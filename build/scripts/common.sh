#!/bin/bash

# 公共配置和函数 - 被本地构建和ARM构建脚本包含

# 配置日志颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # 无颜色

# 检查构建类型 (由调用脚本设置)
# 如果是通过build_arm.sh调用的，应该已经设置了BUILD_TYPE
if [ -z "${BUILD_TYPE}" ]; then
    # 尝试从脚本名称推断构建类型
    SCRIPT_NAME=$(basename "$0")
    if [[ "${SCRIPT_NAME}" == *"arm"* ]]; then
        echo -e "${BLUE}信息: 从脚本名称推断为ARM构建${NC}"
        BUILD_TYPE="arm"
    else
        echo -e "${YELLOW}警告: 未设置BUILD_TYPE，默认使用本地构建配置${NC}"
        BUILD_TYPE="local"
    fi
fi

# 根据构建类型设置默认参数
if [ "${BUILD_TYPE}" = "arm" ]; then
    # ARM构建配置
    # 工具链配置 - 可根据需要修改
    : ${SDK_PATH:="/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot"}
    : ${SYSROOT:="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"}
    : ${CROSS_COMPILE:="aarch64-linux-gnu-"}
    QT_LIB_DIR_ARM="${SYSROOT}/usr/lib"
    QT_INCLUDE_DIR_ARM="${SYSROOT}/usr/include/qt5"

    # 提示: 如果您的交叉编译工具链安装在不同路径，您可以:
    # 1. 修改上面的默认值
    # 2. 或者在运行脚本前设置环境变量，例如:
    #    export SDK_PATH=/path/to/your/arm-toolchain
    #    export CROSS_COMPILE=aarch64-linux-gnu-
else
    # 本地构建配置
    SDK_PATH=""
    SYSROOT=""
    CROSS_COMPILE=""
    QT_LIB_DIR_ARM=""
    QT_INCLUDE_DIR_ARM=""
fi

# 本地Qt配置 - 手动设置路径
LOCAL_QT_PATH="/opt/Qt5.12.8/5.12.8/gcc_64"

# 显示帮助信息
show_help() {
    echo -e "${BLUE} usage: $0 [COMMAND]${NC}"
    echo ""
    echo -e "${BLUE} 命令:${NC}"
    echo -e "   ${GREEN}check${NC}       检查工具链状态"
    echo -e "   ${GREEN}build${NC}       执行构建"
    echo -e "   ${GREEN}clean${NC}       清理构建目录"
    echo -e "   ${GREEN}help${NC}        显示此帮助信息"
    echo ""
}

# 通用工具链检查函数
check_common_tools() {
    local build_type=$1
    echo -e "${BLUE}\n===== ${build_type}构建工具链检查 =====${NC}"
}

# 清理构建目录
clean_build() {
    local build_type=$1
    echo -e "${BLUE}清理${build_type}构建目录...${NC}"
    BUILD_DIR="build/${build_type}"
    if [ -d "${BUILD_DIR}" ]; then
        rm -rf ${BUILD_DIR}/*
        echo -e "${GREEN}已清理 ${BUILD_DIR}${NC}"
    else
        echo -e "${YELLOW}警告: 构建目录 ${BUILD_DIR} 不存在${NC}"
    fi
}

# 检查Qt路径
check_qt_path() {
    if [ -d "${LOCAL_QT_PATH}/bin" ]; then
        echo -e "${GREEN}使用指定的Qt路径: ${LOCAL_QT_PATH}${NC}"
        # 打印调试信息
        echo -e "${BLUE}调试: Qt bin路径: ${LOCAL_QT_PATH}/bin${NC}"
        echo -e "${BLUE}调试: 检查qmake是否存在于Qt bin路径:${NC}"
        if [ -f "${LOCAL_QT_PATH}/bin/qmake" ]; then
            echo -e "${GREEN}调试: qmake已找到: ${LOCAL_QT_PATH}/bin/qmake${NC}"
            return 0
        else
            echo -e "${RED}调试: qmake不存在于 ${LOCAL_QT_PATH}/bin${NC}"
            return 1
        fi
    else
        echo -e "${RED}错误: 指定的Qt路径不存在: ${LOCAL_QT_PATH}/bin${NC}"
        echo -e "${YELLOW}提示: 请检查/opt目录下的Qt实际安装路径，并修改脚本中的LOCAL_QT_PATH${NC}"
        # 尝试列出/opt目录内容（如果有权限）
        if [ -d /opt ] && [ -x /bin/ls ]; then
            echo -e "${BLUE}/opt目录内容:${NC}"
            ls -la /opt 2>/dev/null || echo -e "${YELLOW}无法列出/opt目录内容，权限不足${NC}"
        fi
        return 1
    fi
}