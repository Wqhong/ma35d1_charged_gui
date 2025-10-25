#!/bin/bash

# 验证测试脚本的错误处理功能

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TEST_SCRIPTS_DIR="${SCRIPT_DIR}/tests"

# 需要验证的脚本列表
SCRIPTS_TO_CHECK=(
    "build_all_tests.sh"
    "build_eventbus_test.sh"
    "build_logging_test.sh"
    "build_domain_test.sh"
    "build_errorhandling_test.sh"
    "build_integration_tests.sh"
    "build_shm_test.sh"
    "build_config_test.sh"
    "build_communication_test.sh"
    "build_charging_gun_repository_test.sh"
    "build_infra_coverage_test.sh"
    "build_root_eventbus_test.sh"
    "manual_run_tests.sh"
    "run_all_tests.sh"
    "verify_integration_tests.sh"
)

# 设置颜色
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}开始验证测试脚本...${NC}"
echo ""

SUCCESS_COUNT=0
FAILURE_COUNT=0

for script in "${SCRIPTS_TO_CHECK[@]}"; do
    script_path="${TEST_SCRIPTS_DIR}/${script}"
    
    if [ ! -f "$script_path" ]; then
        echo -e "${YELLOW}警告: 文件不存在 - $script${NC}"
        continue
    fi
    
    # 检查文件是否有执行权限
    if [ ! -x "$script_path" ]; then
        echo -e "${YELLOW}警告: 文件没有执行权限 - $script${NC}"
    fi
    
    # 检查是否包含set -e
    if grep -q '^set -e' "$script_path" || grep -q '^ *set -e' "$script_path"; then
        echo -e "${GREEN}✓ 已验证 - $script 包含 set -e${NC}"
        SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
    else
        echo -e "${RED}✗ 验证失败 - $script 不包含 set -e${NC}"
        FAILURE_COUNT=$((FAILURE_COUNT + 1))
    fi
    
    # 检查build_all_tests.sh的额外功能
    if [ "$script" = "build_all_tests.sh" ]; then
        # 使用更灵活的模式匹配条件判断逻辑
        if grep -q 'if.*build_all_linux_tests' "$script_path" && grep -q 'if.*clean_all_builds' "$script_path"; then
            echo -e "${GREEN}✓ 已验证 - $script 包含正确的条件判断逻辑${NC}"
        else
            echo -e "${RED}✗ 验证失败 - $script 缺少正确的条件判断逻辑${NC}"
        fi
    fi
done

echo ""
echo -e "${GREEN}验证结果:${NC}"
echo -e "成功: ${GREEN}${SUCCESS_COUNT}${NC}"
echo -e "失败: ${RED}${FAILURE_COUNT}${NC}"

if [ $FAILURE_COUNT -eq 0 ]; then
    echo -e "\n${GREEN}所有脚本验证通过!${NC}"
    exit 0
else
    echo -e "\n${RED}有脚本验证失败，请检查!${NC}"
    exit 1
fi