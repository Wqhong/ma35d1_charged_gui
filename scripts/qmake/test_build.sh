#!/bin/bash
# 测试进程构建脚本 - 使用CMake构建系统

# 脚本目录
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# 项目根目录
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

# 测试目录
TEST_DIR="${PROJECT_ROOT}/test"

# CMake构建目录
BUILD_DIR="${PROJECT_ROOT}/build/test"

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

# 显示帮助信息
show_help() {
    echo "用法: $0 [check|configure|build|clean]"
    echo "参数说明:" 
    echo "  check      - 检查构建环境"
    echo "  configure  - 配置构建环境"
    echo "  build      - 构建测试进程"
    echo "  clean      - 清理构建文件"
    echo "  all        - 执行完整构建流程 (check + configure + build)"
    exit 1
}

# 检查构建环境
check_env() {
    echo_info "检查测试进程构建环境..."
    
    # 检查g++是否安装
    if ! command -v g++ &> /dev/null; then
        echo_error "g++未安装，请先安装g++"
        return 1
    fi
    
    # 检查cmake是否安装
    if ! command -v cmake &> /dev/null; then
        echo_error "cmake未安装，请先安装cmake"
        echo_error "Ubuntu/Debian系统: sudo apt-get install cmake"
        echo_error "CentOS/RHEL系统: sudo yum install cmake3"
        return 1
    fi
    
    # 检查测试目录是否存在
    if [ ! -d "${TEST_DIR}" ]; then
        echo_error "测试目录不存在: ${TEST_DIR}"
        return 1
    fi
    
    # 检查测试源文件是否存在
    if [ ! -f "${TEST_DIR}/chargercontroltest.cpp" ]; then
        echo_error "测试源文件不存在: ${TEST_DIR}/chargercontroltest.cpp"
        return 1
    fi
    
    # 检查CMakeLists.txt是否存在
    if [ ! -f "${PROJECT_ROOT}/scripts/cmake/test/CMakeLists.txt" ]; then
        echo_error "CMakeLists.txt不存在: ${PROJECT_ROOT}/scripts/cmake/test/CMakeLists.txt"
        return 1
    fi
    
    echo_info "构建环境检查通过！"
    return 0
}

# 配置构建环境
configure_build() {
    echo_info "配置测试进程构建环境..."
    
    # 从环境变量读取构建类型，如果未设置则默认为local
    BUILD_TYPE=${BUILD_TYPE:-local}
    # 验证构建类型是否为有效值
    if [[ "${BUILD_TYPE}" != "local" && "${BUILD_TYPE}" != "arm" ]]; then
        echo_warn "构建类型 '${BUILD_TYPE}' 无效，使用默认值 'local'"
        BUILD_TYPE="local"
    fi
    echo_info "构建类型: ${BUILD_TYPE}"
    
    # 根据构建类型设置构建目录
    if [ "${BUILD_TYPE}" = "arm" ]; then
        BUILD_DIR="${PROJECT_ROOT}/build/test_arm"
    else
        BUILD_DIR="${PROJECT_ROOT}/build/test"
    fi
    
    # 创建构建目录（如果不存在）
    mkdir -p "${BUILD_DIR}"
    
    cd "${BUILD_DIR}"
    
    # 根据构建类型配置CMake
    if [ "${BUILD_TYPE}" = "arm" ]; then
        # ARM交叉编译配置
        echo_info "配置ARM交叉编译..."
        # 即使ARM工具链不存在，也继续尝试构建
        cmake "${PROJECT_ROOT}/scripts/cmake/test" -DBUILD_FOR_ARM=ON
    else
        # 本地Linux构建配置
        echo_info "配置Linux本地编译..."
        cmake "${PROJECT_ROOT}/scripts/cmake/test" -DBUILD_FOR_ARM=OFF
    fi
    
    if [ $? -ne 0 ]; then
        echo_error "CMake配置失败"
        cd - > /dev/null
        return 1
    fi
    
    echo_info "测试进程配置完成！"
    cd - > /dev/null
    return 0
}

# 构建指定类型的测试进程
build_specific_type() {
    local build_type=$1
    local build_dir=$2
    local executable_name=$3
    
    echo_info "构建${executable_name}测试进程..."
    
    # 确保构建目录存在
    if [ ! -d "${build_dir}" ]; then
        echo_error "${build_type}构建目录不存在，请先运行configure命令"
        return 1
    fi
    
    cd "${build_dir}"
    
    # 执行构建
    make -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "${build_type}测试进程构建失败"
        cd - > /dev/null
        return 1
    fi
    
    echo_info "${build_type}测试进程构建成功"
    cd - > /dev/null
    
    # 确保bin目录存在
    mkdir -p "${PROJECT_ROOT}/bin"
    
    # CMake直接将可执行文件生成到bin目录
    EXECUTABLE="${PROJECT_ROOT}/bin/${executable_name}"
    
    if [ -f "${EXECUTABLE}" ]; then
        echo_info "可执行文件已成功生成: ${EXECUTABLE}"
    else
        echo_error "未找到可执行文件: ${EXECUTABLE}"
        return 1
    fi
    
    return 0
}

# 构建测试进程
build_project() {
    echo_info "构建测试进程..."
    
    # 从环境变量读取构建类型，如果未设置则默认为local
    BUILD_TYPE=${BUILD_TYPE:-local}
    
    # 单独构建模式
    if [[ "${BUILD_TYPE}" == "local" || "${BUILD_TYPE}" == "arm" ]]; then
        # 验证构建类型是否为有效值
        if [[ "${BUILD_TYPE}" != "local" && "${BUILD_TYPE}" != "arm" ]]; then
            echo_warn "构建类型 '${BUILD_TYPE}' 无效，使用默认值 'local'"
            BUILD_TYPE="local"
        fi
        echo_info "构建类型: ${BUILD_TYPE}"
        
        # 根据构建类型确定可执行文件名
        if [ "${BUILD_TYPE}" = "arm" ]; then
            EXECUTABLE_NAME="ArmControlTest"
            BUILD_DIR="${PROJECT_ROOT}/build/test_arm"
        else
            EXECUTABLE_NAME="LinuxControlTest"
            BUILD_DIR="${PROJECT_ROOT}/build/test"
        fi
        
        build_specific_type "${BUILD_TYPE}" "${BUILD_DIR}" "${EXECUTABLE_NAME}"
        return $?
    else
        # 同时构建两个版本
        echo_info "同时构建Linux和ARM两个版本的测试进程"
        
        # 构建Linux版本
        export BUILD_TYPE="local"
        CONFIGURE_BUILD_DIR="${PROJECT_ROOT}/build/test"
        configure_build
        build_specific_type "Linux" "${CONFIGURE_BUILD_DIR}" "LinuxControlTest"
        local linux_result=$?
        
        # 构建ARM版本，不强制要求工具链存在
        export BUILD_TYPE="arm"
        CONFIGURE_BUILD_DIR="${PROJECT_ROOT}/build/test_arm"
        configure_build
        build_specific_type "ARM" "${CONFIGURE_BUILD_DIR}" "ArmControlTest"
        local arm_result=$?
        
        # 重置BUILD_TYPE环境变量
        unset BUILD_TYPE
        
        # 如果任一构建成功，则返回成功
        if [ ${linux_result} -eq 0 ] || [ ${arm_result} -eq 0 ]; then
            return 0
        else
            return 1
        fi
    fi
}

# 清理构建文件
clean_build() {
    echo_info "清理测试进程构建文件..."
    
    if [ -d "${BUILD_DIR}" ]; then
        rm -rf "${BUILD_DIR}"
        echo_info "已清理构建目录: ${BUILD_DIR}"
    else
        echo_info "构建目录不存在: ${BUILD_DIR}"
    fi
    
    # 清理ARM测试进程构建目录
    if [ -d "${PROJECT_ROOT}/build/test_arm" ]; then
        rm -rf "${PROJECT_ROOT}/build/test_arm"
        echo_info "已清理ARM测试进程构建目录"
    fi
    
    # 清理bin目录下的可执行文件
    if [ -f "${PROJECT_ROOT}/bin/LinuxControlTest" ]; then
        rm -f "${PROJECT_ROOT}/bin/LinuxControlTest"
        echo_info "已清理Linux测试进程可执行文件"
    fi
    if [ -f "${PROJECT_ROOT}/bin/ArmControlTest" ]; then
        rm -f "${PROJECT_ROOT}/bin/ArmControlTest"
        echo_info "已清理ARM测试进程可执行文件"
    fi
    
    return 0
}

# 执行完整构建流程
full_build() {
    check_env || return 1
    configure_build || return 1
    build_project || return 1
    return 0
}

# 根据参数执行相应功能
case "$1" in
    check)    check_env;;
    configure) configure_build;;
    build)    build_project;;
    clean)    clean_build;;
    all)      full_build;;
    *)        show_help;;
esac

# 返回执行结果
exit $?