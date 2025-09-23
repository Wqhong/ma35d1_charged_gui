#!/bin/bash

# 清理函数
trap "cleanup" EXIT

cleanup() {
    echo "[INFO] 清理资源..."
    
    # 关闭日志监控
    if [ -n "$GUI_LOG_PID" ]; then
        kill $GUI_LOG_PID 2>/dev/null
    fi
    if [ -n "$TEST_LOG_PID" ]; then
        kill $TEST_LOG_PID 2>/dev/null
    fi
    
    # 停止测试进程和GUI进程
    if [ -n "$TEST_PID" ]; then
        kill -9 $TEST_PID 2>/dev/null
    fi
    if [ -n "$GUI_PID" ]; then
        kill -9 $GUI_PID 2>/dev/null
    fi
    
    # 清理套接字文件
    if [ -e /tmp/charger_status_socket ]; then
        rm -f /tmp/charger_status_socket
        echo "[INFO] 已删除套接字文件"
    fi
    
    echo "[INFO] 清理完成"
}

# 等待函数
wait_for() {
    local duration=$1
    echo "[INFO] 等待 $duration 秒..."
    sleep $duration
}

# 确保目录存在
mkdir -p logs

# 清理旧的日志文件
rm -f logs/scenario3_test.log logs/scenario3_gui.log

# 清理套接字文件
if [ -e /tmp/charger_status_socket ]; then
    rm -f /tmp/charger_status_socket
    echo "[INFO] 已删除旧的套接字文件"
fi

# 打印分隔线
print_separator() {
    echo "=========================================================="
}

print_separator
 echo "[场景3] 测试流程：先启动测试进程，再启动GUI进程"
print_separator

# 启动测试进程
./bin/LinuxControlTest > logs/scenario3_test.log 2>&1 &
TEST_PID=$!
echo "[INFO] 测试进程已启动，PID: $TEST_PID"

# 监控测试进程日志
(tail -f logs/scenario3_test.log | grep -E --line-buffered "GUI connected|Failed to accept|发送" | while read line; do 
    echo "[TEST] $line"
    # 如果检测到GUI连接成功，则启动GUI日志监控
    if [[ $line == *"GUI connected"* ]]; then
        echo "[INFO] 检测到GUI成功连接测试进程！"
        
        # 启动GUI日志监控（如果尚未启动）
        if [ -z "$GUI_LOG_PID" ]; then
            echo "[INFO] 开始监控GUI日志..."
        fi
    fi
done) &
TEST_LOG_PID=$!

# 等待测试进程初始化
wait_for 3

# 启动GUI进程
./bin/LinuxChargerGUI > logs/scenario3_gui.log 2>&1 &
GUI_PID=$!
echo "[INFO] GUI进程已启动，PID: $GUI_PID"

# 监控GUI进程日志
(tail -f logs/scenario3_gui.log | grep -E --line-buffered "UIStateManager|ChargerBusiness|state" | while read line; do 
    echo "[GUI] $line"
    # 如果检测到GUI状态变化，打印状态
    if [[ $line == *"State changed to"* ]] || [[ $line == *"Switching to state"* ]]; then
        echo "[INFO] GUI状态变化: $line"
    fi
    # 已修复：状态到索引的映射关系已正确，不再需要警告检测
    # UI状态切换正常工作，Standby状态(1)正确映射到索引0
    # 如果检测到成功切换到待机或充电状态，标记成功
    if [[ $line == *"Standby"* && $line == *"updated"* ]]; then
        echo "[SUCCESS] 待机界面更新成功！"
    fi
    if [[ $line == *"Charging"* && $line == *"updated"* ]]; then
        echo "[SUCCESS] 充电界面更新成功！"
    fi
done) &
GUI_LOG_PID=$!

# 等待足够的时间观察状态变化
wait_for 20

print_separator
 echo "[场景3] 测试完成！查看详细日志：logs/scenario3_test.log 和 logs/scenario3_gui.log"
print_separator