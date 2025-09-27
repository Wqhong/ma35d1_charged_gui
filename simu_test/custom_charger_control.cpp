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
#include <string>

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
    CustomChargerControl() : m_testGunId(1) {}
    
    // 设置要测试的充电枪ID
    void setTestGunId(int gunId) {
        if (gunId == 1 || gunId == 2) {
            m_testGunId = gunId;
            std::cout << "设置测试充电枪ID为：" << m_testGunId << std::endl;
        } else {
            std::cerr << "无效的充电枪ID，必须是1或2，默认使用1" << std::endl;
            m_testGunId = 1;
        }
    }
    
    // 重写run方法，添加重置连接的支持
    void run() override {
        std::cout << "Charger Control Process Started" << std::endl;
        std::cout << "当前测试充电枪ID：" << m_testGunId << std::endl;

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

            // 设置套接字为非阻塞模式，避免accept()阻塞导致无法退出
            int flags = fcntl(m_serverFd, F_GETFL, 0);
            fcntl(m_serverFd, F_SETFL, flags | O_NONBLOCK);

            // 使用select监听套接字，设置超时时间，使程序能够响应退出信号
            fd_set read_fds;
            FD_ZERO(&read_fds);
            FD_SET(m_serverFd, &read_fds);

            struct timeval timeout;
            timeout.tv_sec = 1; // 1秒超时
            timeout.tv_usec = 0;

            int select_result = select(m_serverFd + 1, &read_fds, NULL, NULL, &timeout);

            if (select_result > 0 && FD_ISSET(m_serverFd, &read_fds)) {
                m_clientFd = accept(m_serverFd, nullptr, nullptr);
            }

            // 恢复阻塞模式
            fcntl(m_serverFd, F_SETFL, flags);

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

    // 重写模拟充电过程方法 - 实现可中断的休眠机制
    void simulateCharging() override {
        StatusMessage status;
        status.current = 0.0f;
        status.voltage = 0.0f;
        status.chargingTime = 0;
        status.batteryLevel = 0.0f;

        // 使用配置的充电枪ID进行测试
        status.gunId = m_testGunId;
        std::cout << "使用充电枪ID：" << status.gunId << " 进行测试" << std::endl;

        // 注释掉设置充电枪B初始状态的代码，让GUI进程自己初始化充电枪状态
        // 保留正常的状态循环切换逻辑

        // 1. 待机状态
        if (!m_isRunning) return;
        status.state = AppState::Standby;  // 待机状态
        status.batteryLevel = 20.0f;
        // 使用正确的枚举值
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::CONNECTED);
        sendStatus(status);
        std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;

        // 可中断的休眠 - 分多次小休眠检查运行状态
        if (!sleepInterrupted(5)) return;

        // 2. 启动中状态
        if (!m_isRunning) return;
        status.state = AppState::Starting;  // 启动中状态
        sendStatus(status);
        std::cout << "发送启动中状态数据" << std::endl;

        // 可中断的休眠
        if (!sleepInterrupted(3)) return;

        // 3. 充电中状态 - 逐步增加电量
        if (!m_isRunning) return;
        status.state = AppState::Charging;  // 充电中状态
        status.current = 15.8f;
        status.voltage = 388.0f;
        // 使用正确的枚举值
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::CHARGING);
        for (float level = 20.0f; level <= 100.0f && m_isRunning; level += 5.0f) {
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
        // 使用正确的枚举值
        status.gunState = static_cast<int>(ChargerDataTypes::GunState::CHARGED);
        sendStatus(status);
        std::cout << "发送充电完成状态数据：电量=" << status.batteryLevel << "%" << std::endl;

        // 可中断的休眠
        if (!sleepInterrupted(5)) return;
    }

private:
    int m_testGunId;  // 要测试的充电枪ID，默认为1
    
    // 实现可中断的休眠机制
    bool sleepInterrupted(int seconds) {
        for (int i = 0; i < seconds && m_isRunning; ++i) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        return m_isRunning; // 如果m_isRunning为false，说明被中断了
    }
};

// 主函数
int main(int argc, char* argv[]) {
    // 创建自定义充电控制实例
    CustomChargerControl chargerControl;

    // 设置全局指针，用于信号处理
    g_chargerControl = &chargerControl;

    // 注册信号处理函数
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    signal(SIGHUP, signalHandler);

    // 解析命令行参数，设置要测试的充电枪ID
    if (argc > 1) {
        try {
            int gunId = std::stoi(argv[1]);
            chargerControl.setTestGunId(gunId);
        } catch (const std::invalid_argument& e) {
            std::cerr << "无效的充电枪ID参数：" << argv[1] << std::endl;
            std::cerr << "用法：" << argv[0] << " [1|2]" << std::endl;
            std::cerr << "默认使用充电枪1" << std::endl;
        }
    }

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