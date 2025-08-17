#!/bin/bash

# 本地构建专用脚本: 只执行Linux本地构建

# 脚本目录
SCRIPT_DIR=$(dirname "$0")

# 包含公共配置和函数
. ${SCRIPT_DIR}/common.sh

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

# 配置本地构建
configure_local_build() {
    echo -e "${BLUE}切换到本地构建配置${NC}"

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
    export BUILD_TYPE=local
    echo "BUILD_TYPE=local" > .build_config

    # 创建构建目录
    BUILD_DIR="build/local"
    mkdir -p ${BUILD_DIR}

    # 本地构建配置
    if [ ! -z "${LOCAL_QT_PATH}" ] && [ -d "${LOCAL_QT_PATH}/bin" ]; then
        export PATH="${LOCAL_QT_PATH}/bin:${PATH}"
        export LD_LIBRARY_PATH="${LOCAL_QT_PATH}/lib:${LD_LIBRARY_PATH}"
        echo -e "${GREEN}已添加本地Qt路径到PATH: ${LOCAL_QT_PATH}/bin${NC}"
        echo -e "${GREEN}已添加本地Qt库路径到LD_LIBRARY_PATH: ${LOCAL_QT_PATH}/lib${NC}"
        QT_INCLUDE_PATH="${LOCAL_QT_PATH}/include"
        QT_LIB_PATH="${LOCAL_QT_PATH}/lib"
    else
        echo -e "${BLUE}使用系统默认Qt路径${NC}"
        QT_INCLUDE_PATH=""
        QT_LIB_PATH=""
    fi

    # 调用qmake
    if command -v qmake &> /dev/null; then
        echo -e "${GREEN}找到qmake: $(which qmake)${NC}"
        # 确保BUILD_DIR存在
        mkdir -p ${BUILD_DIR}
        
        # 打印qmake命令调试信息
        echo -e "${BLUE}调试: 执行qmake命令:${NC}"
        if [ ! -z "${QT_INCLUDE_PATH}" ] && [ ! -z "${QT_LIB_PATH}" ]; then
            echo -e "${BLUE}调试: qmake ArmChargerGUI.pro BUILD_TYPE=local QMAKE_INCDIR_QT=${QT_INCLUDE_PATH} QMAKE_LIBDIR_QT=${QT_LIB_PATH} QMAKE_LFLAGS=-L${QT_LIB_PATH} -o ${BUILD_DIR}/Makefile${NC}"
            qmake ArmChargerGUI.pro BUILD_TYPE=local \
                QMAKE_INCDIR_QT=${QT_INCLUDE_PATH} \
                QMAKE_LIBDIR_QT=${QT_LIB_PATH} \
                QMAKE_LFLAGS="-L${QT_LIB_PATH}" \
                -o ${BUILD_DIR}/Makefile
        else
            echo -e "${BLUE}调试: qmake ArmChargerGUI.pro BUILD_TYPE=local -o ${BUILD_DIR}/Makefile${NC}"
            qmake ArmChargerGUI.pro BUILD_TYPE=local -o ${BUILD_DIR}/Makefile
        fi
        
        # 检查是否生成了Makefile
        if [ -f ${BUILD_DIR}/Makefile ]; then
            echo -e "${GREEN}成功生成Makefile: ${BUILD_DIR}/Makefile${NC}"
        else
            echo -e "${RED}错误: 未能生成Makefile${NC}"
            return 1
        fi
        echo -e "${GREEN}配置完成，请运行 './build/scripts/build_local_only.sh build' 进行编译${NC}"
    else
        echo -e "${RED}错误: 未找到 qmake，无法生成Makefile${NC}"
        echo -e "${YELLOW}建议: 确认本地Qt安装是否正确${NC}"
        return 1
    fi
}

# 执行本地构建
build_local() {
    # 检查当前构建类型
    if [ ! -f .build_config ]
    then
        echo -e "${YELLOW}警告: 未找到构建配置文件，默认使用本地构建${NC}"
        configure_local_build
    else
        source .build_config
        if [ "${BUILD_TYPE}" != "local" ]; then
            echo -e "${YELLOW}警告: 当前配置不是本地构建，重新配置${NC}"
            configure_local_build
        fi
    fi

    echo -e "${BLUE}开始 本地 构建...${NC}"

    # 检查构建目录
    BUILD_DIR="build/local"
    if [ ! -f "${BUILD_DIR}/Makefile" ]
    then
        echo -e "${YELLOW}警告: 未找到Makefile，尝试重新配置${NC}"
        configure_local_build
    fi

    # 执行构建
    cd ${BUILD_DIR}
    make -j$(nproc) && cd -
    if [ $? -eq 0 ]
    then
        # 可执行文件已根据.pro文件配置输出到bin目录
        BIN_DIR="bin"
        # 检查可执行文件是否存在
        if [ -f ../${BIN_DIR}/arm-gui-demo ]; then
            echo -e "${GREEN}\n构建成功! 可执行文件位于 ${BIN_DIR} 目录下 (文件名为 arm-gui-demo)${NC}"
            echo -e "${GREEN}运行程序: ./${BIN_DIR}/arm-gui-demo${NC}"
        else
            echo -e "${GREEN}\n构建成功! 但未找到可执行文件，请检查 ${BIN_DIR} 目录${NC}"
        fi
    else
        echo -e "${RED}\n构建失败! 请检查错误信息${NC}"
        return 1
    fi
}

# 主函数
main() {
    # 如果没有提供参数，默认执行 build 命令
    if [ -z "$1" ]; then
        build_local
    else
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
                clean_build "local"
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
    fi
}

# 调用主函数
main "$@"