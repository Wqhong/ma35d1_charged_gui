#!/bin/bash

# 清理脚本 - 终止所有残留的GUI和测试进程

# 终止所有GUI进程
for pid in $(pgrep -f "ArmChargerGUI|LinuxChargerGUI"); do
    echo "终止GUI进程: $pid"
    kill -9 "$pid" 2>/dev/null
    sleep 0.5
    echo "已终止GUI进程: $pid"
done

# 终止所有测试进程
for pid in $(pgrep -f "ArmControlTest|LinuxControlTest"); do
    echo "终止测试进程: $pid"
    kill -9 "$pid" 2>/dev/null
    sleep 0.5
    echo "已终止测试进程: $pid"
done

# 检查是否有残留进程
gui_residual=$(pgrep -f "ArmChargerGUI|LinuxChargerGUI")
test_residual=$(pgrep -f "ArmControlTest|LinuxControlTest")

if [ -z "$gui_residual" ] && [ -z "$test_residual" ]; then
    echo -e "\n✅ 所有残留进程已成功清理"
else
    echo -e "\n⚠ 清理后仍有残留进程:\nGUI: $gui_residual\n测试: $test_residual"
fi