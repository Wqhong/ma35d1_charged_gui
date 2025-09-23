#!/bin/bash

# 测试黑屏问题的脚本

# 清理函数
cleanup() {
    echo "[清理] 终止所有相关进程..."
    killall -9 LinuxChargerGUI LinuxControlTest 2>/dev/null
    echo "[清理] 删除套接字文件..."
    rm -f /tmp/charger_status_socket 2>/dev/null
    echo "[清理] 清理日志文件..."
    rm -f logs/* 2>/dev/null
    mkdir -p logs
}

# 等待函数
wait_for() {
    local condition=$1
    local timeout=$2
    local interval=1
    local elapsed=0
    
    echo "等待 $condition (超时: $timeout 秒)"
    while [ $elapsed -lt $timeout ]; do
        if eval $condition; then
            echo "条件满足: $condition"
            return 0
        fi
        sleep $interval
        elapsed=$((elapsed + interval))
        echo "等待中... ($elapsed/$timeout)"
    done
    echo "等待超时: $condition"
    return 1
}

# 场景1: 直接启动GUI进程
test_scene1() {
    echo "\n============= 测试场景1: 直接启动GUI进程 ============="
    cleanup
    
    echo "[场景1] 启动GUI进程..."
    ./bin/LinuxChargerGUI > logs/gui_scene1.log 2>&1 &
    GUI_PID=$!
    echo "[场景1] GUI进程已启动 (PID: $GUI_PID)"
    
    # 等待GUI进程初始化
    sleep 5
    
    echo "[场景1] 检查GUI进程状态..."
    if ps -p $GUI_PID > /dev/null; then
        echo "[场景1] GUI进程仍在运行"
        echo "[场景1] 查看日志文件: logs/gui_scene1.log"
        tail -n 20 logs/gui_scene1.log
    else
        echo "[场景1] GUI进程已退出"
    fi
    
    echo "[场景1] 测试完成，按Enter继续..."
    read
}

# 场景2: 先启动GUI进程，再启动测试进程
test_scene2() {
    echo "\n============= 测试场景2: 先启动GUI进程，再启动测试进程 ============="
    cleanup
    
    echo "[场景2] 启动GUI进程..."
    ./bin/LinuxChargerGUI > logs/gui_scene2.log 2>&1 &
    GUI_PID=$!
    echo "[场景2] GUI进程已启动 (PID: $GUI_PID)"
    
    # 等待GUI进程初始化
    sleep 3
    
    echo "[场景2] 启动测试进程..."
    ./bin/LinuxControlTest > logs/test_scene2.log 2>&1 &
    TEST_PID=$!
    echo "[场景2] 测试进程已启动 (PID: $TEST_PID)"
    
    # 等待进程间通信建立
    wait_for "[ -e /tmp/charger_status_socket ]" 10
    
    # 等待状态变化
    sleep 10
    
    echo "[场景2] 检查进程状态..."
    echo "GUI进程: $(ps -p $GUI_PID > /dev/null && echo "运行中" || echo "已退出")"
    echo "测试进程: $(ps -p $TEST_PID > /dev/null && echo "运行中" || echo "已退出")"
    
    echo "[场景2] 查看GUI日志..."
    tail -n 20 logs/gui_scene2.log
    
    echo "[场景2] 查看测试进程日志..."
    tail -n 20 logs/test_scene2.log
    
    echo "[场景2] 测试完成，按Enter继续..."
    read
}

# 场景3: 先启动测试进程，再启动GUI进程
test_scene3() {
    echo "\n============= 测试场景3: 先启动测试进程，再启动GUI进程 ============="
    cleanup
    
    echo "[场景3] 启动测试进程..."
    ./bin/LinuxControlTest > logs/test_scene3.log 2>&1 &
    TEST_PID=$!
    echo "[场景3] 测试进程已启动 (PID: $TEST_PID)"
    
    # 等待测试进程创建套接字文件
    wait_for "[ -e /tmp/charger_status_socket ]" 10
    
    echo "[场景3] 启动GUI进程..."
    ./bin/LinuxChargerGUI > logs/gui_scene3.log 2>&1 &
    GUI_PID=$!
    echo "[场景3] GUI进程已启动 (PID: $GUI_PID)"
    
    # 等待状态变化
    sleep 10
    
    echo "[场景3] 检查进程状态..."
    echo "GUI进程: $(ps -p $GUI_PID > /dev/null && echo "运行中" || echo "已退出")"
    echo "测试进程: $(ps -p $TEST_PID > /dev/null && echo "运行中" || echo "已退出")"
    
    echo "[场景3] 查看GUI日志..."
    tail -n 20 logs/gui_scene3.log
    
    echo "[场景3] 查看测试进程日志..."
    tail -n 20 logs/test_scene3.log
    
    echo "[场景3] 测试完成，按Enter继续..."
    read
}

# 主函数
main() {
    echo "黑屏问题测试脚本"
    echo "=================="
    
    # 确保可执行文件存在
    if [ ! -f ./bin/LinuxChargerGUI ] || [ ! -f ./bin/LinuxControlTest ]; then
        echo "错误: 无法找到可执行文件，请先构建项目"
        exit 1
    fi
    
    # 创建日志目录
    mkdir -p logs
    
    # 执行所有测试场景
    test_scene1
    test_scene2
    test_scene3
    
    # 清理资源
    echo "\n[完成] 执行最终清理..."
    cleanup
    echo "[完成] 所有测试场景已完成"
}

# 执行主函数
main