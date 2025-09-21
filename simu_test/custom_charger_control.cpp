#include "charger_control_base.h"
#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>
#include <cstring>
#include <thread>
#include <chrono>
#include <fcntl.h>  // 添加fcntl相关头文件
#include <sys/select.h>  // 添加select相关头文件
#include "charger_control_base.h"

// 全局实例指针，用于信号处理
ChargerControlBase* g_chargerControl = nullptr;

// 全局标志，用于表示是否需要重置连接
volatile sig_atomic_t g_needReset = 0;

// 信号处理函数
void signalHandler(int signal) {
    if (signal == SIGHUP) {
        std::cout << "接收到SIGHUP信号：" << signal << "，标记需要重置连接..." << std::endl;
        // 在信号处理函数中只设置标志，不执行复杂操作
        g_needReset = 1;
    } else {
        std::cout << "接收到信号：" << signal << "，正在退出程序..." << std::endl;
        if (g_chargerControl) {
            g_chargerControl->stop();
            // 强制终止进程，确保能够及时退出
            exit(0);
        } else {
            // 如果控制对象不存在，直接退出
            exit(0);
        }
    }
}

// 自定义业务逻辑类 - 继承基类
class CustomChargerControl : public ChargerControlBase {
public:
    // 重写run方法，添加重置连接和自动重新初始化支持
    void run() override {
        std::cout << "[INFO] Charger Control Process Started" << std::endl;

        m_isRunning = true;
        
        // 外层循环：控制整体运行状态
        while (m_isRunning) {
            // 首先确保套接字已初始化
            if (m_serverFd == -1) {
                std::cerr << "[ERROR] Server socket not initialized. Attempting to initialize..." << std::endl;
                if (!initialize()) {
                    std::cerr << "[ERROR] Failed to initialize socket, retrying in 2 seconds..." << std::endl;
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                    continue;
                }
            }
            
            // 检查是否需要重置连接
            if (g_needReset) {
                std::cout << "[INFO] 检测到重置连接标志，执行重置操作..." << std::endl;
                
                // 重置标志
                g_needReset = 0;
                
                // 保存当前运行状态
                bool wasRunning = m_isRunning;
                
                // 重置连接
                cleanup();
                
                // 重新初始化
                if (!initialize()) {
                    std::cerr << "[ERROR] 初始化失败，停止运行" << std::endl;
                    m_isRunning = false;
                    break;
                }
                
                std::cout << "[SUCCESS] 连接重置成功" << std::endl;
                
                // 恢复运行状态
                m_isRunning = wasRunning;
            }
            
            // 接受连接前检查套接字文件是否存在
            if (access(m_socketPath.c_str(), F_OK) != 0) {
                std::cerr << "[CRITICAL] Socket file does not exist before accept! Attempting to reinitialize..." << std::endl;
                
                // 保存当前运行状态
                bool wasRunning = m_isRunning;
                
                // 清理旧的套接字资源
                cleanup();
                
                // 恢复运行状态
                m_isRunning = wasRunning;
                
                // 重新初始化套接字
                if (!initialize()) {
                    std::cerr << "[ERROR] Failed to reinitialize socket, retrying in 2 seconds..." << std::endl;
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                    continue;
                }
                
                std::cout << "[SUCCESS] Socket reinitialized successfully" << std::endl;
                continue; // 重新开始循环，再次检查
            }
            
            // 接受连接
            std::cout << "[INFO] Waiting for GUI connection on socket: " << m_socketPath << std::endl;
            
            // 尝试接受连接
            m_clientFd = accept(m_serverFd, nullptr, nullptr);
            
            if (m_clientFd == -1) {
                // 检查是否是因为运行状态变化导致的错误
                if (!m_isRunning) {
                    std::cout << "[INFO] Server is shutting down, stopping accept loop" << std::endl;
                    break;
                }
                
                // 详细的错误处理
                int err = errno;
                std::cerr << "[ERROR] Failed to accept connection: " << strerror(err) << " (errno: " << err << ")" << std::endl;
                
                // 特殊处理各种可能的错误
                bool needReinitialize = false;
                
                // 套接字文件不存在或被删除
                if (err == ENOENT || err == ECONNABORTED || err == EBADF) {
                    std::cerr << "[CRITICAL] Socket error indicates file issue, attempting to reinitialize..." << std::endl;
                    needReinitialize = true;
                }
                
                // 即使错误信息是"Success"，如果返回-1，也视为需要重新初始化
                if (err == 0) {
                    std::cerr << "[CRITICAL] Unexpected accept() failure with Success error!" << std::endl;
                    needReinitialize = true;
                }
                
                if (needReinitialize) {
                    // 清理旧的套接字资源
                    cleanup();
                    
                    // 重新初始化套接字
                    if (!initialize()) {
                        std::cerr << "[ERROR] Failed to reinitialize socket, retrying in 2 seconds..." << std::endl;
                    } else {
                        std::cout << "[SUCCESS] Socket reinitialized successfully" << std::endl;
                    }
                }
                
                // 短暂休眠后重试
                std::this_thread::sleep_for(std::chrono::seconds(1));
                continue;
            }

            std::cout << "[SUCCESS] GUI connected successfully, client file descriptor: " << m_clientFd << std::endl;
            
            // 内层循环：处理当前连接下的充电模拟
            while (m_isRunning && m_clientFd != -1 && !g_needReset) {
                simulateCharging();

                // 检查是否需要退出或重置
                if (!m_isRunning || m_clientFd == -1 || g_needReset) {
                    break;
                }

                std::cout << "[INFO] 完成一个充电周期，准备开始下一个周期..." << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(5));
            }
            
            // 如果客户端连接断开，清理资源
            if (m_clientFd != -1) {
                close(m_clientFd);
                m_clientFd = -1;
                std::cout << "[INFO] GUI connection closed, waiting for new connection..." << std::endl;
            }
        }
    }

protected:
    // 实现状态变化处理方法 - 保持与LinuxControlTest一致的黑盒行为
    void processStateChange(const StatusMessage& status) override {
        // 不输出额外的业务逻辑日志，保持黑盒行为与LinuxControlTest一致
    }

    // 重写模拟充电过程方法 - 实现可中断的休眠机制
    void simulateCharging() override {
        StatusMessage status;
        status.gunId = 0;  // 初始为未连接状态
        status.current = 0.0f;
        status.voltage = 0.0f;
        status.chargingTime = 0;

        // 1. 待机状态 - 充电枪未连接
        if (!m_isRunning) return;
        status.state = AppState::Standby;  // 待机状态
        status.batteryLevel = 20.0f;
        sendStatus(status);
        std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%，充电枪未连接" << std::endl;
        
        // 可中断的休眠 - 分多次小休眠检查运行状态
        if (!sleepInterrupted(5)) return;

        // 2. 启动中状态 - 设置充电枪已连接
        if (!m_isRunning) return;
        status.state = AppState::Starting;  // 启动中状态
        status.gunId = 1;  // 充电枪已连接
        sendStatus(status);
        std::cout << "发送启动中状态数据：充电枪已连接" << std::endl;
        
        // 可中断的休眠
        if (!sleepInterrupted(3)) return;

        // 3. 充电中状态 - 逐步增加电量
        if (!m_isRunning) return;
        status.state = AppState::Charging;  // 充电中状态
        status.current = 15.8f;
        status.voltage = 388.0f;

        // 电量增长提速10倍，从每次1%改为每次10%
        for (float level = 21.0f; level <= 100.0f && m_isRunning; level += 10.0f) {
            status.batteryLevel = level;
            status.chargingTime += 10;
            sendStatus(status);
            std::cout << "发送充电中状态数据：电量=" << status.batteryLevel << "%，电流=" << status.current << "A，电压=" << status.voltage << "V，充电时间=" << status.chargingTime << "分钟" << std::endl;
            
            // 可中断的休眠
            if (!sleepInterrupted(1)) break;
        }

        // 4. 充电完成状态
        if (!m_isRunning) return;
        status.state = AppState::Charged;  // 充电完成状态
        sendStatus(status);
        std::cout << "发送充电完成状态数据：电量=" << status.batteryLevel << "%" << std::endl;
        
        // 可中断的休眠
        if (!sleepInterrupted(5)) return;
    }

private:
    // 实现可中断的休眠机制
    bool sleepInterrupted(int seconds) {
        for (int i = 0; i < seconds && m_isRunning; ++i) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        return m_isRunning; // 如果m_isRunning为false，说明被中断了
    }
};

// 主函数
int main() {
    // 创建自定义充电控制实例
    CustomChargerControl chargerControl;

    // 设置全局指针，用于信号处理
    g_chargerControl = &chargerControl;

    // 注册信号处理函数
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    signal(SIGHUP, signalHandler);

    std::cout << "Charger Control Test Process Started" << std::endl;

    // 初始化
    if (!chargerControl.initialize()) {
        std::cerr << "初始化失败" << std::endl;
        return 1;
    }

    // 运行
    chargerControl.run();

    // 清理
    chargerControl.cleanup();

    return 0;
}