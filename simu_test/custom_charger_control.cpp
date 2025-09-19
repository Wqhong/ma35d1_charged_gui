#include "charger_control_base.h"
#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>
#include <cstring>
#include <thread>
#include <chrono>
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
        }
    }
}

// 自定义业务逻辑类 - 继承基类
class CustomChargerControl : public ChargerControlBase {
public:
    // 重写run方法，添加重置连接的支持
    void run() override {
        std::cout << "Charger Control Process Started" << std::endl;

        if (m_serverFd == -1) {
            std::cerr << "Server socket not initialized. Call initialize() first." << std::endl;
            return;
        }

        m_isRunning = true;
        
        // 外层循环：控制整体运行状态
        while (m_isRunning) {
            // 检查是否需要重置连接
            if (g_needReset) {
                std::cout << "检测到重置连接标志，执行重置操作..." << std::endl;
                
                // 重置标志
                g_needReset = 0;
                
                // 保存当前运行状态
                bool wasRunning = m_isRunning;
                
                // 重置连接（不设置m_isRunning = false）
                // 关闭客户端连接
                if (m_clientFd != -1) {
                    close(m_clientFd);
                    m_clientFd = -1;
                    std::cout << "客户端连接已关闭" << std::endl;
                }
                
                // 关闭并重新创建服务器套接字
                if (m_serverFd != -1) {
                    close(m_serverFd);
                    m_serverFd = -1;
                    std::cout << "服务器套接字已关闭" << std::endl;
                }
                
                // 删除旧的套接字文件
                if (!m_socketPath.empty()) {
                    unlink(m_socketPath.c_str());
                }
                
                // 重新初始化
                if (!initialize()) {
                    std::cerr << "初始化失败，停止运行" << std::endl;
                    m_isRunning = false;
                    break;
                }
                
                std::cout << "连接重置成功" << std::endl;
                
                // 恢复运行状态
                m_isRunning = wasRunning;
            }
            
            // 接受连接
            std::cout << "Waiting for GUI connection..." << std::endl;
            m_clientFd = accept(m_serverFd, nullptr, nullptr);
            if (m_clientFd == -1) {
                // 检查是否是因为运行状态变化导致的错误
                if (!m_isRunning) {
                    std::cout << "Server is shutting down, stopping accept loop" << std::endl;
                    break;
                }
                
                // 记录错误但继续尝试
                std::cerr << "Failed to accept connection: " << strerror(errno) << std::endl;
                
                // 短暂休眠后重试
                std::this_thread::sleep_for(std::chrono::seconds(1));
                continue;
            }

            std::cout << "GUI connected successfully" << std::endl;
            
            // 内层循环：处理当前连接下的充电模拟
            while (m_isRunning && m_clientFd != -1 && !g_needReset) {
                simulateCharging();

                // 检查是否需要退出或重置
                if (!m_isRunning || m_clientFd == -1 || g_needReset) {
                    break;
                }

                std::cout << "完成一个充电周期，准备开始下一个周期..." << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(5));
            }
            
            // 如果客户端连接断开，清理资源
            if (m_clientFd != -1) {
                close(m_clientFd);
                m_clientFd = -1;
                std::cout << "GUI connection closed, waiting for new connection..." << std::endl;
            }
        }
    }

protected:
    // 实现状态变化处理方法 - 保持与LinuxControlTest一致的黑盒行为
    void processStateChange(const StatusMessage& status) override {
        // 不输出额外的业务逻辑日志，保持黑盒行为与LinuxControlTest一致
    }

    // 重写模拟充电过程方法 - 保持与LinuxControlTest一致
    void simulateCharging() override {
        // 直接调用基类方法，不添加额外的日志输出
        ChargerControlBase::simulateCharging();
    }

private:
    // 保持空的私有部分，与LinuxControlTest保持一致的黑盒行为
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