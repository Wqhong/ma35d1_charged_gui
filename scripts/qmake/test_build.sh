#!/bin/bash
# 测试进程构建脚本 - 使用CMake构建系统

# 脚本目录
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# 项目根目录
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

# 测试目录
TEST_DIR="$PROJECT_ROOT/test"

# CMake构建目录
BUILD_DIR="$PROJECT_ROOT/build/test"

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
    
    # 检查cmake是否安装
    if ! command -v cmake &> /dev/null; then
        echo -e "\033[31m错误: cmake未安装，请先安装cmake\033[0m"
        echo -e "\033[31mUbuntu/Debian系统: sudo apt-get install cmake\033[0m"
        echo -e "\033[31mCentOS/RHEL系统: sudo yum install cmake3\033[0m"
        return 1
    fi
    
    # 检查测试目录是否存在
    if [ ! -d "$TEST_DIR" ]; then
        echo -e "\033[31m错误: 测试目录不存在: $TEST_DIR\033[0m"
        return 1
    fi
    
    # 检查测试源文件是否存在
    if [ ! -f "$TEST_DIR/chargercontroltest.cpp" ]; then
        echo -e "\033[31m错误: 测试源文件不存在: $TEST_DIR/chargercontroltest.cpp\033[0m"
        return 1
    fi
    
    # 检查CMakeLists.txt是否存在
    if [ ! -f "$PROJECT_ROOT/scripts/cmake/test/CMakeLists.txt" ]; then
        echo -e "\033[31m错误: CMakeLists.txt不存在: $PROJECT_ROOT/scripts/cmake/test/CMakeLists.txt\033[0m"
        return 1
    fi
    
    echo -e "\033[32m构建环境检查通过！\033[0m"
    return 0
}

# 配置构建环境
configure_build() {
    echo -e "\033[33m配置测试进程构建环境...\033[0m"
    
    # 创建构建目录（如果不存在）
    mkdir -p "$BUILD_DIR"
    
    cd "$BUILD_DIR"
    
    # 从环境变量读取构建类型，如果未设置则默认为local
    BUILD_TYPE=${BUILD_TYPE:-local}
    # 验证构建类型是否为有效值
    if [[ "$BUILD_TYPE" != "local" && "$BUILD_TYPE" != "arm" ]]; then
        echo -e "\033[31m警告: 构建类型 '$BUILD_TYPE' 无效，使用默认值 'local'\033[0m"
        BUILD_TYPE="local"
    fi
    echo -e "\033[33m构建类型: $BUILD_TYPE\033[0m"
    
    # 根据构建类型配置CMake
    if [ "$BUILD_TYPE" = "arm" ]; then
        # ARM交叉编译配置
        echo -e "\033[33m配置ARM交叉编译...\033[0m"
        cmake "$PROJECT_ROOT/scripts/cmake/test" -DBUILD_FOR_ARM=ON
    else
        # 本地Linux构建配置
        echo -e "\033[33m配置Linux本地编译...\033[0m"
        cmake "$PROJECT_ROOT/scripts/cmake/test" -DBUILD_FOR_ARM=OFF
    fi
    
    if [ $? -ne 0 ]; then
        echo -e "\033[31mCMake配置失败\033[0m"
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
    
    cd "$BUILD_DIR"
    
    # 执行CMake构建
    cmake --build .
    if [ $? -ne 0 ]; then
        echo -e "\033[31m测试进程构建失败\033[0m"
        cd - > /dev/null
        return 1
    fi
    
    # 确保bin目录存在
    mkdir -p "$PROJECT_ROOT/bin"
    
    # 根据构建类型确定目标文件
    BUILD_TYPE=${BUILD_TYPE:-local}
    # 验证构建类型是否为有效值
    if [[ "$BUILD_TYPE" != "local" && "$BUILD_TYPE" != "arm" ]]; then
        echo -e "\033[31m警告: 构建类型 '$BUILD_TYPE' 无效，使用默认值 'local'\033[0m"
        BUILD_TYPE="local"
    fi
    echo -e "\033[33m构建类型: $BUILD_TYPE\033[0m"
    if [ "$BUILD_TYPE" = "arm" ]; then
        TARGET_FILE="ArmControlTest"
    else
        TARGET_FILE="LinuxControlTest"
    fi
    
    # 检查可执行文件是否存在于项目根目录的bin目录
    if [ -f "$PROJECT_ROOT/bin/$TARGET_FILE" ]; then
        echo -e "\033[32m测试进程构建完成！可执行文件位于 bin 目录下 (文件名为 $TARGET_FILE)\033[0m"
        EXECUTABLE_FOUND=true
    else
        EXECUTABLE_FOUND=false
        echo -e "\033[31m测试进程构建失败，未生成可执行文件\033[0m"
        cd - > /dev/null
        return 1
    fi
    
    if [ "$EXECUTABLE_FOUND" = false ]; then
        # 如果没有找到可执行文件，检查是否是ARM构建且交叉编译器不存在
        if [ "$BUILD_TYPE" = "arm" ]; then
            # 检查交叉编译器是否存在
            CROSS_COMPILE_PREFIX=${CROSS_COMPILE_PREFIX:-aarch64-linux-gnu-}
            if ! command -v "${CROSS_COMPILE_PREFIX}g++" &> /dev/null; then
                echo -e "\033[33mARM测试进程构建跳过，因为未找到交叉编译器: ${CROSS_COMPILE_PREFIX}g++\033[0m"
            else
                echo -e "\033[31m测试进程构建失败，未生成可执行文件\033[0m"
                cd - > /dev/null
                return 1
            fi
        else
            echo -e "\033[31m测试进程构建失败，未生成可执行文件\033[0m"
            cd - > /dev/null
            return 1
        fi
    fi
    
    cd - > /dev/null
    return 0
}

# 清理构建文件
clean_build() {
    echo -e "\033[33m清理测试进程构建文件...\033[0m"
    
    # 清理CMake构建目录
    if [ -d "$BUILD_DIR" ]; then
        cd "$BUILD_DIR"
        # 只删除构建生成的中间文件，保留CMakeLists.txt等重要配置文件
        rm -f CMakeCache.txt Makefile cmake_install.cmake
        if [ -d "CMakeFiles" ]; then
            rm -rf CMakeFiles
        fi
        cd - > /dev/null
        echo -e "\033[32m测试进程CMake构建文件清理完成！\033[0m"
    else
        echo -e "\033[33m测试进程构建目录不存在，无需清理\033[0m"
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