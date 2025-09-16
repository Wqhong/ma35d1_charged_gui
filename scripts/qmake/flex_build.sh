#!/bin/bash

# 灵活构建脚本 - 不依赖于run_qmake和run_make函数
# 支持本地构建和ARM交叉编译，可灵活切换工具链

# 配置日志颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # 无颜色

# 默认配置
DEFAULT_BUILD_TYPE="local"
DEFAULT_LOCAL_QT_PATH="/opt/Qt5.12.8/5.12.8/gcc_64"
DEFAULT_SDK_PATH="/opt/aarch64-nuvoton-linux-gnu_sdk-buildroot"
DEFAULT_CROSS_COMPILE="aarch64-linux-gnu-"

# 显示帮助信息
show_help() {
    echo -e "${BLUE}用法: $0 [选项] [命令]${NC}"
    echo ""
    echo -e "${BLUE}选项:${NC}"
    echo -e "  ${GREEN}--local${NC}      使用本地构建模式 (默认)"
    echo -e "  ${GREEN}--arm${NC}        使用ARM交叉编译模式"
    echo -e "  ${GREEN}--qt-path PATH${NC}   指定Qt安装路径"
    echo -e "  ${GREEN}--sdk-path PATH${NC}  指定ARM SDK路径"
    echo -e "  ${GREEN}--cross-compile PREFIX${NC}  指定交叉编译前缀"
    echo -e "  ${GREEN}-h, --help${NC}   显示帮助信息"
    echo ""
    echo -e "${BLUE}命令:${NC}"
    echo -e "  ${GREEN}check${NC}       检查构建环境"
    echo -e "  ${GREEN}configure${NC}   配置构建环境"
    echo -e "  ${GREEN}build${NC}       执行构建"
    echo -e "  ${GREEN}clean${NC}       清理构建目录"
    echo -e "  ${GREEN}all${NC}         执行check、configure和build"
    echo ""
    echo -e "${BLUE}示例:${NC}"
    echo -e "  ${GREEN}$0 check${NC}                # 检查默认(本地)构建环境"
    echo -e "  ${GREEN}$0 --arm configure${NC}       # 配置ARM构建环境"
    echo -e "  ${GREEN}$0 --local build${NC}         # 执行本地构建"
    echo -e "  ${GREEN}$0 --qt-path /custom/qt path configure${NC}  # 使用自定义Qt路径配置"
    echo ""
}

# 解析命令行参数
parse_args() {
    # 重置参数
    BUILD_TYPE="${DEFAULT_BUILD_TYPE}"
    LOCAL_QT_PATH="${DEFAULT_LOCAL_QT_PATH}"
    SDK_PATH="${DEFAULT_SDK_PATH}"
    CROSS_COMPILE="${DEFAULT_CROSS_COMPILE}"
    COMMAND="all"

    # 解析选项
    while [[ $# -gt 0 ]]; do
        case $1 in
            --local)
                BUILD_TYPE="local"
                shift
                ;;
            --arm)
                BUILD_TYPE="arm"
                shift
                ;;
            --qt-path)
                if [[ $# -gt 1 ]]; then
                    LOCAL_QT_PATH="$2"
                    shift 2
                else
                    echo -e "${RED}错误: --qt-path需要指定路径${NC}"
                    show_help
                    exit 1
                fi
                ;;
            --sdk-path)
                if [[ $# -gt 1 ]]; then
                    SDK_PATH="$2"
                    shift 2
                else
                    echo -e "${RED}错误: --sdk-path需要指定路径${NC}"
                    show_help
                    exit 1
                fi
                ;;
            --cross-compile)
                if [[ $# -gt 1 ]]; then
                    CROSS_COMPILE="$2"
                    shift 2
                else
                    echo -e "${RED}错误: --cross-compile需要指定前缀${NC}"
                    show_help
                    exit 1
                fi
                ;;
            -h|--help)
                show_help
                exit 0
                ;;
            check|configure|build|clean|all)
                COMMAND="$1"
                shift
                ;;
            *)
                echo -e "${RED}错误: 未知选项 '$1'${NC}"
                show_help
                exit 1
                ;;
        esac
    done
}

# 检查本地构建环境
scheck_local_env() {
    echo -e "${BLUE}\n===== 本地构建环境检查 =====${NC}"

    # 检查g++
    if command -v g++ &> /dev/null; then
        echo -e "${GREEN}g++已找到:${NC} $(g++ --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到g++编译器${NC}"
        echo -e "${YELLOW}建议: sudo apt-get install build-essential${NC}"
        return 1
    fi

    # 检查make
    if command -v make &> /dev/null; then
        echo -e "${GREEN}make已找到:${NC} $(make --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到make工具${NC}"
        return 1
    fi

    # 检查Qt
    local qmake_path=""
    if [ -d "${LOCAL_QT_PATH}/bin" ]; then
        qmake_path="${LOCAL_QT_PATH}/bin/qmake"
    else
        qmake_path=$(which qmake 2>/dev/null)
    fi

    if [ -x "${qmake_path}" ]; then
        echo -e "${GREEN}qmake已找到:${NC} ${qmake_path}"
        echo -e "${GREEN}Qt版本:${NC} $(${qmake_path} --version | head -n 1)"
    else
        echo -e "${YELLOW}警告: 未找到qmake，可能需要安装Qt开发环境${NC}"
        echo -e "${YELLOW}当前配置的Qt路径: ${LOCAL_QT_PATH}${NC}"
    fi

    echo -e "${GREEN}\n本地构建环境检查完成${NC}"
    return 0
}

# 检查ARM构建环境
check_arm_env() {
    echo -e "${BLUE}\n===== ARM构建环境检查 =====${NC}"

    # 检查交叉编译器
    if command -v ${CROSS_COMPILE}g++ &> /dev/null; then
        echo -e "${GREEN}ARM g++已找到:${NC} $(${CROSS_COMPILE}g++ --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到${CROSS_COMPILE}g++编译器${NC}"
        echo -e "${YELLOW}建议: 确认ARM交叉编译工具链已安装${NC}"
        echo -e "${YELLOW}当前配置的SDK路径: ${SDK_PATH}${NC}"
        return 1
    fi

    # 检查make
    if command -v make &> /dev/null; then
        echo -e "${GREEN}make已找到:${NC} $(make --version | head -n 1)"
    else
        echo -e "${RED}错误: 未找到make工具${NC}"
        return 1
    fi

    # 检查Qt for ARM
    local qmake_arm_path="${SDK_PATH}/bin/qmake"
    if [ -x "${qmake_arm_path}" ]; then
        echo -e "${GREEN}ARM qmake已找到:${NC} ${qmake_arm_path}"
    else
        echo -e "${YELLOW}警告: 未找到ARM qmake，可能需要安装Qt交叉编译环境${NC}"
    fi

    # 检查Qt5Widgets库
    local sysroot="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
    local qt_lib_path="${sysroot}/usr/lib"
    if [ -f "${qt_lib_path}/libQt5Widgets.so" ]; then
        echo -e "${GREEN}Qt5Widgets库已找到:${NC} ${qt_lib_path}/libQt5Widgets.so"
    else
        echo -e "${YELLOW}警告: 未找到Qt5Widgets库，这可能导致链接失败${NC}"
    fi

    echo -e "${GREEN}\nARM构建环境检查完成${NC}"
    return 0
}

# 配置本地构建环境
configure_local() {
    echo -e "${BLUE}\n===== 配置本地构建环境 =====${NC}"

    # 设置环境变量
    export BUILD_TYPE="local"
    export PATH="/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin"

    # 如果指定了Qt路径，则添加到PATH
    if [ -d "${LOCAL_QT_PATH}/bin" ]; then
        export PATH="${LOCAL_QT_PATH}/bin:${PATH}"
        export LD_LIBRARY_PATH="${LOCAL_QT_PATH}/lib:${LD_LIBRARY_PATH}"
        echo -e "${GREEN}已添加本地Qt路径到PATH:${NC} ${LOCAL_QT_PATH}/bin"
    fi

    # 创建构建目录
    BUILD_DIR="build/local"
    mkdir -p ${BUILD_DIR}

    # 调用qmake生成Makefile
    if command -v qmake &> /dev/null; then
        echo -e "${GREEN}使用qmake生成Makefile...${NC}"

        local qmake_cmd="qmake ArmChargerGUI.pro BUILD_TYPE=local -o ${BUILD_DIR}/Makefile"

        # 如果指定了Qt路径，添加额外参数
        if [ -d "${LOCAL_QT_PATH}/bin" ]; then
            qmake_cmd="qmake ArmChargerGUI.pro BUILD_TYPE=local QMAKE_INCDIR_QT=${LOCAL_QT_PATH}/include QMAKE_LIBDIR_QT=${LOCAL_QT_PATH}/lib QMAKE_LFLAGS=-L${LOCAL_QT_PATH}/lib -o ${BUILD_DIR}/Makefile"
        fi

        echo -e "${BLUE}执行命令: ${qmake_cmd}${NC}"
        eval ${qmake_cmd}

        if [ -f "${BUILD_DIR}/Makefile" ]; then
            echo -e "${GREEN}成功生成Makefile:${NC} ${BUILD_DIR}/Makefile"
        else
            echo -e "${RED}错误: 未能生成Makefile${NC}"
            return 1
        fi
    else
        echo -e "${RED}错误: 未找到qmake，无法生成Makefile${NC}"
        return 1
    fi

    echo -e "${GREEN}\n本地构建环境配置完成${NC}"
    return 0
}

# 配置ARM构建环境
configure_arm() {
    echo -e "${BLUE}\n===== 配置ARM构建环境 =====${NC}"

    # 设置环境变量
    export BUILD_TYPE="arm"
    export PATH="/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin"

    # 设置ARM SDK路径
    export SDK_PATH="${SDK_PATH}"
    export SYSROOT="${SDK_PATH}/aarch64-nuvoton-linux-gnu/sysroot"
    export CROSS_COMPILE="${CROSS_COMPILE}"
    export PATH="${SDK_PATH}/bin:${SDK_PATH}/aarch64-nuvoton-linux-gnu/bin:${PATH}"

    echo -e "${GREEN}ARM构建环境变量:${NC}"
    echo -e "  SDK_PATH=${SDK_PATH}"
    echo -e "  SYSROOT=${SYSROOT}"
    echo -e "  CROSS_COMPILE=${CROSS_COMPILE}"

    # 创建构建目录
    BUILD_DIR="build/arm"
    mkdir -p ${BUILD_DIR}

    # 调用ARM qmake生成Makefile
    local qmake_arm_path="${SDK_PATH}/bin/qmake"
    local qt_lib_dir_arm="${SYSROOT}/usr/lib"
    local qt_include_dir_arm="${SYSROOT}/usr/include/qt5"

    if [ -x "${qmake_arm_path}" ]; then
        echo -e "${GREEN}使用ARM qmake生成Makefile...${NC}"

        # 设置LDFLAGS
        export LDFLAGS="-L${qt_lib_dir_arm} -L${SYSROOT}/lib -Wl,-rpath-link,${qt_lib_dir_arm} -Wl,-rpath-link,${SYSROOT}/lib -Wl,--sysroot=${SYSROOT}"
        export CFLAGS="--sysroot=${SYSROOT}"
        export CXXFLAGS="--sysroot=${SYSROOT}"

        local qmake_cmd="${qmake_arm_path} ArmChargerGUI.pro BUILD_TYPE=arm -spec ${SDK_PATH}/mkspecs/linux-g++ QMAKE_LIBDIR_QT=${qt_lib_dir_arm} QMAKE_INCDIR_QT=${qt_include_dir_arm} QMAKE_CXXFLAGS=-I${qt_include_dir_arm} --sysroot=${SYSROOT} QMAKE_LFLAGS=${LDFLAGS} -o ${BUILD_DIR}/Makefile"

        echo -e "${BLUE}执行命令: ${qmake_cmd}${NC}"
        eval ${qmake_cmd}

        if [ -f "${BUILD_DIR}/Makefile" ]; then
            echo -e "${GREEN}成功生成ARM Makefile:${NC} ${BUILD_DIR}/Makefile"
        else
            echo -e "${RED}错误: 未能生成ARM Makefile${NC}"
            return 1
        fi
    else
        echo -e "${RED}错误: 未找到ARM qmake，无法生成Makefile${NC}"
        return 1
    fi

    echo -e "${GREEN}\nARM构建环境配置完成${NC}"
    return 0
}

# 执行构建
build_project() {
    local build_type=$1
    local build_dir="build/${build_type}"

    echo -e "${BLUE}\n===== 开始${build_type}构建 =====${NC}"

    # 检查Makefile是否存在
    if [ ! -f "${build_dir}/Makefile" ]; then
        echo -e "${YELLOW}警告: 未找到Makefile，尝试重新配置${NC}"
        if [ "${build_type}" = "local" ]; then
            configure_local || return 1
        else
            configure_arm || return 1
        fi
    fi

    # 执行make构建
    cd ${build_dir}
    echo -e "${GREEN}正在执行make -j$(nproc)...${NC}"
    make -j$(nproc)
    local make_result=$?
    cd -

    if [ ${make_result} -eq 0 ]; then
        # 检查可执行文件
        local bin_dir="bin"
        local binary_name=""

        if [ "${build_type}" = "local" ]; then
            binary_name="LinuxChargerGUI"
        else
            binary_name="ArmChargerGUI"
        fi

        if [ -f "${bin_dir}/${binary_name}" ]; then
            echo -e "${GREEN}\n构建成功! 可执行文件位于:${NC} ${bin_dir}/${binary_name}"
        else
            echo -e "${YELLOW}\n构建成功，但未找到可执行文件，请检查${bin_dir}目录${NC}"
        fi
    else
        echo -e "${RED}\n构建失败!${NC}"
        return 1
    fi

    return 0
}

# 清理构建目录
clean_build_dir() {
    local build_type=$1
    local build_dir="build/${build_type}"
    local bin_dir="bin"
    local binary_name=""

    echo -e "${BLUE}\n===== 清理${build_type}构建 =====${NC}"

    # 设置可执行文件名
    if [ "${build_type}" = "local" ]; then
        binary_name="LinuxChargerGUI"
    else
        binary_name="ArmChargerGUI"
    fi

    # 清理构建目录
    if [ -d "${build_dir}" ]; then
        echo -e "${GREEN}清理构建目录:${NC} ${build_dir}"
        rm -rf ${build_dir}/*
    else
        echo -e "${YELLOW}警告: 构建目录不存在:${NC} ${build_dir}"
    fi

    # 删除可执行文件
    if [ -f "${bin_dir}/${binary_name}" ]; then
        echo -e "${GREEN}删除可执行文件:${NC} ${bin_dir}/${binary_name}"
        rm -f ${bin_dir}/${binary_name}
    fi

    echo -e "${GREEN}\n清理完成${NC}"
    return 0
}

# 主函数
main() {
    # 解析命令行参数
    parse_args "$@"

    echo -e "${BLUE}===== 灵活构建脚本 =====${NC}"
    echo -e "构建类型: ${BUILD_TYPE}"

    # 执行命令
    case "${COMMAND}" in
        check)
            if [ "${BUILD_TYPE}" = "local" ]; then
                scheck_local_env
            else
                check_arm_env
            fi
            ;;
        configure)
            if [ "${BUILD_TYPE}" = "local" ]; then
                configure_local
            else
                configure_arm
            fi
            ;;
        build)
            build_project "${BUILD_TYPE}"
            ;;
        clean)
            clean_build_dir "${BUILD_TYPE}"
            ;;
        all)
            if [ "${BUILD_TYPE}" = "local" ]; then
                scheck_local_env && configure_local && build_project "local"
            else
                check_arm_env && configure_arm && build_project "arm"
            fi
            ;;
        *)
            show_help
            exit 1
            ;;
    esac

    return $?
}

# 执行主函数
main "$@"