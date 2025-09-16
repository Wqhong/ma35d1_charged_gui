#!/bin/bash

# 主构建脚本 - 先构建Linux版本，再构建ARM版本

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"

# 日志函数
echo_info() {
    echo "[INFO] $1"
}

echo_warn() {
    echo "[WARN] $1"
}

echo_error() {
    echo "[ERROR] $1"
}

# 检查脚本是否存在
check_script() {
    local script_path=$1
    if [ ! -f "${script_path}" ]; then
        echo_error "脚本未找到: ${script_path}"
        return 1
    fi
    return 0
}

# 设置脚本可执行权限
set_script_executable() {
    local script_path=$1
    chmod +x "${script_path}"
}

# 构建本地版本
build_linux_version() {
    local script_path="${SCRIPT_DIR}/build_local.sh"
    
    echo_info "===== 开始构建Linux版本 ====="
    if ! check_script "${script_path}"; then
        return 1
    fi
    
    set_script_executable "${script_path}"
    
    # 执行本地构建
    "${script_path}" all
    local ret=$?
    
    if [ $ret -ne 0 ]; then
        echo_error "Linux版本构建失败"
        return 1
    fi
    
    echo_info "===== Linux版本构建成功 ====="
    return 0
}

# 构建ARM版本
build_arm_version() {
    local script_path="${SCRIPT_DIR}/build_arm.sh"
    
    echo_info "===== 开始构建ARM版本 ====="
    if ! check_script "${script_path}"; then
        return 1
    fi
    
    set_script_executable "${script_path}"
    
    # 执行ARM构建
    "${script_path}" all
    local ret=$?
    
    if [ $ret -ne 0 ]; then
        echo_warn "ARM版本构建失败，但继续执行后续步骤"
        return 0  # ARM构建失败不应阻止整个流程
    fi
    
    echo_info "===== ARM版本构建成功 ====="
    return 0
}

# 清理所有构建
clean_all() {
    echo_info "===== 清理所有构建 ====="
    local scripts=(
        "build_local.sh" 
        "build_arm.sh"
    )
    
    for script in "${scripts[@]}"; do
        local script_path="${SCRIPT_DIR}/${script}"
        if check_script "${script_path}"; then
            set_script_executable "${script_path}"
            "${script_path}" clean
        fi
    done
    
    echo_info "===== 所有构建清理完成 ====="
    return 0
}

# 显示帮助信息
display_help() {
    echo "主构建脚本使用方法:"
    echo "  $0 [command]"
    echo ""
    echo "命令:"
    echo "  all        先构建Linux版本，再构建ARM版本 (默认)"
    echo "  linux      仅构建Linux版本"
    echo "  arm        仅构建ARM版本"
    echo "  clean      清理所有构建"
    echo "  help       显示帮助信息"
    echo ""
    echo "示例:"
    echo "  $0          # 执行完整构建流程"
    echo "  $0 linux    # 仅构建Linux版本"
}

# 主函数
main() {
    echo_info "开始充电枪控制界面应用程序构建流程"
    
    case "$1" in
        linux)
            build_linux_version
            ;;
        arm)
            build_arm_version
            ;;
        clean)
            clean_all
            ;;
        help | --help | -h)
            display_help
            ;;
        all | *)
            # 默认执行完整构建流程：先构建Linux版本，再构建ARM版本
            if build_linux_version; then
                build_arm_version
            fi
            ;;
    esac
    
    echo_info "构建流程结束"
    return 0
}

# 执行主函数
main "$@"