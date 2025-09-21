#!/bin/bash

# 直接拷贝ARM GUI可执行文件依赖的动态库到bin目录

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
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
BIN_DIR="${PROJECT_ROOT}/bin"
DLIB_DIR="${BIN_DIR}/dlib"

# 设置ARM工具链和库路径
SDK_PATH="${SDK_PATH:-/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot}"
SYSROOT="${SYSROOT:-${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot}"

# 直接指定Qt库路径（基于find命令的结果）
QT_LIB_PATH="${SYSROOT}/usr/lib"

# 直接指定系统库路径
SYSTEM_LIB_PATH="${SYSROOT}/lib"

# 定义需要拷贝的Qt5库
QT_LIBS=("libQt5Widgets.so.5.12.8" "libQt5Gui.so.5.12.8" "libQt5Core.so.5.12.8"
         "libQt5Network.so.5.12.8" "libQt5DBus.so.5.12.8" "libQt5Xml.so.5.12.8"
         "libQt5PrintSupport.so.5.12.8" "libQt5Sql.so.5.12.8" "libQt5Concurrent.so.5.12.8"
         "libQt5OpenGL.so.5.12.8")

# 定义需要拷贝的系统库
SYSTEM_LIBS=("libgcc_s.so" "libc-2.32.so" "libm-2.32.so" "libpthread-2.32.so" "libstdc++.so.6.0.28")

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
    echo_error "ARM工具链路径不存在: ${SDK_PATH}"
    echo_error "请在运行脚本前设置环境变量SDK_PATH指向正确的工具链路径"
    echo_error "例如: export SDK_PATH=/path/to/your/arm-toolchain"
    exit 1
fi

# 检查Qt库路径是否存在
if [ ! -d "${QT_LIB_PATH}" ]; then
    echo_error "Qt库路径不存在: ${QT_LIB_PATH}"
    exit 1
fi

# 检查系统库路径是否存在
if [ ! -d "${SYSTEM_LIB_PATH}" ]; then
    echo_error "系统库路径不存在: ${SYSTEM_LIB_PATH}"
    exit 1
fi

# 拷贝Qt库
echo_info "开始拷贝Qt库到${DLIB_DIR}..."
for lib in "${QT_LIBS[@]}"; do
    lib_path="${QT_LIB_PATH}/${lib}"
    if [ -f "${lib_path}" ]; then
        # 拷贝库文件到dlib目录
        echo_info "拷贝: ${lib_path} -> ${DLIB_DIR}/"
        cp "${lib_path}" "${DLIB_DIR}/"

        # 直接拷贝实际文件作为基础名称
        base_name="$(echo "${lib}" | sed 's/\.so\.[0-9\.]*$/.so/')"
        if [ -f "${DLIB_DIR}/${lib}" ]; then
            echo_info "拷贝: ${lib} -> ${base_name}（实际文件拷贝）"
            cp "${DLIB_DIR}/${lib}" "${DLIB_DIR}/${base_name}"
        fi

        # 直接拷贝实际文件作为主要版本号
        major_version="$(echo "${lib}" | sed 's/\.so\.\([0-9]\)\.[0-9\.]*$/.so.\1/')"
        if [ -f "${DLIB_DIR}/${lib}" ] && [ "${major_version}" != "${base_name}" ]; then
            echo_info "拷贝: ${lib} -> ${major_version}（实际文件拷贝）"
            cp "${DLIB_DIR}/${lib}" "${DLIB_DIR}/${major_version}"
        fi
    else
        echo_warn "未找到库: ${lib}"
    fi
done

# 拷贝系统库
echo_info "开始拷贝系统库到${BIN_DIR}..."
for lib in "${SYSTEM_LIBS[@]}"; do
    # 查找实际的库文件
    lib_path="$(find "${SYSTEM_LIB_PATH}" -name "${lib}" -type f | head -n 1)"
    if [ -z "${lib_path}" ]; then
        lib_path="$(find "${SYSROOT}" -name "${lib}" -type f | head -n 1)"
    fi

    if [ -n "${lib_path}" ]; then
        # 拷贝库文件到dlib目录
        echo_info "拷贝: ${lib_path} -> ${DLIB_DIR}/"
        cp "${lib_path}" "${DLIB_DIR}/"

        # 直接拷贝实际文件作为基础名称（如果库文件有版本号后缀）
        lib_name="$(basename "${lib_path}")"
        base_name="$(echo "${lib_name}" | sed 's/\.so\.[0-9\.-]*$/.so/')"
        if [ -f "${DLIB_DIR}/${lib_name}" ]; then
            echo_info "拷贝: ${lib_name} -> ${base_name}（实际文件拷贝）"
            cp "${DLIB_DIR}/${lib_name}" "${DLIB_DIR}/${base_name}"
        fi
    else
        echo_warn "未找到库: ${lib}"
    fi
done

# 最终检查
if [ -n "$(ls -A "${BIN_DIR}"/*.so* 2>/dev/null)" ]; then
    echo_info ""
    echo_info "${GREEN}依赖库拷贝完成！${NC}"
    echo_info "已成功拷贝以下库到${DLIB_DIR}目录："
    ls -l "${DLIB_DIR}"/*.so* 2>/dev/null | awk '{print "- " $9}' | head -n 10
    echo_info "...（显示前10个文件）"
    echo_info ""
    echo_info "提示：在目标ARM设备上，您可能需要设置LD_LIBRARY_PATH环境变量："
    echo_info "   export LD_LIBRARY_PATH=/path/to/bin/dlib:${LD_LIBRARY_PATH}"
else
    echo_error "没有成功拷贝任何库文件，请检查路径配置和权限"
    exit 1
fi