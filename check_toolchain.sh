#!/bin/bash

# 本脚本用于检查工具链版本并提供构建方式指导

# 检查当前构建类型 (默认local)
BUILD_TYPE=${BUILD_TYPE:-local}

echo "当前构建类型: $BUILD_TYPE"

# 根据构建类型检查工具链
if [ "$BUILD_TYPE" = "arm" ]; then
    echo "
===== ARM交叉编译工具链检查 =====