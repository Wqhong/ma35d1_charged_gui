#!/bin/bash

# ARM构建脚本

# 包含公共配置和函数
SCRIPT_DIR=$(dirname "$0")
. ${SCRIPT_DIR}/common.sh

# 检查ARM交叉编译工具链
check_arm_toolchain() {
    check_common_tools "ARM交叉编译"

    # 检查ARM GCC
    if command -v ${CROSS_COMPILE}gcc &> /dev/null
    then
        echo -e "${GREEN}ARM GCC 版本:${NC} $(${CROSS_COMPILE}gcc --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到 ${CROSS_COMPILE}gcc，请安装ARM交叉编译工具链${NC}"
        echo -e "${YELLOW}建议:${NC}"
        echo -e "${YELLOW}1. 确认交叉编译工具链已安装${NC}"
        echo -e "${YELLOW}2. 检查common.sh中的SDK_PATH是否正确指向工具链安装路径${NC}"
        echo -e "${YELLOW}3. 或者在运行脚本前临时设置环境变量，例如:${NC}"
        echo -e "${YELLOW}   export SDK_PATH=/path/to/your/arm-toolchain${NC}"
        echo -e "${YELLOW}   export CROSS_COMPILE=aarch64-linux-gnu-${NC}"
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
    echo -e "${GREEN}已检测到开发板架构:${NC} arm64"
    echo -e "${GREEN}交叉编译前缀:${NC} ${CROSS_COMPILE}"
    echo -e "${GREEN}工具链 Sysroot:${NC} ${SYSROOT}"
    echo -e "${GREEN}Qt 库路径:${NC} ${QT_LIB_DIR_ARM}"

    return 0
}

# 配置ARM构建
configure_arm_build() {
    echo -e "${BLUE}切换到ARM构建配置${NC}"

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
    export BUILD_TYPE=arm
    echo "BUILD_TYPE=arm" > build/.build_config

    # 创建构建目录
    BUILD_DIR="build/arm"
    mkdir -p ${BUILD_DIR}

    # ARM构建配置
    export SYSROOT="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
    export ARCH=arm64
    # 不硬编码CROSS_COMPILE，使用common.sh中根据BUILD_TYPE设置的值
    export PATH="${SDK_PATH}/bin:${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin:${PATH}"

    echo -e "${BLUE}调试: ARM构建环境变量:${NC}"
    echo -e "${BLUE}调试: SDK_PATH=${SDK_PATH}${NC}"
    echo -e "${BLUE}调试: SYSROOT=${SYSROOT}${NC}"
    echo -e "${BLUE}调试: CROSS_COMPILE=${CROSS_COMPILE}${NC}"

    # 设置交叉编译环境变量
    QT_QMAKE="${SDK_PATH}/bin/qmake"
    if [ -f "${QT_QMAKE}" ]; then
        echo -e "${GREEN}找到ARM Qt qmake: ${QT_QMAKE}${NC}"
        export LDFLAGS="-L${QT_LIB_DIR_ARM} -L${SYSROOT}/lib -Wl,-rpath-link,${QT_LIB_DIR_ARM} -Wl,-rpath-link,${SYSROOT}/lib -Wl,--sysroot=${SYSROOT}"
        export LD_LIBRARY_PATH="${QT_LIB_DIR_ARM}:${SYSROOT}/lib:${LD_LIBRARY_PATH}"
        export CFLAGS="--sysroot=${SYSROOT}"
        export CXXFLAGS="--sysroot=${SYSROOT}"

        # 确保BUILD_DIR存在
        mkdir -p ${BUILD_DIR}

        # 打印qmake命令调试信息
        echo -e "${BLUE}调试: 执行ARM qmake命令:${NC}"
        echo -e "${BLUE}调试: ${QT_QMAKE} ArmChargerGUI.pro BUILD_TYPE=arm -spec ${SDK_PATH}/mkspecs/linux-g++ QMAKE_LIBDIR_QT=${QT_LIB_DIR_ARM} QMAKE_INCDIR_QT=${QT_INCLUDE_DIR_ARM} QMAKE_CXXFLAGS=-I${QT_INCLUDE_DIR_ARM} --sysroot=${SYSROOT} QMAKE_LFLAGS=${LDFLAGS} -o ${BUILD_DIR}/Makefile${NC}"

        ${QT_QMAKE} ArmChargerGUI.pro BUILD_TYPE=arm \
            -spec ${SDK_PATH}/mkspecs/linux-g++ \
            QMAKE_LIBDIR_QT=${QT_LIB_DIR_ARM} \
            QMAKE_INCDIR_QT=${QT_INCLUDE_DIR_ARM} \
            QMAKE_CXXFLAGS="-I${QT_INCLUDE_DIR_ARM} --sysroot=${SYSROOT}" \
            QMAKE_LFLAGS="${LDFLAGS}" \
            -o ${BUILD_DIR}/Makefile

        # 检查是否生成了Makefile
        if [ -f ${BUILD_DIR}/Makefile ]; then
            echo -e "${GREEN}成功生成ARM Makefile: ${BUILD_DIR}/Makefile${NC}"
        else
            echo -e "${RED}错误: 未能生成ARM Makefile${NC}"
            return 1
        fi

        echo -e "${GREEN}配置完成，请运行 './build/scripts/build_arm.sh build' 进行编译${NC}"
    else
        echo -e "${RED}错误: 未找到ARM Qt qmake，无法生成Makefile${NC}"
        echo -e "${YELLOW}建议: 确认交叉编译环境中是否包含Qt工具${NC}"
        return 1
    fi
}

# 执行ARM构建
build_arm() {
    # 检查当前构建类型
    if [ ! -f build/.build_config ]
    then
        echo -e "${YELLOW}警告: 未找到构建配置文件，默认使用ARM构建${NC}"
        configure_arm_build
    else
        source build/.build_config
        if [ "${BUILD_TYPE}" != "arm" ]; then
            echo -e "${YELLOW}警告: 当前配置不是ARM构建，重新配置${NC}"
            configure_arm_build
        fi
    fi

    echo -e "${BLUE}开始 ARM 构建...${NC}"

    # 检查构建目录
    BUILD_DIR="build/arm"
    if [ ! -f "${BUILD_DIR}/Makefile" ]
    then
        echo -e "${YELLOW}警告: 未找到Makefile，尝试重新配置${NC}"
        configure_arm_build
    fi

    # 执行构建
    cd ${BUILD_DIR}
    make -j$(nproc) && cd -
    if [ $? -eq 0 ]
    then
        # 可执行文件已根据.pro文件配置输出到bin目录
        BIN_DIR="build/arm/bin"
        # 检查可执行文件是否存在
            if [ -f ArmChargerGUI_ARM ]; then
                echo -e "${GREEN}\n构建成功! ARM可执行文件位于 ${BUILD_DIR} 目录下 (文件名为 ArmChargerGUI_ARM)${NC}"
                # 复制到bin目录
                cp -f ArmChargerGUI_ARM ../../bin/
                echo -e "${GREEN}已将ARM可执行文件复制到 bin 目录${NC}"
            else
                echo -e "${GREEN}\n构建成功! 但未找到ARM可执行文件，请检查 ${BUILD_DIR} 目录${NC}"
            fi
    else
        echo -e "${RED}\n构建失败! 请检查错误信息${NC}"
        return 1
    fi
}

# 主函数
main() {
    # 设置BUILD_TYPE为arm
    export BUILD_TYPE="arm"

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
            clean_build "arm"
            ;;
        help)
            show_help
            ;;
        *)
            echo -e "${RED}错误: 无效的命令${NC}"
            show_help
            exit 1
            ;;
    esac
}

# 调用主函数
main "$@"