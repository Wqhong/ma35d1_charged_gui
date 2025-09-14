#!/bin/bash

# 包含公共配置和函数
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
. "${SCRIPT_DIR}/common.sh"

# ARM构建特定配置
BUILD_TYPE="ARM"
TARGET_NAME="${PROJECT_NAME}_ARM"
TARGET_ARCH="armv8-a"
TARGET_CPU="cortex-a53"

# 检查ARM工具链
check_arm_toolchain() {
    echo_info "检查ARM交叉编译工具链..."
    
    # 检查交叉编译工具链
    if ! check_cross_toolchain; then
        echo_error "交叉编译工具链检查失败"
        return 1
    fi
    
    # 检查Qt for ARM
    if ! check_qt "${QT_PATH_ARM}"; then
        echo_error "ARM Qt环境不完整，无法进行ARM构建"
        return 1
    fi
    
    # 检查make
    if ! check_tool "make"; then
        echo_error "make工具未找到"
        return 1
    fi
    
    echo_info "ARM交叉编译工具链检查通过"
    return 0
}

# 配置ARM构建
configure_arm_build() {
    echo_info "配置ARM构建环境..."
    
    # 清理构建目录
    clean_build_dir "${BUILD_DIR_ARM}"
    
    # 准备额外的qmake参数
    local extra_args=""
    
    # 指定交叉编译工具链
    extra_args+=" QMAKE_CC=${CROSS_COMPILE}gcc "
    extra_args+=" QMAKE_CXX=${CROSS_COMPILE}g++ "
    extra_args+=" QMAKE_LINK=${CROSS_COMPILE}g++ "
    extra_args+=" QMAKE_LINK_SHLIB=${CROSS_COMPILE}g++ "
    extra_args+=" QMAKE_AR=${CROSS_COMPILE}ar "
    extra_args+=" QMAKE_STRIP=${CROSS_COMPILE}strip "
    
    # 指定目标架构
    extra_args+=" QMAKE_CFLAGS+=-march=${TARGET_ARCH} "
    extra_args+=" QMAKE_CFLAGS+=-mcpu=${TARGET_CPU} "
    extra_args+=" QMAKE_CXXFLAGS+=-march=${TARGET_ARCH} "
    extra_args+=" QMAKE_CXXFLAGS+=-mcpu=${TARGET_CPU} "
    
    # 指定sysroot
    extra_args+=" QMAKE_CFLAGS+=-isysroot=${SYSROOT} "
    extra_args+=" QMAKE_CXXFLAGS+=-isysroot=${SYSROOT} "
    extra_args+=" QMAKE_LFLAGS+=-Wl,-rpath-link=${SYSROOT}/lib/aarch64-linux-gnu "
    
    # 指定Qt包含路径和库路径
    extra_args+=" QMAKE_INCDIR_QT=${QT_PATH_ARM}/include "
    extra_args+=" QMAKE_LIBDIR_QT=${QT_PATH_ARM}/lib "
    
    # 设置构建类型为ARM
    extra_args+=" BUILD_TYPE=ARM "
    
    # 运行qmake配置
    if ! run_qmake "${BUILD_TYPE}" "${BUILD_DIR_ARM}" "${QT_PATH_ARM}" "${extra_args}"; then
        echo_error "ARM qmake配置失败"
        return 1
    fi
    
    echo_info "ARM构建环境配置完成"
    return 0
}

# 执行ARM构建
build_arm() {
    echo_info "开始ARM交叉编译..."
    
    # 执行make构建
    if ! run_make "${BUILD_DIR_ARM}"; then
        echo_error "ARM交叉编译失败"
        return 1
    fi
    
    # 复制可执行文件到bin目录
    if ! copy_binaries "${BUILD_DIR_ARM}" "${TARGET_NAME}"; then
        echo_error "复制ARM可执行文件失败"
        return 1
    fi
    
    echo_info "ARM交叉编译成功！可执行文件位于 ${BIN_DIR}/${TARGET_NAME}"
    return 0
}

# 清理ARM构建
clean_arm() {
    echo_info "清理ARM构建..."
    clean_build_dir "${BUILD_DIR_ARM}"
    if [ -f "${BIN_DIR}/${TARGET_NAME}" ]; then
        rm -f "${BIN_DIR}/${TARGET_NAME}"
        echo_info "已删除 ${BIN_DIR}/${TARGET_NAME}"
    fi
    echo_info "ARM构建清理完成"
    return 0
}

# 显示帮助信息
display_help() {
    echo "ARM构建脚本使用方法:"
    echo "  $0 [command]"
    echo ""
    echo "命令:"
    echo "  check      检查ARM交叉编译环境"
    echo "  configure  配置ARM构建环境"
    echo "  build      执行ARM构建"
    echo "  clean      清理ARM构建"
    echo "  all        执行check、configure和build"
    echo "  help       显示帮助信息"
    echo ""
    echo "示例:"
    echo "  $0 all      # 执行完整的ARM构建流程"
    echo "  $0 build    # 仅执行构建步骤"
}

# 主函数
main() {
    # 验证基本环境
    if ! verify_environment; then
        echo_error "环境验证失败"
        return 1
    fi
    
    # 根据命令参数执行相应操作
    case "$1" in
        check)
            check_arm_toolchain
            ;;
        configure)
            configure_arm_build
            ;;
        build)
            build_arm
            ;;
        clean)
            clean_arm
            ;;
        all)
            if check_arm_toolchain && configure_arm_build && build_arm; then
                echo_info "ARM构建全部流程完成！"
                return 0
            else
                echo_error "ARM构建全部流程失败"
                return 1
            fi
            ;;
        help | --help | -h)
            display_help
            ;;
        *)
            echo_info "未指定命令，默认执行 'all' 命令"
            main all
            ;;
    esac
    
    return $?
}

# 执行主函数
main "$@"