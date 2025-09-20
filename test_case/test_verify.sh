#!/bin/bash

# 测试脚本：验证CMake参数传递和构建选项工作原理

# 测试场景1：默认参数构建
echo "=== 测试场景1：默认参数构建 ==="
cd $(dirname $0)/../build/linux_test > /dev/null 2>&1 || mkdir -p $(dirname $0)/../build/linux_test && cd $(dirname $0)/../build/linux_test
cmake $(dirname $0)/../simu_test -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON

# 检查构建选项
echo "\n--- 构建选项检查 ---"
# 检查BUILD_FOR_ARM是否为OFF
arm_build=$(grep -o "BUILD_FOR_ARM:BOOL=OFF" CMakeCache.txt || echo "BUILD_FOR_ARM未设置或为ON")
echo "BUILD_FOR_ARM状态: $arm_build"

# 检查编译器信息
compiler=$(grep -o "CMAKE_CXX_COMPILER:FILEPATH=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "使用的CXX编译器: $compiler"

system_processor=$(grep -o "CMAKE_SYSTEM_PROCESSOR:STRING=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "目标系统架构: $system_processor"

# 测试场景2：显式设置ARM构建选项
echo "\n=== 测试场景2：显式设置ARM构建选项 ==="
cd $(dirname $0)/../build/arm_test_explicit > /dev/null 2>&1 || mkdir -p $(dirname $0)/../build/arm_test_explicit && cd $(dirname $0)/../build/arm_test_explicit
cmake $(dirname $0)/../simu_test -DBUILD_FOR_ARM=ON -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON

# 检查构建选项
echo "\n--- 构建选项检查 ---"
# 检查BUILD_FOR_ARM是否为ON
arm_build=$(grep -o "BUILD_FOR_ARM:BOOL=ON" CMakeCache.txt || echo "BUILD_FOR_ARM未设置或为OFF")
echo "BUILD_FOR_ARM状态: $arm_build"

# 检查编译器信息
compiler=$(grep -o "CMAKE_CXX_COMPILER:FILEPATH=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "使用的CXX编译器: $compiler"

system_processor=$(grep -o "CMAKE_SYSTEM_PROCESSOR:STRING=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "目标系统架构: $system_processor"

# 测试场景3：使用工具链文件构建
echo "\n=== 测试场景3：使用工具链文件构建 ==="
cd $(dirname $0)/../build/arm_test_toolchain > /dev/null 2>&1 || mkdir -p $(dirname $0)/../build/arm_test_toolchain && cd $(dirname $0)/../build/arm_test_toolchain
cmake $(dirname $0)/../simu_test -DCMAKE_TOOLCHAIN_FILE=$(dirname $0)/../scripts/cmake/arm_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON

# 检查构建选项
echo "\n--- 构建选项检查 ---"
# 检查BUILD_FOR_ARM是否为ON
arm_build=$(grep -o "BUILD_FOR_ARM:BOOL=ON" CMakeCache.txt || echo "BUILD_FOR_ARM未设置或为OFF")
echo "BUILD_FOR_ARM状态: $arm_build"

# 检查编译器信息
compiler=$(grep -o "CMAKE_CXX_COMPILER:FILEPATH=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "使用的CXX编译器: $compiler"

system_processor=$(grep -o "CMAKE_SYSTEM_PROCESSOR:STRING=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "目标系统架构: $system_processor"

# 检查工具链文件是否被正确应用
toolchain_used=$(grep -o "CMAKE_TOOLCHAIN_FILE:FILEPATH=.*" CMakeCache.txt | cut -d '=' -f 2)
echo "使用的工具链文件: $toolchain_used"

# 清理临时构建目录
echo "\n=== 清理临时构建目录 ==="
rm -rf $(dirname $0)/../build/linux_test $(dirname $0)/../build/arm_test_explicit $(dirname $0)/../build/arm_test_toolchain

echo "\n测试完成！"