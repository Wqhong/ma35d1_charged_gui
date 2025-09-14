#!/bin/bash

# 包含公共配置和函数
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
. "${SCRIPT_DIR}/common.sh"

# 本地构建特定配置
BUILD_TYPE="local"
TARGET_NAME="${PROJECT_NAME}"

# 检查本地工具链
check_local_toolchain() {
    echo_info "检查本地构建工具链..."
    
    # 检查g++
    if ! check_tool "g++"; then
        echo_error "本地构建需要g++编译器"
        return 1
    fi
    
    # 检查Qt
    if ! check_qt "${QT_PATH_LOCAL}"; then
        echo_error "本地Qt环境不完整，无法进行本地构建"
        return 1
    fi
    
    # 检查make
    if ! check_tool "make"; then
        echo_error "make工具未找到"
        return 1
    fi
    
    echo_info "本地工具链检查通过"
    return 0
}

# 配置本地构建
configure_local_build() {
    echo_info "配置本地构建环境..."
    
    # 设置环境变量
    set_env
    
    # 清理构建目录
    clean_build_dir "${BUILD_DIR_LOCAL}"
    
    # 准备额外的qmake参数
    local extra_args=""
    
    # 指定Qt包含路径和库路径
    extra_args+=" QMAKE_INCDIR_QT=${QT_PATH_LOCAL}/include "
    extra_args+=" QMAKE_LIBDIR_QT=${QT_PATH_LOCAL}/lib "
    
    # 设置构建类型为local
    extra_args+=" BUILD_TYPE=local "
    
    # 运行qmake配置
    if ! run_qmake "${BUILD_TYPE}" "${BUILD_DIR_LOCAL}" "${QT_PATH_LOCAL}" "${extra_args}"; then
        echo_error "qmake配置失败"
        return 1
    fi
    
    echo_info "本地构建环境配置完成"
    return 0
}

# 执行本地构建
build_local() {
    echo_info "开始本地构建..."
    
    # 执行make构建
    if ! run_make "${BUILD_DIR_LOCAL}"; then
        echo_error "本地构建失败"
        return 1
    fi
    
    # 复制可执行文件到bin目录
    if ! copy_binaries "${BUILD_DIR_LOCAL}" "${TARGET_NAME}"; then
        echo_error "复制可执行文件失败"
        return 1
    fi
    
    echo_info "本地构建成功！可执行文件位于 ${BIN_DIR}/${TARGET_NAME}"
    return 0
}

# 清理本地构建
clean_local() {
    echo_info "清理本地构建..."
    clean_build_dir "${BUILD_DIR_LOCAL}"
    if [ -f "${BIN_DIR}/${TARGET_NAME}" ]; then
        rm -f "${BIN_DIR}/${TARGET_NAME}"
        echo_info "已删除 ${BIN_DIR}/${TARGET_NAME}"
    fi
    echo_info "本地构建清理完成"
    return 0
}

# 显示帮助信息
display_help() {
    echo "本地构建脚本使用方法:"
    echo "  $0 [command]"
    echo ""
    echo "命令:"
    echo "  check      检查本地构建环境"
    echo "  configure  配置本地构建环境"
    echo "  build      执行本地构建"
    echo "  clean      清理本地构建"
    echo "  all        执行check、configure和build"
    echo "  help       显示帮助信息"
    echo ""
    echo "示例:"
    echo "  $0 all      # 执行完整的本地构建流程"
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
            check_local_toolchain
            ;;
        configure)
            configure_local_build
            ;;
        build)
            build_local
            ;;
        clean)
            clean_local
            ;;
        all)
            if check_local_toolchain && configure_local_build && build_local; then
                echo_info "本地构建全部流程完成！"
                return 0
            else
                echo_error "本地构建全部流程失败"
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