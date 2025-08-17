#!/bin/bash

# 一键ARM构建脚本: 整合check、configure和build步骤

# 脚本目录
SCRIPT_DIR=$(dirname "$0")

# 依次执行检查、配置和构建
${SCRIPT_DIR}/build_arm.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31m检查失败，终止ARM构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/build_arm.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31m配置失败，终止ARM构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/build_arm.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建失败\033[0m"
    exit 1
fi

echo -e "\033[32m一键ARM构建完成！可执行文件位于 bin 目录下 (文件名为 arm-gui-demo)\033[0m"
echo -e "\033[34mARM可执行文件需在ARM设备上运行\033[0m"