#!/bin/bash

# 套接字连接诊断脚本
# 功能：详细监控GUI和测试进程之间的套接字通信建立过程

# 颜色定义
green="\033[32m"
red="\033[31m"
yellow="\033[33m"
blue="\033[34m"
reset="\033[0m"

# 套接字路径
socket_path="/tmp/charger_status_socket"

# 日志文件（绝对路径，避免清理）
gui_log="/home/wqhong/arm-gui-demo/gui_diagnose.log"
test_log="/home/wqhong/arm-gui-demo/test_diagnose.log"
monitor_log="/home/wqhong/arm-gui-demo/socket_monitor.log"

# 清理旧资源
cleanup_old_resources() {
    echo -e "${blue}===== 清理旧资源 =====${reset}"
    
    # 保留日志文件，不清理
    echo -e "${green}日志文件已保留用于分析: $gui_log, $test_log, $monitor_log${reset}"
    
    # 检查并清理套接字文件
    if [ -S "$socket_path" ]; then
        echo -e "检测到残留的套接字文件 $socket_path，清理中..."
        rm -f "$socket_path"
        echo -e "${green}已清理残留的套接字文件${reset}"
    else
        echo -e "未检测到残留的套接字文件"
    fi
    
    # 清理旧进程
    echo -e "清理旧的进程..."
    
    # 终止现有的GUI进程
        gui_pid=$(pgrep -f "ArmChargerGUI")
        if [ -n "$gui_pid" ]; then
            echo -e "终止现有的GUI进程 ($gui_pid)..."
            kill -9 "$gui_pid" 2>/dev/null
            sleep 1  # 给进程时间终止
        fi
        
        # 终止现有的测试进程
        test_pid=$(pgrep -f "ArmControlTest")
        if [ -n "$test_pid" ]; then
            echo -e "终止现有的测试进程 ($test_pid)..."
            kill -9 "$test_pid" 2>/dev/null
            sleep 1  # 给进程时间终止
        fi
    
    echo -e "${green}清理旧进程完成${reset}\n"
}

# 监控套接字文件变化
monitor_socket() {
    local duration="$1"
    local log_file="$monitor_log"
    
    echo -e "${blue}\n开始监控套接字文件 $socket_path 变化 ${duration}秒...${reset}" | tee -a "$log_file"
    echo -e "时间戳 | 套接字状态 | 文件信息" | tee -a "$log_file"
    echo -e "---------------------------------------" | tee -a "$log_file"
    
    local end_time=$((SECONDS + duration))
    
    while [ $SECONDS -lt $end_time ]; do
        local timestamp=$(date +"%H:%M:%S")
        
        if [ -S "$socket_path" ]; then
            local file_info=$(ls -la "$socket_path" 2>/dev/null)
            echo -e "$timestamp | ${green}存在${reset} | $file_info" | tee -a "$log_file"
        else
            echo -e "$timestamp | ${red}不存在${reset} | -" | tee -a "$log_file"
        fi
        
        sleep 1
    done
    
    echo -e "${blue}监控结束${reset}\n"
}

# 检查进程状态
check_process_status() {
    local process_name="$1"
    local process_type="$2"
    
    if pgrep -f "$process_name" >/dev/null; then
        local pid=$(pgrep -f "$process_name")
        echo -e "${green}✓ $process_type进程($pid) 正在运行${reset}"
        return 0
    else
        echo -e "${red}✗ $process_type进程未运行${reset}"
        return 1
    fi
}

# 检查连接状态
check_connection_status() {
    echo -e "${blue}\n===== 检查连接状态 =====${reset}"
    
    # 检查套接字文件
    if [ -S "$socket_path" ]; then
        echo -e "${green}✓ 套接字文件已创建: $socket_path${reset}"
        ls -la "$socket_path"
    else
        echo -e "${red}✗ 套接字文件未创建${reset}"
    fi
    
    # 检查GUI日志中的连接信息
    if grep -q "成功连接到服务器" "$gui_log" || grep -q "已连接到测试进程" "$gui_log"; then
        echo -e "${green}✓ GUI已成功连接到测试进程${reset}"
        grep -E "成功连接到服务器|已连接到测试进程" "$gui_log"
    else
        echo -e "${yellow}⚠ GUI尚未连接到测试进程${reset}"
    fi
    
    # 检查测试日志中的连接信息
    if grep -q "GUI connected successfully" "$test_log"; then
        echo -e "${green}✓ 测试进程已成功连接到GUI${reset}"
        grep "GUI connected successfully" "$test_log"
    else
        echo -e "${yellow}⚠ 测试进程尚未连接到GUI${reset}"
    fi
    
    echo -e "${blue}======================${reset}\n"
}

# 主程序
main() {
    echo -e "${blue}===== MA35D1平台套接字连接诊断工具 =====${reset}\n"
    
    # 清理旧资源
    cleanup_old_resources
    
    echo -e "${blue}===== 第一阶段：初始连接测试 =====${reset}\n"
    
    # 1. 启动GUI进程 (使用ARM版本)
    echo -e "${blue}1. 启动GUI进程 (使用ARM版本)...${reset}"
    ./bin/ArmChargerGUI > "$gui_log" 2>&1 &
    sleep 3  # 等待GUI初始化
    
    # 检查GUI进程状态
    if ! check_process_status "ArmChargerGUI" "GUI"; then
        echo -e "${red}错误：GUI进程启动失败${reset}"
        exit 1
    fi
    
    # 2. 启动测试进程 (使用ARM版本)
    echo -e "${blue}\n2. 启动测试进程 (使用ARM版本)...${reset}"
    ./bin/ArmControlTest > "$test_log" 2>&1 &
    sleep 2  # 等待测试进程初始化
    
    # 检查测试进程状态
    if ! check_process_status "ArmControlTest" "测试"; then
        echo -e "${red}错误：测试进程启动失败${reset}"
        cleanup_old_resources
        exit 1
    fi
    
    # 3. 监控套接字和等待连接建立
    echo -e "${blue}\n3. 等待连接建立...${reset}"
    monitor_socket 10
    
    # 4. 检查初始连接状态
    check_connection_status
    
    echo -e "${blue}\n===== 第二阶段：断开重连测试 =====${reset}\n"
    
    # 关闭测试进程
    echo -e "${blue}5. 关闭测试进程...${reset}"
    test_pid=$(pgrep -f "ArmControlTest")
    if [ -n "$test_pid" ]; then
        kill -TERM "$test_pid" 2>/dev/null
        echo -e "已向测试进程($test_pid)发送终止信号"
    fi
    
    # 等待测试进程关闭
    echo -e "等待测试进程关闭..."
    local wait_count=0
    while pgrep -f "LinuxControlTest" >/dev/null && [ $wait_count -lt 5 ]; do
        echo -n "."
        sleep 1
        wait_count=$((wait_count + 1))
    done
    echo
    
    # 检查GUI是否检测到连接关闭
    echo -e "${blue}\n检查GUI是否检测到连接关闭...${reset}"
    if grep -q "检测到服务器连接关闭" "$gui_log" || grep -q "服务器连接已关闭" "$gui_log"; then
        echo -e "${green}✓ GUI检测到连接关闭${reset}"
        grep -E "检测到服务器连接关闭|服务器连接已关闭" "$gui_log"
    else
        echo -e "${yellow}⚠ GUI可能未检测到连接关闭${reset}"
    fi
    
    # 监控套接字文件状态变化（测试进程关闭后）
    echo -e "${blue}\n监控套接字文件状态变化（测试进程关闭后）...${reset}"
    monitor_socket 5
    
    # 6. 重新启动测试进程 (使用ARM版本)
    echo -e "${blue}\n6. 重新启动测试进程 (使用ARM版本)...${reset}"
    ./bin/ArmControlTest >> "$test_log" 2>&1 &
    sleep 2  # 等待测试进程初始化
    
    # 检查重启后测试进程状态
    if ! check_process_status "ArmControlTest" "重启后测试"; then
        echo -e "${red}错误：测试进程重启失败${reset}"
        cleanup_old_resources
        exit 1
    fi
    
    # 7. 监控套接字和等待重连建立
    echo -e "${blue}\n7. 等待重连建立...${reset}"
    monitor_socket 15
    
    # 8. 检查重连状态
    check_connection_status
    
    # 生成诊断报告
    echo -e "${blue}\n===== 诊断报告 =====${reset}"
    echo -e "1. 初始连接：$(if check_connection_status; then echo "${green}成功${reset}"; else echo "${red}失败${reset}"; fi)"
    echo -e "2. 断开检测：$(if grep -q "检测到服务器连接关闭" "$gui_log" || grep -q "服务器连接已关闭" "$gui_log"; then echo "${green}成功${reset}"; else echo "${yellow}未检测到${reset}"; fi)"
    echo -e "3. 重连测试：$(if check_connection_status; then echo "${green}成功${reset}"; else echo "${red}失败${reset}"; fi)"
    
    # 提供详细日志位置
    echo -e "\n${blue}详细日志：${reset}"
    echo -e "- GUI日志：$gui_log"
    echo -e "- 测试进程日志：$test_log"
    echo -e "- 套接字监控日志：$monitor_log"
    
    # 清理资源
    echo -e "\n${blue}清理资源...${reset}"
    cleanup_old_resources
    
    echo -e "${blue}\n===== 诊断完成 =====${reset}"
    echo -e "${green}日志文件已保留在: $gui_log, $test_log, $monitor_log${reset}"
    
    exit 0
}

# 执行主程序
main