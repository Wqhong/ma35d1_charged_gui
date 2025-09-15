#!/bin/bash
# 测试进程构建脚本

# 脚本目录
SCRIPT_DIR=$(dirname "$0")

# 项目根目录
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")/.."

# 测试目录
TEST_DIR="$PROJECT_ROOT/test"

# 项目名称
PROJECT_NAME="ChargerTest"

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
    echo -e "\033[33m检查测试进程构建环境...\033[0m"
    
    # 检查g++是否安装
    if ! command -v g++ &> /dev/null; then
        echo -e "\033[31m错误: g++未安装，请先安装g++\033[0m"
        return 1
    fi
    
    # 检查qmake是否安装
    if ! command -v qmake &> /dev/null; then
        echo -e "\033[31m错误: qmake未安装，请先安装Qt开发环境\033[0m"
        echo -e "\033[31mUbuntu/Debian系统: sudo apt-get install qt5-default\033[0m"
        echo -e "\033[31mCentOS/RHEL系统: sudo yum install qt5-qtbase-devel\033[0m"
        return 1
    fi
    
    # 检查测试目录是否存在
    if [ ! -d "$TEST_DIR" ]; then
        echo -e "\033[31m错误: 测试目录不存在: $TEST_DIR\033[0m"
        return 1
    fi
    
    # 检查项目文件是否存在
    if [ ! -f "$TEST_DIR/${PROJECT_NAME}.pro" ]; then
        echo -e "\033[31m错误: qmake项目文件不存在: $TEST_DIR/${PROJECT_NAME}.pro\033[0m"
        return 1
    fi
    
    echo -e "\033[32m构建环境检查通过！\033[0m"
    return 0
}

# 配置构建环境
configure_build() {
    echo -e "\033[33m配置测试进程构建环境...\033[0m"
    
    cd "$TEST_DIR"
    
    # 设置构建类型
    BUILD_TYPE=${BUILD_TYPE:-local}
    echo -e "\033[33m构建类型: $BUILD_TYPE\033[0m"
    
    # 运行qmake配置
    qmake ${PROJECT_NAME}.pro BUILD_TYPE=$BUILD_TYPE
    if [ $? -ne 0 ]; then
        echo -e "\033[31mqmake配置失败\033[0m"
        cd - > /dev/null
        return 1
    fi
    
    echo -e "\033[32m测试进程配置完成！\033[0m"
    cd - > /dev/null
    return 0
}

# 构建测试进程
build_project() {
    echo -e "\033[33m构建测试进程...\033[0m"
    
    cd "$TEST_DIR"
    
    # 执行构建
    make clean && make
    if [ $? -ne 0 ]; then
        echo -e "\033[31m测试进程构建失败\033[0m"
        cd - > /dev/null
        return 1
    fi
    
    # 确保bin目录存在
    mkdir -p "$PROJECT_ROOT/bin"
    
    # 根据构建类型复制可执行文件
    BUILD_TYPE=${BUILD_TYPE:-local}
    if [ "$BUILD_TYPE" = "arm" ]; then
        TARGET_FILE="ArmControlTest"
    else
        TARGET_FILE="LinuxControlTest"
    fi
    
    if [ -f "$TARGET_FILE" ]; then
        cp -f "$TARGET_FILE" "$PROJECT_ROOT/bin/"
        rm -f "$TARGET_FILE"  # 删除测试进程可执行文件
        echo -e "\033[32m测试进程构建完成！可执行文件位于 bin 目录下 (文件名为 $TARGET_FILE)\033[0m"
    else
        echo -e "\033[31m测试进程构建失败，未生成可执行文件\033[0m"
        cd - > /dev/null
        return 1
    fi
    
    cd - > /dev/null
    return 0
}

# 清理构建文件
clean_build() {
    echo -e "\033[33m清理测试进程构建文件...\033[0m"
    
    cd "$TEST_DIR"
    make distclean > /dev/null 2>&1
    
    # 清理可能的残留文件
    rm -f Makefile *.o LinuxControlTest ArmControlTest
    
    echo -e "\033[32m测试进程构建文件清理完成！\033[0m"
    cd - > /dev/null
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