#!/bin/bash

# 脚本用于手动验证集成测试的设置

# 设置变量
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
ROOT_DIR="$(dirname "$SCRIPT_DIR")/.."
BUILD_DIR="$ROOT_DIR/build/linux_gui_debug"
INTEGRATION_DIR="$ROOT_DIR/test_case/integration"

# 创建构建目录
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# 验证文件是否存在
echo "验证集成测试文件是否存在..."
if [ -f "$INTEGRATION_DIR/CMakeLists.txt" ]; then
    echo "✓ CMakeLists.txt 存在"
else
    echo "✗ CMakeLists.txt 不存在"
    exit 1
fi

if [ -f "$INTEGRATION_DIR/infra_test.cpp" ]; then
    echo "✓ infra_test.cpp 存在"
else
    echo "✗ infra_test.cpp 不存在"
    exit 1
fi

if [ -f "$INTEGRATION_DIR/event_bus_integration_test.cpp" ]; then
    echo "✓ event_bus_integration_test.cpp 存在"
else
    echo "✗ event_bus_integration_test.cpp 不存在"
    exit 1
fi

if [ -f "$INTEGRATION_DIR/log_system_integration_test.cpp" ]; then
    echo "✓ log_system_integration_test.cpp 存在"
else
    echo "✗ log_system_integration_test.cpp 不存在"
    exit 1
fi

# 检查test_case/CMakeLists.txt是否包含integration子目录
echo -e "\n检查test_case/CMakeLists.txt是否正确配置..."
if grep -q "add_subdirectory(integration)" "$ROOT_DIR/test_case/CMakeLists.txt"; then
    echo "✓ test_case/CMakeLists.txt 正确包含了integration子目录"
else
    echo "✗ test_case/CMakeLists.txt 未包含integration子目录"
    exit 1
fi

# 输出集成测试目录的完整结构
echo -e "\n集成测试目录结构:"
ls -la "$INTEGRATION_DIR"

echo -e "\n测试验证完成！集成测试文件已正确放置并配置。\n下一步：运行完整构建脚本或使用CMake直接构建集成测试。"