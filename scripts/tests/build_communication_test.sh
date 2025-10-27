#!/bin/bash

# 启用错误时立即退出
set -e

# 通信模块测试构建脚本

# 设置项目根目录
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../" && pwd)"
TEST_DIR="${PROJECT_ROOT}/test_case/infrastructure/communication"
BUILD_DIR="${PROJECT_ROOT}/build/test/communication"
LOG_DIR="${PROJECT_ROOT}/logs/tests"

# 日志输出函数
echo_info() {
    echo "[INFO] $1"
}

echo_error() {
    echo "[ERROR] $1"
}

# 构建Linux版本的通信模块单元测试
build_linux() {
    echo_info "开始构建Linux版本的通信模块单元测试..."
    
    # 创建构建目录
    mkdir -p "${BUILD_DIR}"
    cd "${BUILD_DIR}"
    
    # 执行CMake配置
    echo_info "正在配置CMake..."
    # 尝试获取Qt的安装路径，如果qtpaths命令失败则使用默认路径
    QT_PATH=$(which qmake)
    if [ -n "$QT_PATH" ]; then
        QT_PREFIX=$(dirname $(dirname $QT_PATH))
        echo_info "使用Qt路径: $QT_PREFIX"
        CMAKE_QT_PREFIX="-DCMAKE_PREFIX_PATH=$QT_PREFIX"
    fi
    
    cmake \
        -DCMAKE_BUILD_TYPE=Debug \
        $CMAKE_QT_PREFIX \
        "${TEST_DIR}" 2>&1 | tee "${LOG_DIR}/communication_test_config.log"
    
    # 检查配置是否成功
    if [ $? -ne 0 ]; then
        echo_error "CMake配置失败，请查看日志: ${LOG_DIR}/communication_test_config.log"
        return 1
    fi
    
    # 执行构建
    echo_info "正在构建测试..."
    make -j$(nproc) 2>&1 | tee "${LOG_DIR}/communication_test_build.log"
    
    # 检查构建是否成功
    if [ $? -ne 0 ]; then
        echo_error "测试构建失败，请查看日志: ${LOG_DIR}/communication_test_build.log"
        return 1
    fi
    
    # 检查可执行文件是否存在（CMake已配置输出到bin目录）
    if [ -f "${PROJECT_ROOT}/bin/communication_test" ]; then
        echo "====================================="
        echo "通信模块测试构建成功!"
        echo "测试可执行文件: ${PROJECT_ROOT}/bin/communication_test"
        echo "====================================="
        return 0
    else
        echo "====================================="
        echo "错误: 未找到测试可执行文件"
        echo "====================================="
        return 1
    fi
}

# 创建日志目录
mkdir -p "${LOG_DIR}"

# 输出构建信息
echo "====================================="
echo "构建通信模块测试"
echo "项目根目录: ${PROJECT_ROOT}"
echo "测试目录: ${TEST_DIR}"
echo "构建目录: ${BUILD_DIR}"
echo "日志目录: ${LOG_DIR}"
echo "====================================="

# 执行构建
build_linux
BUILD_RESULT=$?

# 根据构建结果退出
exit $BUILD_RESULT