#!/bin/bash

# 公共配置和函数 - 被本地构建和ARM构建脚本包含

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

# 设置项目根目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"

# 设置项目名称
PROJECT_NAME="ArmChargerGUI"

# 本地Qt配置 - 尝试自动检测或使用默认路径
LOCAL_QT_PATH=""
if command -v qmake >/dev/null 2>&1; then
    # 找到系统中的qmake
    QMAKE_PATH="$(command -v qmake)"
    echo_info "已找到qmake: ${QMAKE_PATH}"
    LOCAL_QT_PATH=""
else
    # 默认Qt路径，如果自动检测失败
    echo_warn "未找到qmake命令，使用系统默认Qt环境"
    LOCAL_QT_PATH=""
fi

# 本地构建配置
BUILD_DIR_LOCAL="${PROJECT_ROOT}/build/local"
QT_PATH_LOCAL="${LOCAL_QT_PATH}"

# ARM构建配置
BUILD_DIR_ARM="${PROJECT_ROOT}/build/arm"
QT_PATH_ARM="${QT_INCLUDE_DIR_ARM}"

# 设置环境变量
set_env() {
    echo_info "设置构建环境变量..."
    
    # 检查系统中是否有qmake命令
    if command -v qmake >/dev/null 2>&1; then
        echo_info "使用系统默认的Qt环境"
    else
        echo_warn "未找到qmake命令，请确保已安装Qt开发环境"
    fi
} 

# 清理构建目录
clean_build_dir() {
    local build_dir=$1
    echo_info "清理构建目录: ${build_dir}"
    
    if [ -d "${build_dir}" ]; then
        rm -rf "${build_dir}"/*
        echo_info "已清理构建目录: ${build_dir}"
    else
        # 创建构建目录
        mkdir -p "${build_dir}"
        echo_info "已创建构建目录: ${build_dir}"
    fi
} 

# 运行qmake配置
run_qmake() {
    local build_type=$1
    local build_dir=$2
    local qt_path=$3
    local extra_args=$4
    
    echo_info "在目录 ${build_dir} 中运行qmake配置..."
    
    # 确保构建目录存在
    mkdir -p "${build_dir}"
    
    # 切换到构建目录
    cd "${build_dir}" || {
        echo_error "无法切换到构建目录: ${build_dir}"
        return 1
    }
    
    # 直接使用系统中的qmake命令
    qmake_cmd="qmake"
    
    # 不传递Qt路径参数，让qmake使用系统默认设置
    echo_info "执行: ${qmake_cmd} ${PROJECT_ROOT}/${PROJECT_NAME}.pro ${extra_args}"
    ${qmake_cmd} "${PROJECT_ROOT}/${PROJECT_NAME}.pro" ${extra_args} || {
        echo_error "qmake执行失败"
        return 1
    }
    
    # 切换回原目录
    cd - >/dev/null
    
    echo_info "qmake配置完成"
    return 0
} 

# 检查工具是否存在
check_tool() {
    local tool_name=$1
    if command -v ${tool_name} >/dev/null 2>&1; then
        echo_info "已找到工具: ${tool_name}"
        return 0
    else
        echo_error "未找到工具: ${tool_name}"
        return 1
    fi
}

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
    
    # 检查SDK路径是否存在
    if [ ! -d "${SDK_PATH}" ]; then
        echo_warn "ARM工具链默认路径不存在: ${SDK_PATH}"
        echo_warn "请在运行脚本前设置环境变量SDK_PATH指向正确的工具链路径"
        # 设置为临时路径以避免后续命令失败
        SDK_PATH="/tmp/arm-sdk-temp"
    fi
    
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

# 本地Qt配置 - 尝试自动检测或使用默认路径
if command -v qmake >/dev/null 2>&1; then
    # 找到系统中的qmake，提取Qt路径
    QMAKE_PATH="$(command -v qmake)"
    LOCAL_QT_PATH="$(dirname "$(dirname "${QMAKE_PATH}")")"
    echo_info "自动检测到Qt路径: ${LOCAL_QT_PATH}"
else
    # 默认Qt路径，如果自动检测失败
    LOCAL_QT_PATH="/usr"  # 使用系统默认Qt路径
    echo_warn "未找到qmake命令，使用默认Qt路径: ${LOCAL_QT_PATH}"
fi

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
    BUILD_DIR="${PROJECT_ROOT}/build/${build_type}"
    if [ -d "${BUILD_DIR}" ]; then
        rm -rf ${BUILD_DIR}/*
        echo -e "${GREEN}已清理 ${BUILD_DIR}${NC}"
    else
        echo -e "${YELLOW}警告: 构建目录 ${BUILD_DIR} 不存在${NC}"
    fi
}

# 验证基本环境
verify_environment() {
    echo_info "验证基本环境..."
    
    # 检查是否在项目根目录
    if [ ! -f "${PROJECT_ROOT}/ArmChargerGUI.pro" ]; then
        echo_error "请在项目根目录执行此脚本"
        return 1
    fi
    
    # 检查是否有执行权限
    if [ ! -x "$0" ]; then
        echo_warn "脚本缺少执行权限，尝试添加..."
        chmod +x "$0"
    fi
    
    echo_info "环境验证通过"
    return 0
}

# 检查Qt环境
check_qt() {
    local qt_path=$1
    
    # 如果未提供Qt路径，尝试使用默认路径
    if [ -z "${qt_path}" ]; then
        if [ "${BUILD_TYPE}" = "arm" ]; then
            qt_path="${QT_INCLUDE_DIR_ARM}"
        else
            qt_path="${LOCAL_QT_PATH}"
        fi
    fi
    
    # 检查Qt路径是否存在
    if [ ! -d "${qt_path}" ]; then
        echo_error "Qt路径不存在: ${qt_path}"
        return 1
    fi
    
    # 检查qmake是否存在
    local qmake_path=""
    if [ -f "${qt_path}/bin/qmake" ]; then
        qmake_path="${qt_path}/bin/qmake"
    elif [ "${BUILD_TYPE}" = "arm" ] && [ -f "${SYSROOT}/usr/bin/qmake" ]; then
        qmake_path="${SYSROOT}/usr/bin/qmake"
    elif command -v qmake >/dev/null 2>&1; then
        qmake_path="$(command -v qmake)"
    fi
    
    if [ -z "${qmake_path}" ]; then
        echo_error "未找到qmake工具"
        return 1
    fi
    
    echo_info "找到Qt环境: ${qt_path}"
    echo_info "找到qmake: ${qmake_path}"
    return 0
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

# 运行make构建
run_make() {
    local build_dir=$1
    local make_args=$2  # 可选的make参数
    
    echo_info "在目录 ${build_dir} 中执行make构建..."
    
    # 确保构建目录存在
    if [ ! -d "${build_dir}" ]; then
        echo_error "构建目录不存在: ${build_dir}"
        return 1
    fi
    
    # 切换到构建目录
    cd "${build_dir}" || {
        echo_error "无法切换到构建目录: ${build_dir}"
        return 1
    }
    
    # 执行make
    make ${make_args} || {
        echo_error "make执行失败"
        return 1
    }
    
    # 切换回原目录
    cd - >/dev/null
    
    echo_info "make构建完成"
    return 0
}

# 复制可执行文件到bin目录
copy_binaries() {
    local build_dir=$1
    local target_name=$2
    
    echo_info "复制可执行文件..."
    
    # 设置bin目录路径
    BIN_DIR="${PROJECT_ROOT}/bin"
    
    # 确保bin目录存在
    if [ ! -d "${BIN_DIR}" ]; then
        mkdir -p "${BIN_DIR}" || {
            echo_error "创建bin目录失败: ${BIN_DIR}"
            return 1
        }
    fi
    
    # 检查bin目录中是否已经存在可执行文件（根据.pro文件的配置，可执行文件可能直接生成在这里）
    local binary_path="${BIN_DIR}/${target_name}"
    if [ -f "${binary_path}" ]; then
        echo_info "可执行文件已存在于bin目录中: ${binary_path}"
        echo_info "检查文件是否是最新生成的..."
        
        # 获取文件的修改时间（10分钟内的文件认为是最新的）
        local file_age=$(find "${binary_path}" -mmin -10 2>/dev/null)
        if [ -n "${file_age}" ]; then
            echo_info "可执行文件是最新生成的，无需复制"
            return 0
        else
            echo_warn "可执行文件存在但可能不是最新的，将检查构建目录..."
        fi
    fi
    
    # 如果bin目录中没有或不是最新的，在构建目录中查找可执行文件
    local build_binary_path="${build_dir}/${target_name}"
    if [ ! -f "${build_binary_path}" ]; then
        # 尝试在debug目录中查找
        build_binary_path="${build_dir}/debug/${target_name}"
        if [ ! -f "${build_binary_path}" ]; then
            # 尝试在release目录中查找
            build_binary_path="${build_dir}/release/${target_name}"
            if [ ! -f "${build_binary_path}" ]; then
                # 如果都找不到，但bin目录中有文件，假设它是可用的
                if [ -f "${binary_path}" ]; then
                    echo_warn "构建目录中未找到可执行文件，但bin目录中存在，将使用现有文件"
                    return 0
                else
                    echo_error "未找到可执行文件: ${target_name}"
                    echo_error "请检查构建是否成功"
                    return 1
                fi
            fi
        fi
    fi
    
    # 复制可执行文件
    cp -f "${build_binary_path}" "${BIN_DIR}/" || {
        echo_error "复制可执行文件失败: ${build_binary_path} -> ${BIN_DIR}/"
        return 1
    }
    
    echo_info "已将可执行文件复制到: ${BIN_DIR}/${target_name}"
    return 0
}