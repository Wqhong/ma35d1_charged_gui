#!/bin/bash

# 基础设施层覆盖测试构建脚本

# 设置颜色变量
green="\033[32m"
red="\033[31m"
blue="\033[34m"
reset="\033[0m"

# 项目根目录
SCRIPT_PATH=$(realpath "$0")
SCRIPT_DIR=$(dirname "$SCRIPT_PATH")
PROJECT_ROOT=$(dirname "$SCRIPT_DIR")
PROJECT_ROOT=$(dirname "$PROJECT_ROOT")

# 构建目录
BUILD_DIR="${PROJECT_ROOT}/build"
LINUX_INFRA_COVERAGE_TEST_BUILD_DIR="${BUILD_DIR}/linux_infra_coverage_test"

# 日志函数
echo_info() {
    echo -e "${blue}[INFO] $1${reset}"
}

echo_error() {
    echo -e "${red}[ERROR] $1${reset}"
}

# 清理构建目录
clean_build() {
    rm -rf "${LINUX_INFRA_COVERAGE_TEST_BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
}

# 构建Linux版本的基础设施层覆盖测试
build_linux_infra_coverage_test() {
    mkdir -p "${LINUX_INFRA_COVERAGE_TEST_BUILD_DIR}"
    cd "${LINUX_INFRA_COVERAGE_TEST_BUILD_DIR}"
    
    # 创建临时CMakeLists.txt文件
    cat > CMakeLists.txt << EOF
cmake_minimum_required(VERSION 3.10)

project(InfraCoverageTest)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Widgets Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 添加基础设施层子目录
add_subdirectory(${PROJECT_ROOT}/src/infrastructure/logging logging)
add_subdirectory(${PROJECT_ROOT}/src/infrastructure/eventbus eventbus)
add_subdirectory(${PROJECT_ROOT}/src/infrastructure/errorhandling errorhandling)

# 添加测试目标
    add_executable(infra_coverage_test
        ${PROJECT_ROOT}/test_case/coverage/infra_coverage_test.cpp
        ${PROJECT_ROOT}/src/common/eventbus.cpp
    )

# 包含头文件目录
target_include_directories(infra_coverage_test PRIVATE
    ${PROJECT_ROOT}/src
    ${PROJECT_ROOT}/src/infrastructure
    ${PROJECT_ROOT}/src/infrastructure/config
    ${PROJECT_ROOT}/src/infrastructure/errorhandling
    ${PROJECT_ROOT}/src/common
    ${PROJECT_ROOT}/src/infrastructure/logging
    ${GTEST_INCLUDE_DIRS}
)

# 链接库
target_link_libraries(infra_coverage_test PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::Test
    GTest::GTest
    GTest::Main
    logging
    eventbus
    errorhandling
)

# 设置输出目录
set_target_properties(infra_coverage_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_ROOT}/bin
)
EOF
    
    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF .
    if [ $? -ne 0 ]; then
        echo_error "Linux 基础设施层覆盖测试配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux 基础设施层覆盖测试构建失败！"
        return 1
    fi
    return 0
}

# 清理构建目录
clean_build() {
    echo_info "正在清理基础设施层覆盖测试构建目录..."
    rm -rf "${LINUX_INFRA_COVERAGE_TEST_BUILD_DIR}"
    mkdir -p "${BUILD_DIR}"
    echo_info "基础设施层覆盖测试构建目录清理完成！"
}

# 构建Linux版本的基础设施层覆盖测试
build_linux_infra_coverage_test() {
    echo_info "正在构建Linux版本的基础设施层覆盖测试..."
    mkdir -p "${LINUX_INFRA_COVERAGE_TEST_BUILD_DIR}"
    cd "${LINUX_INFRA_COVERAGE_TEST_BUILD_DIR}"

    # 创建临时CMakeLists.txt文件
    cat > CMakeLists.txt << EOF
cmake_minimum_required(VERSION 3.10)

project(InfraCoverageTest)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt包
find_package(Qt5 COMPONENTS Core Widgets Test REQUIRED)

# 查找GTest包
find_package(GTest REQUIRED)

# 添加基础设施层子目录
add_subdirectory(${PROJECT_ROOT}/src/infrastructure/logging logging)
add_subdirectory(${PROJECT_ROOT}/src/infrastructure/eventbus eventbus)
add_subdirectory(${PROJECT_ROOT}/src/infrastructure/errorhandling errorhandling)

# 添加测试目标
add_executable(infra_coverage_test
    ${PROJECT_ROOT}/test_case/coverage/infra_coverage_test.cpp
)

# 包含头文件目录
target_include_directories(infra_coverage_test PRIVATE
    ${PROJECT_ROOT}
    ${PROJECT_ROOT}/src
    ${PROJECT_ROOT}/src/infrastructure
    ${PROJECT_ROOT}/src/infrastructure/config
    ${PROJECT_ROOT}/src/infrastructure/errorhandling
    ${PROJECT_ROOT}/src/infrastructure/eventbus
    ${PROJECT_ROOT}/src/infrastructure/logging
    ${GTEST_INCLUDE_DIRS}
)

# 链接库
target_link_libraries(infra_coverage_test PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::Test
    GTest::GTest
    GTest::Main
    pthread
    logging
)

# 设置编译选项
if(CMAKE_COMPILER_IS_GNUCXX)
    target_compile_options(infra_coverage_test PRIVATE -Wall -Wextra -pedantic)
endif()

# 设置输出目录
set_target_properties(infra_coverage_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_ROOT}/bin
)
EOF

    cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_FOR_ARM=OFF .
    if [ $? -ne 0 ]; then
        echo_error "Linux 基础设施层覆盖测试配置失败！"
        return 1
    fi
    cmake --build . -j$(nproc)
    if [ $? -ne 0 ]; then
        echo_error "Linux 基础设施层覆盖测试构建失败！"
        return 1
    fi
    echo_info "Linux 基础设施层覆盖测试构建完成！"
    return 0
}

# 显示构建结果
display_results() {
    echo -e "\n${yellow}构建结果：${reset}"
    echo -e "${blue}可执行文件列表：${reset}"
    ls -la "${PROJECT_ROOT}/bin" | grep infra_coverage_test || echo_warn "无生成的可执行文件"
}

# 运行测试
run_tests() {
    echo_info "正在运行基础设施层覆盖测试..."
    # 确保日志目录存在
    mkdir -p "${PROJECT_ROOT}/logs/tests"
    cd "${PROJECT_ROOT}/bin"
    ./infra_coverage_test > "${PROJECT_ROOT}/logs/tests/infra_coverage_test.log" 2>&1
    if [ $? -ne 0 ]; then
        echo_error "基础设施层覆盖测试执行失败！"
        return 1
    fi
    echo_info "基础设施层覆盖测试执行完成！"
    echo_info "测试日志已保存至: ${PROJECT_ROOT}/logs/tests/infra_coverage_test.log"
    return 0
}

# 主函数
main() {
    # 确保目录存在
    mkdir -p "${BUILD_DIR}"

    # 如果没有参数，显示帮助信息
    if [ $# -eq 0 ]; then
        show_help
        exit 0
    fi

    # 处理命令行参数
    while [ $# -gt 0 ]; do
        case "$1" in
            --linux)
                build_linux_infra_coverage_test && display_results && run_tests
                shift
                ;;
            --clean)
                clean_build
                shift
                ;;
            --help)
                show_help
                exit 0
                ;;
            *)
                echo_error "无效的参数: $1"
                show_help
                exit 1
                ;;
        esac
    done
}

# 执行主函数
main "$@"