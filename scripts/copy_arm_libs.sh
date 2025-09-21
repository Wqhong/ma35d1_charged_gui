#!/bin/bash

# 拷贝ARM GUI可执行文件依赖的动态库到bin目录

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

# 查找Qt库的实际路径
find_qt_lib_path() {
    local lib_name=$1
    local lib_path=""
    
    # 先尝试精确匹配
    lib_path="$(find "${SDK_PATH}" -name "${lib_name}.so*" -type f | grep -v ".prl" | grep -v ".la" | head -n 1)"
    
    if [ -z "${lib_path}" ]; then
        # 如果没找到，尝试更宽松的匹配
        lib_path="$(find "${SDK_PATH}" -name "*${lib_name}*" -type f | grep "\.so" | grep -v ".prl" | grep -v ".la" | head -n 1)"
    fi
    
    echo "${lib_path}"
}

# 设置项目根目录
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
BIN_DIR="${PROJECT_ROOT}/bin"
DLIB_DIR="${BIN_DIR}/dlib"

# 设置ARM工具链和库路径
# 这些路径应该根据实际的ARM开发环境进行调整
SDK_PATH="${SDK_PATH:-/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot}"
SYSROOT="${SYSROOT:-${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot}"
QT_LIB_DIR_ARM="${QT_LIB_DIR_ARM:-${SYSROOT}/usr/lib}"
SYSTEM_LIB_DIR="${SYSTEM_LIB_DIR:-${SYSROOT}/lib}"

# 定义需要拷贝的Qt5库
tqt_libs=("libQt5Widgets" "libQt5Gui" "libQt5Core" 
          "libQt5Network" "libQt5DBus" "libQt5Xml" 
          "libQt5PrintSupport" "libQt5Sql" "libQt5Concurrent" 
          "libQt5OpenGL")

# 定义需要拷贝的系统库
system_libs=("libstdc++" "libgcc_s" "libc" "libm" "libpthread")

# 检查bin目录是否存在
if [ ! -d "${BIN_DIR}" ]; then
    echo_info "创建bin目录: ${BIN_DIR}"
    mkdir -p "${BIN_DIR}"
fi

# 检查dlib目录是否存在，不存在则创建
if [ ! -d "${DLIB_DIR}" ]; then
    echo_info "创建dlib目录: ${DLIB_DIR}"
    mkdir -p "${DLIB_DIR}"
fi

# 检查ARM工具链路径是否存在
if [ ! -d "${SDK_PATH}" ]; then
    echo_warn "ARM工具链路径不存在: ${SDK_PATH}"
    echo_warn "请在运行脚本前设置环境变量SDK_PATH指向正确的工具链路径"
    echo_warn "例如: export SDK_PATH=/path/to/your/arm-toolchain"
    exit 1
fi

# 检查Qt库路径是否存在
if [ ! -d "${QT_LIB_DIR_ARM}" ]; then
    echo_warn "Qt库路径不存在: ${QT_LIB_DIR_ARM}"
    echo_warn "将尝试使用系统默认的Qt库路径"
    QT_LIB_DIR_ARM="${SYSROOT}/usr/lib/aarch64-linux-gnu"
    if [ ! -d "${QT_LIB_DIR_ARM}" ]; then
        echo_error "未找到Qt库路径，无法继续执行"
        exit 1
    fi
fi

# 检查系统库路径是否存在
if [ ! -d "${SYSTEM_LIB_DIR}" ]; then
    echo_warn "系统库路径不存在: ${SYSTEM_LIB_DIR}"
    echo_warn "将尝试使用系统默认的库路径"
    SYSTEM_LIB_DIR="${SYSROOT}/lib/aarch64-linux-gnu"
    if [ ! -d "${SYSTEM_LIB_DIR}" ]; then
        echo_error "未找到系统库路径，无法继续执行"
        exit 1
    fi
fi

# 拷贝Qt库
echo_info "开始拷贝Qt库到${DLIB_DIR}..."
for lib in "${tqt_libs[@]}"; do
    # 查找实际的库文件
    lib_path="$(find_qt_lib_path "${lib}")"
    if [ -n "${lib_path}" ]; then
        # 拷贝库文件到dlib目录
        echo_info "拷贝: ${lib_path} -> ${DLIB_DIR}/"
        cp "${lib_path}" "${DLIB_DIR}/"
        
        # 创建符号链接（如果库文件有版本号后缀）
        lib_name="$(basename "${lib_path}")"
        if [[ "${lib_name}" != "${lib}.so" ]]; then
            echo_info "创建符号链接: ${lib}.so -> ${lib_name}"
            cd "${DLIB_DIR}" && ln -sf "${lib_name}" "${lib}.so" && cd -
        fi
    else
        echo_warn "未找到库: ${lib}"
    fi
done

# 拷贝系统库
echo_info "开始拷贝系统库到${BIN_DIR}..."
for lib in "${system_libs[@]}"; do
    # 查找实际的库文件（可能有版本号后缀）
    lib_path="$(find "${SYSTEM_LIB_DIR}" -name "${lib}*.so*" -type f | head -n 1)"
    if [ -n "${lib_path}" ]; then
        # 拷贝库文件到dlib目录
        echo_info "拷贝: ${lib_path} -> ${DLIB_DIR}/"
        cp "${lib_path}" "${DLIB_DIR}/"
        
        # 创建符号链接（如果库文件有版本号后缀）
        lib_name="$(basename "${lib_path}")"
        if [[ "${lib_name}" != "${lib}.so" ]]; then
            echo_info "创建符号链接: ${lib}.so -> ${lib_name}"
            cd "${DLIB_DIR}" && ln -sf "${lib_name}" "${lib}.so" && cd -
        fi
    else
        echo_warn "未找到库: ${lib}"
    fi
done

# 拷贝完成
echo_info ""
echo_info "${GREEN}依赖库拷贝完成！${NC}"
echo_info "所有ARM GUI依赖库已拷贝到${DLIB_DIR}目录"
echo_info ""
echo_info "提示：如果应用程序仍然无法运行，可能需要以下步骤："
echo_info "1. 确保SDK_PATH指向正确的ARM工具链路径"
echo_info "2. 检查应用程序是否有其他未包含的依赖库"
echo_info "3. 在目标ARM设备上，您可能需要设置LD_LIBRARY_PATH环境变量："
echo_info "   export LD_LIBRARY_PATH=/path/to/bin/dlib:${LD_LIBRARY_PATH}"