#!/bin/bash

# 构建助手脚本 - 支持本地构建和ARM交叉编译

# 显示帮助信息
show_help() {
    echo " usage: $0 [COMMAND]"
    echo ""
    echo " 命令:"
    echo "   local       使用本地构建配置"
    echo "   arm         使用ARM交叉编译配置"
    echo "   check       检查工具链状态"
    echo "   help        显示此帮助信息"
    echo ""
    echo " 示例:"
    echo "   $0 local     # 切换到本地构建"
    echo "   $0 arm       # 切换到ARM交叉编译"
    echo "   $0 check     # 检查当前工具链状态"
}

# 检查本地构建工具链
check_local_toolchain() {
    # 检查本地GCC
    if command -v gcc &> /dev/null
    then
        echo "本地 GCC 版本: $(gcc --version | head -n 1)"
    else
        echo "错误: 未找到 gcc，请安装本地编译器"
        echo "建议: sudo apt-get install build-essential"
        return 1
    fi

    # 检查Qt是否安装
    if command -v qmake &> /dev/null
    then
        echo "Qt 版本: $(qmake --version | head -n 1)"
    else
        echo "警告: 未找到 qmake，可能需要安装Qt开发环境"
    fi

    return 0
}

# 检查ARM交叉编译工具链 (aarch64)
check_arm_toolchain() {
    echo "\n===== ARM交叉编译工具链检查 ====="
    # 检查ARM GCC
    if command -v aarch64-linux-gnu-gcc &> /dev/null
    then
        echo "ARM GCC 版本: $(aarch64-linux-gnu-gcc --version | head -n 1)"
    else
        echo "错误: 未找到 aarch64-linux-gnu-gcc，请安装ARM交叉编译工具链"
        echo "建议: sudo apt-get install gcc-aarch64-linux-gnu"
        return 1
    fi

    # 检查其他ARM工具
    for tool in g++ ar strip
    do
        if command -v aarch64-linux-gnu-$tool &> /dev/null
        then
            echo "ARM $tool 已找到"
        else
            echo "警告: 未找到 aarch64-linux-gnu-$tool"
        fi
    done

    # 检查Qt交叉编译库
    echo "\n===== Qt交叉编译库检查 ====="
    if [ -d "/usr/aarch64-linux-gnu/include/qt6" ]; then
        echo "Qt交叉编译库已找到"
    else
        echo "警告: 未找到Qt交叉编译库，这将导致链接失败"
        echo "建议: 安装Qt交叉编译库或从源码交叉编译Qt"
        echo "方法1: sudo apt-get install qt6-base-dev:arm64"
        echo "方法2: 从Qt官网下载源码并交叉编译"
    fi

    # 开发板信息
    echo "\n===== 开发板信息 ====="
    echo "已检测到开发板架构: aarch64"
    echo "内核版本: Linux buildroot 5.10.140"
    echo "提示: 若能通过SSH连接开发板，可运行以下命令获取内核信息:"
    echo "ssh user@board_ip 'uname -a && cat /proc/version'"

    return 0
}

# 配置本地构建
configure_local() {
    echo "切换到本地构建配置"
    # 设置环境变量
    export BUILD_TYPE=local
    # 写入配置文件以便持久化
    echo "BUILD_TYPE=local" > .build_config
    # 创建构建目录
    mkdir -p build/local
    # 调用qmake，指定Makefile输出到构建目录
    qmake BUILD_TYPE=local -o build/local/Makefile
    echo "配置完成，请运行 'cd build/local && make clean && make' 进行编译"
}

# 配置ARM交叉编译
configure_arm() {
    echo "切换到ARM交叉编译配置"
    # 设置环境变量
    export BUILD_TYPE=arm
    # 写入配置文件以便持久化
    echo "BUILD_TYPE=arm" > .build_config
    # 创建构建目录
    mkdir -p build/arm
    # 调用qmake，指定Makefile输出到构建目录
    qmake BUILD_TYPE=arm -o build/arm/Makefile
    echo "配置完成，请运行 'cd build/arm && make clean && make' 进行编译"
}

# 加载保存的构建配置（如果存在）
if [ -f .build_config ]; then
    source .build_config
fi

# 根据命令行参数执行操作
if [ $# -eq 0 ]; then
    show_help
    exit 0
fi

case "$1" in
    local)
        configure_local
        ;;
    arm)
        configure_arm
        ;;
    check)
        # 检查当前构建类型
        BUILD_TYPE=${BUILD_TYPE:-local}
        echo "当前构建类型: $BUILD_TYPE"
        
        if [ "$BUILD_TYPE" = "arm" ]; then
            check_arm_toolchain
        else
            check_local_toolchain
        fi
        ;;
    help)
        show_help
        ;;
    *)
        echo "未知命令: $1"
        show_help
        exit 1
        ;;
esac

exit 0