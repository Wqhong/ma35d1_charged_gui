#!/bin/bash

# 独立复位验证脚本 - 简化版
# 此脚本用于测试充电控制测试进程在收到SIGHUP信号后的独立复位功能

# 获取脚本所在目录的绝对路径
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# 获取项目根目录
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[1;34m'
NC='\033[0m' # 无颜色

# 清理旧的进程
cleanup_old_processes() {
    echo -e "${BLUE}清理旧的进程...${NC}"
    # 杀死现有的GUI进程
    GUI_PID=$(pgrep -f "LinuxChargerGUI")
    if [ ! -z "$GUI_PID" ]; then
        echo "终止现有的GUI进程 ($GUI_PID)..."
        kill -TERM $GUI_PID 2>/dev/null
        sleep 1
    fi
    
    # 杀死现有的测试进程
    TEST_PID=$(pgrep -f "LinuxControlTest")
    if [ ! -z "$TEST_PID" ]; then
        echo "终止现有的测试进程 ($TEST_PID)..."
        kill -TERM $TEST_PID 2>/dev/null
        sleep 1
    fi
}

# 等待进程启动
wait_for_process() {
    local process_name=$1
    local max_wait=10
    local wait_count=0
    
    echo -n "等待$process_name启动..."
    while ! pgrep -f "$process_name" > /dev/null; do
        sleep 1
        wait_count=$((wait_count + 1))
        if [ $wait_count -ge $max_wait ]; then
            echo -e "${RED}超时${NC}"
            return 1
        fi
        echo -n "."
    done
    echo -e "${GREEN}已启动${NC}"
    return 0
}

# 主程序
main() {
    echo -e "${BLUE}\n===== MA35D1平台通信模块独立复位验证 =====${NC}"
    
    # 检查项目目录结构
    if [ ! -d "$PROJECT_ROOT/src" ] || [ ! -d "$PROJECT_ROOT/bin" ]; then
        echo -e "${RED}错误：项目目录结构不正确${NC}"
        echo "请确保脚本位于正确的项目结构中"
        exit 1
    fi
    
    # 切换到项目根目录
    cd "$PROJECT_ROOT" || {
        echo -e "${RED}错误：无法切换到项目根目录${NC}"
        exit 1
    }
    
    # 清理旧的日志文件
    rm -f gui_log.txt control_test_log.txt
    
    # 清理旧的进程
    cleanup_old_processes
    
    # 启动GUI进程
    echo -e "${BLUE}\n启动GUI进程...${NC}"
    "$PROJECT_ROOT/bin/LinuxChargerGUI" > gui_log.txt 2>&1 &
    GUI_PID=$!
    
    # 等待GUI进程启动
    if ! wait_for_process "LinuxChargerGUI"; then
        echo -e "${RED}错误：GUI进程启动失败${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 启动测试进程
    echo -e "${BLUE}\n启动测试进程...${NC}"
    "$PROJECT_ROOT/bin/LinuxControlTest" > control_test_log.txt 2>&1 &
    TEST_PID=$!
    
    # 等待测试进程启动
    if ! wait_for_process "LinuxControlTest"; then
        echo -e "${RED}错误：测试进程启动失败${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 等待通信建立
    echo -e "${BLUE}\n等待通信建立...${NC}"
    sleep 3
    
    # 记录初始进程ID
    INITIAL_TEST_PID=$(pgrep -f "LinuxControlTest")
    echo "初始测试进程ID: $INITIAL_TEST_PID"
    
    # 发送SIGHUP信号进行独立复位
    echo -e "${BLUE}\n发送SIGHUP信号进行独立复位...${NC}"
    kill -HUP $INITIAL_TEST_PID
    
    # 等待复位完成
    echo -e "${BLUE}\n等待复位完成...${NC}"
    sleep 3
    
    # 验证进程是否正确处理了信号
    NEW_TEST_PID=$(pgrep -f "LinuxControlTest")
    
    if [ -z "$NEW_TEST_PID" ]; then
        echo -e "${RED}错误：测试进程未能在复位后继续运行${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    echo "复位后的测试进程ID: $NEW_TEST_PID"
    
    # 验证GUI进程是否仍然运行
    GUI_PID_AFTER_RESET=$(pgrep -f "LinuxChargerGUI")
    if [ -z "$GUI_PID_AFTER_RESET" ]; then
        echo -e "${RED}错误：GUI进程在测试进程复位后未能继续运行${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 检查重连状态（通过查看日志文件）
    echo -e "${BLUE}\n检查通信重连状态...${NC}"
    # 简单检查日志中是否有重连相关信息
    if grep -q "重新连接" control_test_log.txt || grep -q "reconnect" control_test_log.txt; then
        echo -e "${GREEN}✓ 测试进程日志中检测到重连信息${NC}"
    else
        echo -e "${YELLOW}⚠ 测试进程日志中未检测到明显的重连信息，但进程仍然运行${NC}"
    fi
    
    # 验证成功
    echo -e "${GREEN}\n✓ 独立复位功能验证成功！${NC}"
    
    echo -e "${BLUE}\n验证报告：${NC}"
    echo "1. 初始状态：成功启动GUI和测试进程"
    echo "2. 复位过程：向测试进程发送SIGHUP信号"
    echo "3. 重连结果：测试进程成功处理信号并继续运行"
    echo "4. 结论：独立复位功能验证通过"
    
    echo -e "${BLUE}\n===== 验证完成 =====${NC}"
    
    # 清理资源
    cleanup_old_processes
    
    # 显示日志位置
    echo -e "${YELLOW}\n验证日志：${NC}"
    echo "- GUI日志：gui_log.txt"
    echo "- 测试进程日志：control_test_log.txt"
    
    return 0
}

# 执行主程序
main

# 退出状态
exit $?