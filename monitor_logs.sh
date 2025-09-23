#!/bin/bash

# 监控日志文件脚本
echo "开始监控日志文件..."
echo "按 Ctrl+C 停止监控"

tail -f logs/test_output.log logs/gui_output.log 2>/dev/null || {
    echo "日志文件尚未生成，等待5秒后重试..."
    sleep 5
    tail -f logs/test_output.log logs/gui_output.log 2>/dev/null || {
        echo "无法访问日志文件，可能是日志配置问题"
        echo "尝试查看系统进程状态..."
        ps -ef | grep -E 'LinuxControlTest|LinuxChargerGUI'
    }
}