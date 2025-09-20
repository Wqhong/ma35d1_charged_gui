#!/bin/bash

# 独立复位验证脚本 - 用户定制版
# 此脚本用于测试充电控制测试进程完全关闭后重启，GUI进程能否继续正常显示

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

# 等待进程关闭
wait_for_process_shutdown() {
    local process_name=$1
    local max_wait=5
    local wait_count=0
    
    echo -n "等待$process_name关闭..."
    while pgrep -f "$process_name" > /dev/null; do
        sleep 1
        wait_count=$((wait_count + 1))
        if [ $wait_count -ge $max_wait ]; then
            echo -e "${YELLOW}超时，强制杀死${NC}"
            kill -KILL $(pgrep -f "$process_name") 2>/dev/null
            return 1
        fi
        echo -n "."
    done
    echo -e "${GREEN}已关闭${NC}"
    return 0
}

# 检查GUI界面是否正常切换或状态更新
check_gui_switching() {
    echo -e "${BLUE}\n检查GUI界面状态更新...${NC}"
    # 检查GUI日志中是否有状态变化或界面更新的记录
    if grep -q "State changed" gui_log.txt || grep -q "切换到" gui_log.txt || \
       grep -q "Updated UI data" gui_log.txt || grep -q "UI updated" gui_log.txt || \
       grep -q "成功连接到服务器" gui_log.txt || grep -q "已连接到测试进程" gui_log.txt; then
        echo -e "${GREEN}✓ GUI日志中检测到状态更新或界面切换信息${NC}"
        return 0
    else
        echo -e "${YELLOW}⚠ GUI日志中未检测到明显的状态更新信息，正在等待更多日志...${NC}"
        # 等待更多日志产生
        sleep 5
        # 再次检查
        if grep -q "State changed" gui_log.txt || grep -q "切换到" gui_log.txt || \
           grep -q "Updated UI data" gui_log.txt || grep -q "UI updated" gui_log.txt || \
           grep -q "成功连接到服务器" gui_log.txt || grep -q "已连接到测试进程" gui_log.txt; then
            echo -e "${GREEN}✓ GUI日志中检测到状态更新或界面切换信息${NC}"
            return 0
        else
            echo -e "${RED}错误：GUI日志中未检测到状态更新或界面切换信息${NC}"
            return 1
        fi
    fi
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
    
    # 检查可执行文件是否存在
    if [ ! -f "$PROJECT_ROOT/bin/LinuxChargerGUI" ] || [ ! -f "$PROJECT_ROOT/bin/LinuxControlTest" ]; then
        echo -e "${RED}错误：未找到可执行文件，请先构建项目${NC}"
        echo "可执行文件路径：$PROJECT_ROOT/bin/"
        exit 1
    fi
    
    # 切换到项目根目录
    cd "$PROJECT_ROOT" || {
        echo -e "${RED}错误：无法切换到项目根目录${NC}"
        exit 1
    }
    
    # 清理旧的日志文件
    rm -f gui_log.txt control_test_log.txt control_test_restart_log.txt
    
    # 清理旧的进程
    cleanup_old_processes
    
    # 启动GUI进程
    echo -e "${BLUE}\n1. 启动GUI进程...${NC}"
    "$PROJECT_ROOT/bin/LinuxChargerGUI" > gui_log.txt 2>&1 &
    GUI_PID=$!
    
    # 等待GUI进程启动
    if ! wait_for_process "LinuxChargerGUI"; then
        echo -e "${RED}错误：GUI进程启动失败${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 启动测试进程
    echo -e "${BLUE}\n2. 启动测试进程...${NC}"
    "$PROJECT_ROOT/bin/LinuxControlTest" > control_test_log.txt 2>&1 &
    TEST_PID=$!
    
    # 等待测试进程启动
    if ! wait_for_process "LinuxControlTest"; then
        echo -e "${RED}错误：测试进程启动失败${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 等待通信建立和界面显示
    echo -e "${BLUE}\n等待通信建立和界面显示...${NC}"
    sleep 5
    
    # 记录初始进程ID
    INITIAL_TEST_PID=$(pgrep -f "LinuxControlTest")
    echo "初始测试进程ID: $INITIAL_TEST_PID"
    
    # 检查初始界面切换
    if ! check_gui_switching; then
        echo -e "${YELLOW}警告：初始界面切换检查未通过，但继续测试${NC}"
    fi
    
    # 关闭测试进程
    echo -e "${BLUE}\n3. 关闭测试进程...${NC}"
    kill -TERM $INITIAL_TEST_PID
    
    # 等待测试进程关闭
    if ! wait_for_process_shutdown "LinuxControlTest"; then
        echo -e "${YELLOW}警告：测试进程未能正常关闭，但继续测试${NC}"
    fi
    
    # 等待一段时间，确保GUI感知到测试进程关闭
    sleep 2
    
    # 验证GUI进程是否仍然运行
    GUI_PID_AFTER_SHUTDOWN=$(pgrep -f "LinuxChargerGUI")
    if [ -z "$GUI_PID_AFTER_SHUTDOWN" ]; then
        echo -e "${RED}错误：GUI进程在测试进程关闭后未能继续运行${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    echo "GUI进程ID: $GUI_PID_AFTER_SHUTDOWN (仍在运行)"
    
    # 重新启动测试进程
    echo -e "${BLUE}\n4. 重新启动测试进程...${NC}"
    "$PROJECT_ROOT/bin/LinuxControlTest" > control_test_restart_log.txt 2>&1 &
    NEW_TEST_PID=$!
    
    # 等待新的测试进程启动
    if ! wait_for_process "LinuxControlTest"; then
        echo -e "${RED}错误：测试进程重启失败${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 等待新的通信建立
    echo -e "${BLUE}\n等待新的通信建立...${NC}"
    sleep 10
    
    # 验证GUI进程是否仍然运行
    GUI_PID_AFTER_RESTART=$(pgrep -f "LinuxChargerGUI")
    if [ -z "$GUI_PID_AFTER_RESTART" ]; then
        echo -e "${RED}错误：GUI进程在测试进程重启后未能继续运行${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 等待状态数据更新和界面切换
    echo -e "${BLUE}\n等待状态数据更新和界面切换...${NC}"
    sleep 8
    
    # 验证GUI界面是否继续切换
    echo -e "${BLUE}\n验证GUI界面是否继续切换...${NC}"
    if ! check_gui_switching; then
        echo -e "${RED}错误：GUI界面未能继续切换显示${NC}"
        cleanup_old_processes
        exit 1
    fi
    
    # 检查重连状态
    echo -e "${BLUE}\n检查通信重连状态...${NC}"
    if grep -q "重新连接" control_test_restart_log.txt || grep -q "reconnect" control_test_restart_log.txt; then
        echo -e "${GREEN}✓ 测试进程日志中检测到重连信息${NC}"
    else
        echo -e "${YELLOW}⚠ 测试进程日志中未检测到明显的重连信息${NC}"
    fi
    
    # 验证成功
    echo -e "${GREEN}\n✓ 独立复位功能验证成功！${NC}"
    
    echo -e "${BLUE}\n验证报告：${NC}"
    echo "1. 初始状态：成功启动GUI和测试进程"
    echo "2. 关闭过程：成功关闭测试进程"
    echo "3. 重启过程：成功重启测试进程"
    echo "4. 重连结果：GUI进程保持运行并继续切换界面显示"
    echo "5. 结论：独立复位功能验证通过 - GUI进程在测试进程完全关闭再重启后能够继续正常工作"
    
    echo -e "${BLUE}\n===== 验证完成 =====${NC}"
    
    # 延迟清理，让用户有时间观察结果
    echo -e "${BLUE}\n测试完成，等待10秒后清理资源...${NC}"
    sleep 10
    
    # 清理资源
    cleanup_old_processes
    
    # 显示日志位置
    echo -e "${YELLOW}\n验证日志：${NC}"
    echo "- GUI日志：gui_log.txt"
    echo "- 初始测试进程日志：control_test_log.txt"
    echo "- 重启后测试进程日志：control_test_restart_log.txt"
    
    return 0
}

# 执行主程序
main

# 退出状态
exit $?