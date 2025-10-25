#!/bin/bash

# 启动脚本：按照正确的顺序启动测试进程和GUI进程

# 进入项目根目录
cd "$(dirname "$0")/.."
PROJECT_ROOT="$(pwd)"
BIN_DIR="${PROJECT_ROOT}/bin"

# 检查可执行文件是否存在
if [ ! -f "${BIN_DIR}/LinuxControlTest" ]; then
    echo "错误：测试进程可执行文件不存在：${BIN_DIR}/LinuxControlTest"
    exit 1
fi

if [ ! -f "${BIN_DIR}/LinuxChargerGUI" ]; then
    echo "错误：GUI进程可执行文件不存在：${BIN_DIR}/LinuxChargerGUI"
    exit 1
fi

# 首先检查是否有已经运行的进程并杀死它们
existing_test_pid=$(pgrep LinuxControlTest)
existing_gui_pid=$(pgrep LinuxChargerGUI)

if [ -n "${existing_test_pid}" ]; then
    echo "杀死已存在的测试进程（PID: ${existing_test_pid}）"
    kill -9 "${existing_test_pid}" 2>/dev/null
    sleep 1
fi

if [ -n "${existing_gui_pid}" ]; then
    echo "杀死已存在的GUI进程（PID: ${existing_gui_pid}）"
    kill -9 "${existing_gui_pid}" 2>/dev/null
    sleep 1
fi

# 1. 启动测试进程
echo "正在启动测试进程..."
${BIN_DIR}/LinuxControlTest &
TEST_PID=$!

echo "测试进程已启动（PID: ${TEST_PID}）"

# 2. 等待测试进程初始化完成并创建UNIX域套接字
echo "等待测试进程初始化（5秒）..."
sleep 5

# 3. 启动GUI进程
if ps -p ${TEST_PID} > /dev/null; then
    echo "正在启动GUI进程..."
    ${BIN_DIR}/LinuxChargerGUI &
    GUI_PID=$!
    echo "GUI进程已启动（PID: ${GUI_PID}）"
    echo ""
    echo "==================================================="
    echo "应用已成功启动！请查看GUI界面是否正常显示和响应状态更新。"
    echo "若要停止应用，请运行以下命令："
    echo "  kill -9 ${TEST_PID} ${GUI_PID}"
    echo ""
    echo "注意：GUI进程和测试进程将在脚本运行开始45秒后自动终止"
    echo "==================================================="
    
    # 记录脚本开始时间
    START_TIME=$(date +%s)
    
    # 创建后台进程，45秒后自动杀死GUI进程和测试进程
    (sleep 45; 
     # 终止GUI进程
     if ps -p ${GUI_PID} > /dev/null; then
         echo "[自动终止] 45秒时间已到，正在终止GUI进程（PID: ${GUI_PID}）"
         kill -9 ${GUI_PID} 2>/dev/null
         echo "[自动终止] GUI进程已成功终止"
     else
         echo "[自动终止] GUI进程（PID: ${GUI_PID}）已经不存在"
     fi
     
     # 终止测试进程
     if ps -p ${TEST_PID} > /dev/null; then
         echo "[自动终止] 正在终止测试进程（PID: ${TEST_PID}）"
         kill -9 ${TEST_PID} 2>/dev/null
         echo "[自动终止] 测试进程已成功终止"
     else
         echo "[自动终止] 测试进程（PID: ${TEST_PID}）已经不存在"
     fi
    ) &
    
    # 保存自动终止进程的PID，便于管理
    AUTO_KILL_PID=$!
    echo "[自动终止] 已设置自动终止计时器，45秒后执行（PID: ${AUTO_KILL_PID}）"
else
    echo "错误：测试进程启动失败，请检查日志。"
    exit 1
fi