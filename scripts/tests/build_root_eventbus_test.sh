#!/bin/bash
# 启用错误时立即退出
set -e

# 根目录事件总线测试构建脚本

# 脚本目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# 项目根目录
PROJECT_ROOT="${SCRIPT_DIR}/../.."

# 日志目录
LOG_DIR="${PROJECT_ROOT}/logs/tests"
mkdir -p "${LOG_DIR}"

# 构建目录
BUILD_DIR="${PROJECT_ROOT}/build/linux_root_eventbus_test"
mkdir -p "${BUILD_DIR}"

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
RESET='\033[0m'

# 日志函数
echo_error() {
    echo -e "${RED}[ERROR]${RESET} $1"
}

echo_info() {
    echo -e "${GREEN}[INFO]${RESET} $1"
}

echo_warn() {
    echo -e "${YELLOW}[WARN]${RESET} $1"
}

echo_debug() {
    echo -e "${BLUE}[DEBUG]${RESET} $1"
}

# 显示帮助信息
show_help() {
    echo "用法: $0 [选项]"
    echo "选项:"
    echo "  --help    显示此帮助信息"
}

# 解析命令行参数
for arg in "$@"; do
    case "$arg" in
        --help)
            show_help
            exit 0
            ;;
        *)
            echo_error "未知参数: $arg"
            show_help
            exit 1
            ;;
    esac
done

# 主构建函数
build_root_eventbus_test() {
    echo_info "开始构建根目录事件总线测试..."
    echo_info "项目根目录: ${PROJECT_ROOT}"
    echo_info "构建目录: ${BUILD_DIR}"
    echo_info "日志目录: ${LOG_DIR}"
    
    # 创建CMakeLists.txt文件
    cat > "${BUILD_DIR}/CMakeLists.txt" << 'EOF'
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(RootEventBusTest)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录设置
get_filename_component(ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${ROOT_DIR}/bin")

# 目标文件名
set(TARGET_NAME event_bus_test)

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${TARGET_NAME}"
    COMMENT "Removing old executable file"
)

# 查找Qt库
find_package(Qt5 COMPONENTS Core REQUIRED)

# 查找Google Test库和线程库
find_package(GTest REQUIRED)
find_package(Threads REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

# 添加事件总线源代码目录
include_directories(
    "${ROOT_DIR}/src/common"
    "${ROOT_DIR}/src/interface"
    "${ROOT_DIR}/api"
    "${ROOT_DIR}/src/infrastructure/eventbus"
)

# 添加事件总线源文件
set(EVENT_BUS_SOURCES
    "${ROOT_DIR}/src/infrastructure/eventbus/EventBus.cpp"
)

# 添加测试源文件
set(TEST_SOURCES
    "${ROOT_DIR}/test_case/infrastructure/eventbus/event_bus_test.cpp"
)

# 创建测试可执行文件
add_executable(${TARGET_NAME}
    ${TEST_SOURCES}
    ${EVENT_BUS_SOURCES}
)
add_dependencies(${TARGET_NAME} clean_old_target)

# 链接GTest库、Qt库和线程库
target_link_libraries(${TARGET_NAME} PRIVATE
    ${GTEST_BOTH_LIBRARIES}
    GTest::GTest
    GTest::Main
    Qt5::Core
    ${CMAKE_THREAD_LIBS_INIT}
)

# 设置AUTOMOC属性
set_target_properties(${TARGET_NAME} PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 添加编译选项以处理线程安全
target_compile_options(${TARGET_NAME} PRIVATE -pthread)

# 添加测试目标
gtest_discover_tests(${TARGET_NAME}
    WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    PROPERTIES
        LABELS "RootEventBus"
        TIMEOUT 10
)
EOF
    
    # 进入构建目录并执行CMake
    cd "${BUILD_DIR}" || {
        echo_error "无法进入构建目录: ${BUILD_DIR}"
        return 1
    }
    
    # 配置CMake
    echo_info "正在配置CMake..."
    # Linux平台构建
    cmake . -DCMAKE_BUILD_TYPE=Debug
    
    if [ $? -ne 0 ]; then
        echo_error "CMake配置失败！"
        return 1
    fi
    
    # 构建测试
    echo_info "正在构建测试..."
    make -j$(nproc)
    
    if [ $? -ne 0 ]; then
        echo_error "测试构建失败！"
        return 1
    fi
    
    # 检查可执行文件是否存在
    if [ -f "${PROJECT_ROOT}/bin/event_bus_test" ]; then
        echo_info "根目录事件总线测试构建成功！"
        echo_info "可执行文件路径: ${PROJECT_ROOT}/bin/event_bus_test"
        return 0
    else
        echo_error "未找到构建的可执行文件！"
        return 1
    fi
}

# 执行构建
build_root_eventbus_test
BUILD_RESULT=$?

# 处理构建结果
if [ ${BUILD_RESULT} -eq 0 ]; then
    echo_info "根目录事件总线测试构建成功完成！"
    exit 0
else
    echo_error "根目录事件总线测试构建失败！"
    exit 1
fi