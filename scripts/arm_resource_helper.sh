#!/bin/bash

# ARM资源打包和传输辅助脚本
# 用于解决ARM设备上图标显示问题

# 配置日志颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # 无颜色

# 设置项目根目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

# 检查Qt资源文件配置
check_resource_config() {
    echo -e "${BLUE}[检查Qt资源文件配置]${NC}"
    
    # 检查resources.qrc文件是否存在
    RESOURCE_QRC="${PROJECT_ROOT}/src/resources/resources.qrc"
    if [ -f "${RESOURCE_QRC}" ]; then
        echo -e "${GREEN}找到Qt资源文件: ${RESOURCE_QRC}${NC}"
        echo -e "${BLUE}资源文件内容:${NC}"
        cat "${RESOURCE_QRC}"
        echo
    else
        echo -e "${RED}错误: 未找到Qt资源文件 ${RESOURCE_QRC}${NC}"
        return 1
    fi
    
    # 检查资源文件是否包含在pro文件中
    PRO_FILE="${PROJECT_ROOT}/ArmChargerGUI.pro"
    if grep -q "src/resources/resources.qrc" "${PRO_FILE}"; then
        echo -e "${GREEN}✓ 资源文件已正确包含在pro文件中${NC}"
    else
        echo -e "${RED}错误: 资源文件未包含在pro文件中${NC}"
        echo -e "${YELLOW}请在${PRO_FILE}中添加:${NC}"
        echo -e "${YELLOW}RESOURCES += \
    src/resources/resources.qrc${NC}"
        return 1
    fi
    
    return 0
}

# 检查资源文件是否存在
check_resource_files() {
    echo -e "${BLUE}[检查资源文件是否存在]${NC}"
    
    # 检查图片资源
    MISSING_FILES=0
    IMAGES_DIR="${PROJECT_ROOT}/src/resources/images"
    
    # 从resources.qrc中提取文件列表
    RESOURCE_FILES=$(grep -oP '<file>\K[^<]+' "${RESOURCE_QRC}")
    
    for file in ${RESOURCE_FILES}; do
        FULL_PATH="${PROJECT_ROOT}/src/resources/${file}"
        if [ -f "${FULL_PATH}" ]; then
            echo -e "${GREEN}✓ 找到资源文件: ${file}${NC}"
        else
            echo -e "${RED}错误: 未找到资源文件: ${file}${NC}"
            MISSING_FILES=1
        fi
    done
    
    return ${MISSING_FILES}
}

# 手动打包资源并传输到ARM设备
package_and_transfer_resources() {
    echo -e "${BLUE}[手动打包资源并传输到ARM设备]${NC}"
    
    # 获取ARM设备IP地址
    read -p "请输入ARM设备的IP地址: " ARM_IP
    if [ -z "${ARM_IP}" ]; then
        echo -e "${RED}错误: ARM设备IP地址不能为空${NC}"
        return 1
    fi
    
    # 获取ARM设备用户名
    read -p "请输入ARM设备的用户名 (默认为root): " ARM_USER
    ARM_USER=${ARM_USER:-root}
    
    # 获取ARM设备上的目标路径
    read -p "请输入ARM设备上的目标路径 (默认为/home/${ARM_USER}/charger_app): " ARM_PATH
    ARM_PATH=${ARM_PATH:-/home/${ARM_USER}/charger_app}
    
    # 创建临时打包目录
    TEMP_DIR="$(mktemp -d)"
    echo -e "${BLUE}创建临时打包目录: ${TEMP_DIR}${NC}"
    
    # 复制资源文件到临时目录
    mkdir -p "${TEMP_DIR}/resources/images"
    mkdir -p "${TEMP_DIR}/resources/fonts"
    
    # 从resources.qrc中提取并复制文件
    for file in ${RESOURCE_FILES}; do
        SRC_PATH="${PROJECT_ROOT}/src/resources/${file}"
        DST_PATH="${TEMP_DIR}/resources/${file}"
        if [ -f "${SRC_PATH}" ]; then
            cp -f "${SRC_PATH}" "${DST_PATH}"
            echo -e "${GREEN}已复制资源: ${file}${NC}"
        fi
    done
    
    # 创建资源加载配置文件
    cat > "${TEMP_DIR}/resource_config.sh" << 'EOF'
#!/bin/bash

# ARM资源配置脚本
# 此脚本用于设置正确的环境变量以确保Qt应用能够找到资源

# 设置Qt资源搜索路径
export QT_RESOURCE_DIR="$(dirname "$0")/resources"
export QT_FONTPATH="${QT_RESOURCE_DIR}/fonts:$QT_FONTPATH"

echo "已设置Qt资源搜索路径: ${QT_RESOURCE_DIR}"
echo "已设置字体搜索路径: ${QT_FONTPATH}"
EOF
    chmod +x "${TEMP_DIR}/resource_config.sh"
    
    # 复制可执行文件
    if [ -f "${PROJECT_ROOT}/bin/ArmChargerGUI" ]; then
        cp -f "${PROJECT_ROOT}/bin/ArmChargerGUI" "${TEMP_DIR}/"
        chmod +x "${TEMP_DIR}/ArmChargerGUI"
        echo -e "${GREEN}已复制可执行文件: ArmChargerGUI${NC}"
    fi
    
    # 传输到ARM设备
    echo -e "${BLUE}\n正在传输资源到ARM设备...${NC}"
    scp -r "${TEMP_DIR}"/* "${ARM_USER}@${ARM_IP}:${ARM_PATH}"
    
    if [ $? -eq 0 ]; then
        echo -e "${GREEN}\n资源传输成功!${NC}"
        echo -e "${BLUE}\n在ARM设备上运行以下命令以启动应用:${NC}"
        echo -e "${BLUE}cd ${ARM_PATH}\n./resource_config.sh\n./ArmChargerGUI${NC}"
    else
        echo -e "${RED}\n资源传输失败，请检查网络连接和设备权限${NC}"
        return 1
    fi
    
    # 清理临时目录
    rm -rf "${TEMP_DIR}"
    
    return 0
}

# 显示帮助信息
show_help() {
    echo -e "${BLUE}\nARM资源打包和传输辅助脚本${NC}"
    echo -e "${BLUE}=========================${NC}"
    echo -e "用于解决ARM设备上Qt应用图标显示问题"
    echo -e "\n${GREEN}命令选项:${NC}"
    echo -e "  ${YELLOW}check${NC}    - 检查资源文件配置是否正确"
    echo -e "  ${YELLOW}transfer${NC} - 手动打包资源并传输到ARM设备"
    echo -e "  ${YELLOW}help${NC}     - 显示此帮助信息"
    echo -e "\n${GREEN}使用示例:${NC}"
    echo -e "  ./arm_resource_helper.sh check"
    echo -e "  ./arm_resource_helper.sh transfer"
    echo -e "  ./arm_resource_helper.sh help"
    echo -e "\n${YELLOW}注意事项:${NC}"
    echo -e "  1. 确保已安装scp工具用于文件传输"
    echo -e "  2. 确保ARM设备上已安装Qt5运行时库"
    echo -e "  3. 推荐使用正确的交叉编译环境进行完整构建"
}

# 主函数
main() {
    case "$1" in
        check)
            check_resource_config && check_resource_files
            ;;
        transfer)
            check_resource_config && check_resource_files && package_and_transfer_resources
            ;;
        help | *)
            show_help
            ;;
    esac
}

# 调用主函数
main "$@"