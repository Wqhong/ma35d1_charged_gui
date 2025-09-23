#!/bin/bash

# 统一启动脚本 - 确保先启动测试进程，再启动GUI进程

# 清理残留进程和套接字文件
SOCKET_PATH="/tmp/charger_status_socket"

# 检查并清理套接字文件
echo "[清理阶段] 检查并清理残留的套接字文件..."
if [ -e "$SOCKET_PATH" ]; then
    echo "  发现残留套接字文件，正在清理..."
    rm -f "$SOCKET_PATH"
fi

# 检查并终止残留进程
echo "[清理阶段] 检查并终止残留进程..."
TEST_PID=$(ps aux | grep "LinuxControlTest" | grep -v grep | awk '{print $2}')
GUI_PID=$(ps aux | grep "LinuxChargerGUI" | grep -v grep | awk '{print $2}')

if [ -n "$TEST_PID" ]; then
    echo "  发现残留测试进程(PID: $TEST_PID)，正在终止..."
    kill -9 $TEST_PID
fi

if [ -n "$GUI_PID" ]; then
    echo "  发现残留GUI进程(PID: $GUI_PID)，正在终止..."
    kill -9 $GUI_PID
fi

# 创建日志目录
mkdir -p logs

# 启动测试进程
echo "[启动阶段] 启动测试进程..."
./bin/LinuxControlTest > logs/test_output.log 2>&1 &
TEST_PID=$!
echo "  测试进程已启动 (PID: $TEST_PID)"

# 等待测试进程创建套接字文件
echo "[等待阶段] 等待测试进程创建套接字文件..."
MAX_WAIT=10  # 最大等待10秒
WAIT_COUNT=0

while [ ! -e "$SOCKET_PATH" ] && [ $WAIT_COUNT -lt $MAX_WAIT ]; do
    sleep 1
    WAIT_COUNT=$((WAIT_COUNT + 1))
    echo "  等待中... ($WAIT_COUNT/$MAX_WAIT)"
	done

if [ ! -e "$SOCKET_PATH" ]; then
    echo "[错误] 测试进程未能在指定时间内创建套接字文件！"
    echo "  查看测试进程日志: logs/test_output.log"
    # 终止测试进程
    if [ -n "$TEST_PID" ] && kill -0 $TEST_PID 2>/dev/null; then
        kill -9 $TEST_PID
    fi
    exit 1
fi

echo "  套接字文件已创建: $SOCKET_PATH"

# 启动GUI进程
echo "[启动阶段] 启动GUI进程..."
./bin/LinuxChargerGUI > logs/gui_output.log 2>&1 &
GUI_PID=$!
echo "  GUI进程已启动 (PID: $GUI_PID)"

# 监控进程状态
echo "[监控阶段] 进程状态监控已启动..."
echo "  测试进程 PID: $TEST_PID"
echo "  GUI进程 PID: $GUI_PID"
echo "  查看日志: logs/test_output.log 和 logs/gui_output.log"
echo "  按 Ctrl+C 退出监控"

# 监控进程状态
while true; do
    # 检查测试进程是否存活
    if ! kill -0 $TEST_PID 2>/dev/null; then
        echo "[错误] 测试进程已终止！"
        break
    fi
    
    # 检查GUI进程是否存活
    if ! kill -0 $GUI_PID 2>/dev/null; then
        echo "[错误] GUI进程已终止！"
        break
    fi
    
    # 检查套接字文件是否存在
    if [ ! -e "$SOCKET_PATH" ]; then
        echo "[错误] 套接字文件已不存在！"
        break
    fi
    
    sleep 2
	done

# 清理进程
echo "[清理阶段] 正在终止进程..."

if [ -n "$TEST_PID" ] && kill -0 $TEST_PID 2>/dev/null; then
    kill -9 $TEST_PID
fi

if [ -n "$GUI_PID" ] && kill -0 $GUI_PID 2>/dev/null; then
    kill -9 $GUI_PID
fi

# 清理套接字文件
if [ -e "$SOCKET_PATH" ]; then
    rm -f "$SOCKET_PATH"
fi

echo "[完成] 所有进程已终止，资源已清理"