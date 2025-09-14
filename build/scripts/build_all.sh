#!/bin/bash

# 一键构建脚本: 先完成ARM交叉编译构建，再完成Linux本地构建，最后构建测试进程

# 脚本目录
SCRIPT_DIR=$(dirname "$0")

# 创建bin目录（如果不存在）
mkdir -p "$(dirname "$SCRIPT_DIR")/../bin"

# ================ ARM交叉编译构建 ================
echo -e "\033[33m开始ARM交叉编译构建...\033[0m"

# 依次执行检查、配置和构建
${SCRIPT_DIR}/arm.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/arm.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/arm.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mARM构建失败，终止构建\033[0m"
    exit 1
fi

echo -e "\033[32mARM交叉编译构建完成！可执行文件位于 bin 目录下 (文件名为 ArmChargerGUI)\033[0m"

# ================ Linux本地构建 ================
echo -e "\033[33m开始Linux本地构建...\033[0m"

# 依次执行检查、配置和构建
${SCRIPT_DIR}/local.sh check
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建检查失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/local.sh configure
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建配置失败，终止构建\033[0m"
    exit 1
fi

${SCRIPT_DIR}/local.sh build
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux本地构建失败，终止构建\033[0m"
    exit 1
fi

echo -e "\033[32mLinux本地构建完成！可执行文件位于 bin 目录下 (文件名为 LinuxChargerGUI)\033[0m"

# ================ 构建测试进程 ================
echo -e "\033[33m开始构建测试进程...\033[0m"

# 进入test目录并构建测试进程
cd "$(dirname "$SCRIPT_DIR")/../test"
make clean && make
if [ $? -ne 0 ]; then
    echo -e "\033[31m测试进程构建失败，终止构建\033[0m"
    exit 1
fi

# 将测试进程复制到bin目录
cp -f ChargerControlTest ../bin/
echo -e "\033[32m测试进程构建完成！可执行文件位于 bin 目录下 (文件名为 ChargerControlTest)\033[0m"

# 显示构建结果
echo -e "\033[34m构建完成！生成的可执行文件如下：\033[0m"
echo -e "\033[34m- Linux本地GUI进程: ./bin/LinuxChargerGUI\033[0m"
echo -e "\033[34m- ARM平台GUI进程: ./bin/ArmChargerGUI (需在ARM设备上运行)\033[0m"
echo -e "\033[34m- 测试进程: ./bin/ChargerControlTest\033[0m"
echo -e "\033[34m使用方式: 先运行测试进程，再运行GUI进程\033[0m"