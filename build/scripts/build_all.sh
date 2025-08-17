#!/bin/bash

# 一键构建脚本: 先完成ARM交叉编译构建，再完成Linux本地构建

# 脚本目录
SCRIPT_DIR=$(dirname "$0")

# ================ ARM交叉编译构建 ================
echo -e "\033[33m开始ARM交叉编译构建...\033[0m"

# 依次执行检查、配置和构建
${SCRIPT_DIR}/build_arm.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/build_arm.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/build_arm.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建失败，终止构建\033[0m"
    exit 1
fi

echo -e "\033[32mARM交叉编译构建完成！可执行文件位于 bin 目录下 (文件名为 ArmChargerGUI_ARM)\033[0m"

# ================ Linux本地构建 ================
echo -e "\033[33m开始Linux本地构建...\033[0m"

# 依次执行检查、配置和构建
${SCRIPT_DIR}/build_local.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/build_local.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/build_local.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建失败，终止构建\033[0m"
    exit 1
fi

echo -e "\033[32mLinux本地构建完成！可执行文件位于 bin 目录下 (文件名为 ArmChargerGUI)\033[0m"
echo -e "\033[34mLinux本地可执行文件: ./bin/ArmChargerGUI\033[0m"
echo -e "\033[34mARM可执行文件: ./bin/ArmChargerGUI_ARM (需在ARM设备上运行)\033[0m"