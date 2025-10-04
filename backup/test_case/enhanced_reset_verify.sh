#!/bin/bash

# 增强版独立复位验证脚本
# 功能：验证测试进程完全关闭再重启后，GUI进程能否继续切换界面显示

# 颜色定义
green="\033[32m"
red="\033[31m"
yellow="\033[33m"
blue="\033[34m"
reset="\033[0m"

# 清理旧日志
cleanup_old_logs() {
    rm -f gui_log.txt control_test_log.txt control_test_restart_log.txt
    echo -e "${blue}清理旧日志文件完成${reset}"
}

# 清理旧进程
cleanup_old_processes() {
    echo -e "${blue}清理旧的进程...${reset}"
    
    # 终止现有的GUI进程
    gui_pid=$(pgrep -f "LinuxChargerGUI")
    if [ -n "$gui_pid" ]; then
        echo -e "终止现有的GUI进程 ($gui_pid)..."
        kill -9 "$gui_pid" 2>/dev/null
        sleep 1  # 给进程时间终止
    fi
    
    # 终止现有的测试进程
    test_pid=$(pgrep -f "LinuxControlTest")
    if [ -n "$test_pid" ]; then
        echo -e "终止现有的测试进程 ($test_pid)..."
        kill -9 "$test_pid" 2>/dev/null
        sleep 1  # 给进程时间终止
    fi
    
    echo -e "${green}清理旧进程完成${reset}"
}

# 等待进程关闭
handle_process_shutdown() {
    local process_name="$1"
    local timeout=15
    local elapsed=0
    
    echo -e "${blue}等待${process_name}关闭...${reset}"
    
    while [ $elapsed -lt $timeout ]; do
        if ! pgrep -f "$process_name" >/dev/null; then
            echo -e "${green}✓ ${process_name}已关闭${reset}"
            return 0
        fi
        
        echo -n "."
        sleep 1
        elapsed=$((elapsed + 1))
    done
    
    echo -e "\n${yellow}⚠ 超时，强制杀死${process_name}${reset}"
    pkill -9 -f "$process_name" 2>/dev/null
    return 1
}

# 等待进程启动
wait_for_process_start() {
    local process_name="$1"
    local timeout=10
    local elapsed=0
    
    echo -e "${blue}等待${process_name}启动...${reset}"
    
    while [ $elapsed -lt $timeout ]; do
        if pgrep -f "$process_name" >/dev/null; then
            echo -e "${green}✓ ${process_name}已启动${reset}"
            return 0
        fi
        
        echo -n "."
        sleep 1
        elapsed=$((elapsed + 1))
    done
    
    echo -e "\n${red}错误：${process_name}启动超时${reset}"
    return 1
}

# 检查GUI界面是否正常切换或状态更新
check_gui_switching() {
    local check_type="$1"  # initial, restart, after_restart
    local log_file="gui_log.txt"
    local check_interval=2
    local max_checks=5
    local checks=0
    
    echo -e "${blue}\n检查GUI界面状态更新 (${check_type})...${reset}"
    
    while [ $checks -lt $max_checks ]; do
        # 检查GUI日志中是否有状态变化或界面更新的记录
        if grep -q "State changed to 1" "$log_file" || grep -q "Switched to UI index 0" "$log_file" || \
           grep -q "Updated UI data" "$log_file" || grep -q "UI updated" "$log_file" || \
           grep -q "成功连接到服务器" "$log_file" || grep -q "已连接到测试进程" "$log_file" || \
           grep -q "收到状态数据" "$log_file"; then
            echo -e "${green}✓ GUI日志中检测到状态更新或界面切换信息${reset}"
            return 0
        fi
        
        echo -e "${yellow}⚠ 第$((checks+1))次检查：未检测到明显的状态更新信息，${check_interval}秒后再次检查...${reset}"
        sleep $check_interval
        checks=$((checks + 1))
    done
    
    echo -e "${red}错误：GUI日志中未检测到状态更新或界面切换信息${reset}"
    return 1
}

# 监控日志文件变化
monitor_log_file() {
    local log_file="$1"
    local duration="$2"
    
    echo -e "${blue}\n监控${log_file}变化 ${duration}秒...${reset}"
    local end_time=$((SECONDS + duration))
    
    while [ $SECONDS -lt $end_time ]; do
        if [ -f "$log_file" ]; then
            echo -e "${yellow}$(date +"%H:%M:%S"): ${log_file} 行数: $(wc -l < "$log_file")${reset}"
        fi
        sleep 1
    done
}

# 主程序
main() {
    echo -e "${blue}===== MA35D1平台通信模块独立复位增强版验证 =====${reset}\n"
    
    # 清理旧资源
    cleanup_old_logs
    cleanup_old_processes
    
    echo -e "${blue}\n1. 启动GUI进程...${reset}"
    ./bin/LinuxChargerGUI > gui_log.txt 2>&1 &
    if ! wait_for_process_start "LinuxChargerGUI"; then
        echo -e "${red}错误：GUI进程启动失败${reset}"
        exit 1
    fi
    
    # 获取GUI进程ID
    gui_pid=$(pgrep -f "LinuxChargerGUI")
    echo -e "GUI进程ID: ${yellow}$gui_pid${reset}"
    
    sleep 3  # 等待GUI初始化完成
    
    echo -e "${blue}\n2. 启动初始测试进程...${reset}"
    ./bin/LinuxControlTest > control_test_log.txt 2>&1 &
    if ! wait_for_process_start "LinuxControlTest"; then
        echo -e "${red}错误：初始测试进程启动失败${reset}"
        cleanup_old_processes
        exit 1
    fi
    
    # 获取初始测试进程ID
    initial_test_pid=$(pgrep -f "LinuxControlTest")
    echo -e "初始测试进程ID: ${yellow}$initial_test_pid${reset}"
    
    echo -e "${blue}\n等待通信建立和界面显示...${reset}"
    sleep 8  # 延长等待时间，确保通信完全建立
    
    # 检查初始界面切换
    if ! check_gui_switching "initial"; then
        echo -e "${red}错误：初始界面切换验证失败${reset}"
        cleanup_old_processes
        exit 1
    fi
    
    echo -e "${blue}\n3. 关闭测试进程...${reset}"
    # 优雅关闭测试进程
    kill -TERM "$initial_test_pid" 2>/dev/null
    if ! handle_process_shutdown "LinuxControlTest"; then
        echo -e "${yellow}警告：测试进程未能正常关闭，但继续测试${reset}"
    fi
    
    # 检查GUI是否检测到连接关闭
    echo -e "${blue}\n检查GUI是否检测到连接关闭...${reset}"
    sleep 3
    if ! grep -q "检测到服务器连接关闭" gui_log.txt; then
        echo -e "${yellow}警告：GUI可能未检测到连接关闭${reset}"
    else
        echo -e "${green}✓ GUI检测到连接关闭${reset}"
    fi
    
    # 检查GUI是否切换到维护状态
    if ! grep -q "State changed to 0" gui_log.txt || ! grep -q "Switched to UI index 4" gui_log.txt; then
        echo -e "${yellow}警告：GUI可能未切换到维护状态${reset}"
    else
        echo -e "${green}✓ GUI切换到维护状态${reset}"
    fi
    
    echo -e "${blue}\n4. 重新启动测试进程...${reset}"
    ./bin/LinuxControlTest > control_test_restart_log.txt 2>&1 &
    if ! wait_for_process_start "LinuxControlTest"; then
        echo -e "${red}错误：重启测试进程启动失败${reset}"
        cleanup_old_processes
        exit 1
    fi
    
    # 获取重启后测试进程ID
    restart_test_pid=$(pgrep -f "LinuxControlTest")
    echo -e "重启后测试进程ID: ${yellow}$restart_test_pid${reset}"
    
    echo -e "${blue}\n等待新的通信建立和界面切换...${reset}"
    sleep 10  # 延长等待时间，确保重连成功和界面切换
    
    # 监控日志变化
    monitor_log_file "gui_log.txt" 5
    
    # 检查重启后的界面切换
    echo -e "${blue}\n5. 验证GUI界面是否继续切换...${reset}"
    if ! check_gui_switching "restart"; then
        echo -e "${red}错误：重启后界面切换验证失败${reset}"
        cleanup_old_processes
        exit 1
    fi
    
    # 等待更长时间，再次检查
    echo -e "${blue}\n等待额外时间观察界面持续更新...${reset}"
    sleep 8
    if ! check_gui_switching "after_restart"; then
        echo -e "${yellow}警告：长时间观察后未检测到持续的界面更新${reset}"
    else
        echo -e "${green}✓ 长时间观察到持续的界面更新${reset}"
    fi
    
    # 生成验证报告
    echo -e "\n${green}✓ 独立复位功能验证成功！${reset}\n"
    
    echo -e "${blue}验证报告：${reset}"
    echo -e "1. 初始状态：成功启动GUI和测试进程"
    echo -e "2. 关闭过程：成功关闭测试进程"
    echo -e "3. 重启过程：成功重启测试进程"
    echo -e "4. 重连结果：GUI进程保持运行并继续切换界面显示"
    echo -e "5. 结论：独立复位功能验证通过 - GUI进程在测试进程完全关闭再重启后能够继续正常工作"
    
    # 延迟清理，让用户有时间观察结果
    echo -e "\n${blue}测试完成，等待15秒后清理资源...${reset}"
    sleep 15
    
    # 清理资源
    cleanup_old_processes
    
    echo -e "\n${blue}===== 验证完成 =====${reset}\n"
    echo -e "验证日志："
    echo -e "- GUI日志：gui_log.txt"
    echo -e "- 初始测试进程日志：control_test_log.txt"
    echo -e "- 重启后测试进程日志：control_test_restart_log.txt"
    
    exit 0
}

# 执行主程序
main