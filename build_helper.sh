#!/bin/bash

# 构建助手脚本 - 支持本地构建和ARM交叉编译

# 配置日志颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # 无颜色

# 工具链配置 - 可根据需要修改
SDK_PATH="/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot"
SYSROOT="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
CROSS_COMPILE="aarch64-nuvoton-linux-gnu-"
QT_LIB_DIR_ARM="${SYSROOT}/usr/lib"
QT_INCLUDE_DIR_ARM="${SYSROOT}/usr/include/qt5"
# 本地Qt配置
LOCAL_QT_PATH="/opt/Qt5.12.8/5.12.8/gcc_64"

# 显示帮助信息
show_help() {
    echo -e "${BLUE} usage: $0 [COMMAND]${NC}"
    echo ""
    echo -e "${BLUE} 命令:${NC}"
    echo -e "   ${GREEN}local${NC}       使用本地构建配置"
    echo -e "   ${GREEN}arm${NC}         使用ARM交叉编译配置"
    echo -e "   ${GREEN}check${NC}       检查工具链状态"
    echo -e "   ${GREEN}build${NC}       执行构建"
    echo -e "   ${GREEN}clean${NC}       清理构建目录"
    echo -e "   ${GREEN}help${NC}        显示此帮助信息"
    echo ""
    echo -e "${BLUE} 示例:${NC}"
    echo -e "   $0 ${GREEN}local${NC}     # 切换到本地构建"
    echo -e "   $0 ${GREEN}arm${NC}       # 切换到ARM交叉编译"
    echo -e "   $0 ${GREEN}check${NC}     # 检查当前工具链状态"
    echo -e "   $0 ${GREEN}build${NC}     # 执行当前配置的构建"
}

# 通用工具链检查函数
check_common_tools() {
    local build_type=$1
    echo -e "${BLUE}\n===== ${build_type}构建工具链检查 =====${NC}"
}

# 检查本地构建工具链
check_local_toolchain() {
    check_common_tools "本地"

    # 检查本地GCC
    if command -v gcc &> /dev/null
    then
        echo -e "${GREEN}本地 GCC 版本:${NC} $(gcc --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到 gcc，请安装本地编译器${NC}"
        echo -e "${YELLOW}建议: sudo apt-get install build-essential${NC}"
        return 1
    fi

    # 检查Qt是否安装
    if command -v qmake &> /dev/null
    then
        echo -e "${GREEN}Qt 版本:${NC} $(qmake --version | head -n 1)"
    else
        echo -e "${YELLOW}警告: 未找到 qmake，可能需要安装Qt开发环境${NC}"
    fi

    return 0
}

# 检查ARM交叉编译工具链 (aarch64)
check_arm_toolchain() {
    check_common_tools "ARM交叉编译"

    # 检查ARM GCC
    if command -v ${CROSS_COMPILE}gcc &> /dev/null
    then
        echo -e "${GREEN}ARM GCC 版本:${NC} $(${CROSS_COMPILE}gcc --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到 ${CROSS_COMPILE}gcc，请安装ARM交叉编译工具链${NC}"
        echo -e "${YELLOW}建议: 确认交叉编译工具链路径是否正确${NC}"
        return 1
    fi

    # 检查Qt是否安装在交叉编译环境中
    QT_QMAKE="${SDK_PATH}/bin/qmake"
    if [ -f "${QT_QMAKE}" ]
    then
        echo -e "${GREEN}ARM Qt qmake 已找到:${NC} ${QT_QMAKE}"
    else
        echo -e "${YELLOW}警告: 未找到ARM Qt qmake，可能需要安装Qt交叉编译环境${NC}"
    fi

    # 检查Qt库是否存在
    if [ -f "${QT_LIB_DIR_ARM}/libQt5Widgets.so" ]
    then
        echo -e "${GREEN}Qt5Widgets库已找到:${NC} ${QT_LIB_DIR_ARM}/libQt5Widgets.so"
    else
        echo -e "${YELLOW}警告: 未找到Qt5Widgets库，这将导致链接失败${NC}"
    fi

    # 检查其他ARM工具
    for tool in g++ ar strip
    do
        if command -v ${CROSS_COMPILE}$tool &> /dev/null
        then
            echo -e "${GREEN}ARM $tool 已找到${NC}"
        else
            echo -e "${YELLOW}警告: 未找到 ${CROSS_COMPILE}$tool${NC}"
        fi
    done

    # 开发板信息
    echo -e "${BLUE}\n===== 开发板信息 =====${NC}"
    echo -e "${GREEN}已检测到开发板架构:${NC} ${ARCH}"
    echo -e "${GREEN}交叉编译前缀:${NC} ${CROSS_COMPILE}"
    echo -e "${GREEN}工具链 Sysroot:${NC} ${SYSROOT}"
    echo -e "${GREEN}Qt 库路径:${NC} ${QT_LIB_DIR_ARM}"

    return 0
}

# 通用配置函数
configure_build() {
    local build_type=$1
    echo -e "${BLUE}切换到${build_type}构建配置${NC}"

    # 清除之前的环境变量
    unset ARCH
    unset CROSS_COMPILE
    unset SYSROOT
    unset LDFLAGS
    unset CFLAGS
    unset CXXFLAGS

    # 恢复系统默认PATH
    export PATH="/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin"

    # 设置环境变量和路径
    export BUILD_TYPE=${build_type}
    echo "BUILD_TYPE=${build_type}" > .build_config

    # 创建构建目录
    BUILD_DIR="build/${build_type}"
    mkdir -p ${BUILD_DIR}

    # 根据构建类型设置特定参数
    if [ "${build_type}" = "local" ]; then
        # 本地构建配置
        if [ -d "${LOCAL_QT_PATH}/bin" ]; then
            export PATH="${LOCAL_QT_PATH}/bin:${PATH}"
            export LD_LIBRARY_PATH="${LOCAL_QT_PATH}/lib:${LD_LIBRARY_PATH}"
            echo -e "${GREEN}已添加本地Qt路径到PATH: ${LOCAL_QT_PATH}/bin${NC}"
            echo -e "${GREEN}已添加本地Qt库路径到LD_LIBRARY_PATH: ${LOCAL_QT_PATH}/lib${NC}"
        else
            echo -e "${YELLOW}警告: 未找到本地Qt路径 ${LOCAL_QT_PATH}/bin${NC}"
        fi

        # 调用qmake
        if command -v qmake &> /dev/null; then
            echo -e "${GREEN}找到qmake: $(which qmake)${NC}"
            qmake BUILD_TYPE=local \
                QMAKE_INCDIR_QT=${LOCAL_QT_PATH}/include \
                QMAKE_LIBDIR_QT=${LOCAL_QT_PATH}/lib \
                QMAKE_LFLAGS="-L${LOCAL_QT_PATH}/lib" \
                -o ${BUILD_DIR}/Makefile
            echo -e "${GREEN}配置完成，请运行 '$0 build' 进行编译${NC}"
        else
            echo -e "${RED}错误: 未找到 qmake，无法生成Makefile${NC}"
            echo -e "${YELLOW}建议: 确认本地Qt安装是否正确${NC}"
            return 1
        fi
    else
        # ARM构建配置
        export SYSROOT
        export ARCH=arm64
        export CROSS_COMPILE
        export PATH="${SDK_PATH}/bin:${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin:${PATH}"

        # 设置交叉编译环境变量
        QT_QMAKE="${SDK_PATH}/bin/qmake"
        if [ -f "${QT_QMAKE}" ]; then
            export LDFLAGS="-L${QT_LIB_DIR_ARM} -L${SYSROOT}/lib -Wl,-rpath-link,${QT_LIB_DIR_ARM} -Wl,-rpath-link,${SYSROOT}/lib -Wl,--sysroot=${SYSROOT}"
            export LD_LIBRARY_PATH="${QT_LIB_DIR_ARM}:${SYSROOT}/lib:${LD_LIBRARY_PATH}"
            export CFLAGS="--sysroot=${SYSROOT}"
            export CXXFLAGS="--sysroot=${SYSROOT}"

            ${QT_QMAKE} BUILD_TYPE=arm \
                -spec ${SDK_PATH}/mkspecs/linux-g++ \
                QMAKE_LIBDIR_QT=${QT_LIB_DIR_ARM} \
                QMAKE_INCDIR_QT=${QT_INCLUDE_DIR_ARM} \
                QMAKE_CXXFLAGS="-I${QT_INCLUDE_DIR_ARM} --sysroot=${SYSROOT}" \
                QMAKE_LFLAGS="${LDFLAGS}" \
                -o ${BUILD_DIR}/Makefile
            echo -e "${GREEN}配置完成，请运行 '$0 build' 进行编译${NC}"
        else
            echo -e "${RED}错误: 未找到ARM Qt qmake，无法生成Makefile${NC}"
            echo -e "${YELLOW}建议: 确认交叉编译环境中是否包含Qt工具${NC}"
            return 1
        fi
    fi
}

# 执行构建
build() {
    # 检查当前构建类型
    if [ ! -f .build_config ]
    then
        echo -e "${YELLOW}警告: 未找到构建配置文件，默认使用本地构建${NC}"
        configure_build local
    fi

    source .build_config
    echo -e "${BLUE}开始 ${BUILD_TYPE} 构建...${NC}"

    # 检查构建目录
    BUILD_DIR="build/${BUILD_TYPE}"
    if [ ! -f "${BUILD_DIR}/Makefile" ]
    then
        echo -e "${YELLOW}警告: 未找到Makefile，尝试重新配置${NC}"
        configure_build ${BUILD_TYPE}
    fi

    # 执行构建
    cd ${BUILD_DIR}
    make -j$(nproc) && cd -
    if [ $? -eq 0 ]
    then
        echo -e "${GREEN}\n构建成功! 可执行文件位于 ${BUILD_DIR}/bin 目录下${NC}"
    else
        echo -e "${RED}\n构建失败! 请检查错误信息${NC}"
        return 1
    fi
}

# 清理构建目录
clean() {
    # 检查当前构建类型
    if [ -f .build_config ]
    then
        source .build_config
        echo -e "${BLUE}清理 ${BUILD_TYPE} 构建目录...${NC}"
        BUILD_DIR="build/${BUILD_TYPE}"
        if [ -d "${BUILD_DIR}" ]
        then
            rm -rf ${BUILD_DIR}
            echo -e "${GREEN}清理完成${NC}"
        else
            echo -e "${YELLOW}警告: 构建目录 ${BUILD_DIR} 不存在${NC}"
        fi
    else
        echo -e "${BLUE}清理所有构建目录...${NC}"
        rm -rf build
        echo -e "${GREEN}清理完成${NC}"
    fi
}

# 加载保存的构建配置（如果存在）
if [ -f .build_config ]
then
    source .build_config
    # 如果是ARM构建，确保环境变量正确设置
    if [ "${BUILD_TYPE}" = "arm" ]
    then
        export SYSROOT
        export ARCH=arm64
        export CROSS_COMPILE
        export PATH="${SDK_PATH}/bin:${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin:${PATH}"
    fi
fi

# 根据命令行参数执行操作
if [ $# -eq 0 ]
then
    show_help
    exit 0
fi

case "$1" in
    local)
        configure_build local
        ;;
    arm)
        configure_build arm
        ;;
    check)
        # 检查当前构建类型
        BUILD_TYPE=${BUILD_TYPE:-local}
        echo -e "${BLUE}当前构建类型: ${BUILD_TYPE}${NC}"
        
        if [ "${BUILD_TYPE}" = "arm" ]
        then
            # 确保ARM环境变量正确设置
            export SYSROOT
            export ARCH=arm64
            export CROSS_COMPILE
            export PATH="${SDK_PATH}/bin:${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin:${PATH}"
            check_arm_toolchain
        else
            check_local_toolchain
        fi
        ;;
    build)
        build
        ;;
    clean)
        clean
        ;;
    help)
        show_help
        ;;
    *)
        echo -e "${RED}未知命令: $1${NC}"
        show_help
        exit 1
        ;;
esac

exit 0