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

# 创建临时Makefile
cp temp.mk Makefile

# 构建Linux本地测试进程
make clean && make BUILD_TYPE=local
if [ $? -ne 0 ]; then
    echo -e "\033[31mLinux测试进程构建失败，终止构建\033[0m"
    rm -f Makefile  # 清理Makefile，但保留temp.mk
    exit 1
fi
# 将Linux测试进程复制到bin目录
cp -f LinuxControlTest ../bin/

# 删除Linux测试进程可执行文件
rm -f LinuxControlTest

echo -e "\033[32mLinux测试进程构建完成！可执行文件位于 bin 目录下 (文件名为 LinuxControlTest)\033[0m"

# 检查是否存在ARM测试进程，如果不存在则构建
if [ ! -f ArmControlTest ]; then
    echo -e "\033[33m开始构建ARM测试进程...\033[0m"
    make clean && make BUILD_TYPE=arm
    if [ $? -ne 0 ]; then
        echo -e "\033[31mARM测试进程构建失败，但继续构建流程\033[0m"
    else
        echo -e "\033[32mARM测试进程构建完成！\033[0m"
    fi
else
    echo -e "\033[32mARM测试进程已存在，跳过构建步骤\033[0m"
fi

# 将ARM测试进程复制到bin目录
if [ -f ArmControlTest ]; then
    cp -f ArmControlTest ../bin/
    rm -f ArmControlTest  # 删除ARM测试进程可执行文件
    echo -e "\033[32mARM测试进程已复制到bin目录！\033[0m"
fi

# 清理Makefile，但保留temp.mk
rm -f Makefile
cd - > /dev/null

# 显示构建结果
echo -e "\033[34m构建完成！生成的可执行文件如下：\033[0m"
echo -e "\033[34m- Linux本地GUI进程: ./bin/LinuxChargerGUI\033[0m"
echo -e "\033[34m- ARM平台GUI进程: ./bin/ArmChargerGUI (需在ARM设备上运行)\033[0m"
echo -e "\033[34m- Linux测试进程: ./bin/LinuxControlTest\033[0m"
echo -e "\033[34m- ARM测试进程: ./bin/ArmControlTest (需在ARM设备上运行)\033[0m"
echo -e "\033[34m使用方式: 先运行对应平台的测试进程，再运行GUI进程\033[0m"