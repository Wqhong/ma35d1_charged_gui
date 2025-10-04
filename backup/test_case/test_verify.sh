#!/bin/bash

# 获取脚本所在目录的绝对路径
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# 获取项目根目录
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# 测试脚本：验证CMake参数传递、构建选项工作原理以及独立复位功能

# 显示脚本说明
echo "此脚本用于测试项目的构建配置和独立复位功能验证"
echo "使用方法：./test_case/test_verify.sh [build|reset|all]"

echo "  build   - 仅测试构建配置"
echo "  reset   - 仅测试独立复位功能"
echo "  all     - 测试构建配置和独立复位功能（默认）"

# 获取参数或使用默认值
test_mode=${1:-all}

# 如果是reset模式，直接执行独立复位验证
if [ "$test_mode" = "reset" ]; then
    echo "=== 跳过构建验证，直接执行独立复位验证 ==="
    # 确保reset_verify.sh有执行权限
    chmod +x "$PROJECT_ROOT/test_case/reset_verify.sh"
    # 执行独立复位验证脚本
    "$PROJECT_ROOT/test_case/reset_verify.sh"
    # 检查验证结果
    if [ $? -eq 0 ]; then
        echo "\n=== 独立复位验证成功 ==="
    else
        echo "\n=== 独立复位验证失败 ==="
        exit 1
    fi
    exit 0
fi

# 测试场景1：默认参数构建
echo "=== 测试场景1：默认参数构建 ==="
# 创建并进入构建目录
BUILD_DIR="$PROJECT_ROOT/build/linux_test"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"
cmake "$PROJECT_ROOT/simu_test" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON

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
# 创建并进入构建目录
ARM_BUILD_DIR="$PROJECT_ROOT/build/arm_test_explicit"
mkdir -p "$ARM_BUILD_DIR"
cd "$ARM_BUILD_DIR"
cmake "$PROJECT_ROOT/simu_test" -DBUILD_FOR_ARM=ON -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON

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
# 创建并进入构建目录
TOOLCHAIN_BUILD_DIR="$PROJECT_ROOT/build/arm_test_toolchain"
mkdir -p "$TOOLCHAIN_BUILD_DIR"
cd "$TOOLCHAIN_BUILD_DIR"
cmake "$PROJECT_ROOT/simu_test" -DCMAKE_TOOLCHAIN_FILE="$PROJECT_ROOT/scripts/cmake/arm_toolchain.cmake" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON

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
cd "$PROJECT_ROOT"
rm -rf build/linux_test build/arm_test_explicit build/arm_test_toolchain

# 如果选择了all模式，执行独立复位验证
if [ "$test_mode" = "all" ]; then
    echo "\n=== 执行独立复位验证 ==="
    
    # 确保reset_verify.sh有执行权限
    chmod +x "$PROJECT_ROOT/test_case/reset_verify.sh"
    
    # 执行独立复位验证脚本
    "$PROJECT_ROOT/test_case/reset_verify.sh"
    
    # 捕获退出码
    reset_result=$?
    
    if [ $reset_result -ne 0 ]; then
        echo "\n=== 独立复位验证失败 ==="
        exit $reset_result
    fi
fi

echo "\n=== 测试完成！==="