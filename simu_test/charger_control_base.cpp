#include "charger_control_base.h" 
#include <thread> 
#include <chrono> 
#include <cstring> 
#include <sys/socket.h> 
#include <sys/un.h> 
#include <unistd.h> 
#include <fcntl.h> 
#include <errno.h> 
#include <iostream> 
#include <fstream> 

// 定义消息类型枚举，与GUI端保持一致
enum class MessageType {
    HEARTBEAT = 0,
    STATUS = 1,
    COMMAND = 2
};

// 定义消息头结构体，与GUI端保持一致
typedef struct {
    MessageType type;       // 消息类型
    size_t payloadSize;     // 有效载荷大小
} MessageHeader;


ChargerControlBase::ChargerControlBase() :
    m_serverFd(-1),
    m_clientFd(-1),
    m_isRunning(false) {
}

ChargerControlBase::~ChargerControlBase() {
    cleanup();
}

bool ChargerControlBase::initialize(const std::string& socketPath) {
    m_socketPath = socketPath;
    std::cout << "[DEBUG] Starting socket initialization with path: " << m_socketPath << std::endl;
    
    // 检查目录权限
    std::string socketDir = "/tmp";
    if (access(socketDir.c_str(), F_OK | R_OK | W_OK | X_OK) != 0) {
        std::cerr << "[ERROR] Cannot access directory " << socketDir << ": " << strerror(errno) << std::endl;
        return false;
    }
    std::cout << "[DEBUG] Directory " << socketDir << " access check passed" << std::endl;

    // 创建UNIX域套接字
    m_serverFd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (m_serverFd == -1) {
        std::cerr << "[ERROR] Failed to create socket: " << strerror(errno) << std::endl;
        return false;
    }
    std::cout << "[DEBUG] Socket created successfully, file descriptor: " << m_serverFd << std::endl;

    // 设置套接字为非阻塞模式，有助于调试
    int flags = fcntl(m_serverFd, F_GETFL, 0);
    if (flags == -1) {
        std::cerr << "[ERROR] Failed to get socket flags: " << strerror(errno) << std::endl;
    } else {
        if (fcntl(m_serverFd, F_SETFL, flags | O_NONBLOCK) == -1) {
            std::cerr << "[ERROR] Failed to set socket non-blocking: " << strerror(errno) << std::endl;
        } else {
            std::cout << "[DEBUG] Socket set to non-blocking mode" << std::endl;
        }
    }

    // 设置套接字地址
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, m_socketPath.c_str(), sizeof(addr.sun_path) - 1);
    std::cout << "[DEBUG] Socket address set: family=AF_UNIX, path=" << addr.sun_path << std::endl;

    // 移除已存在的套接字文件
    if (unlink(addr.sun_path) != 0) {
        if (errno == ENOENT) {
            std::cout << "[DEBUG] No existing socket file to remove" << std::endl;
        } else {
            std::cerr << "[WARNING] Failed to unlink existing socket file: " << strerror(errno) << std::endl;
            // 即使移除失败也继续，因为可能文件不存在或有其他原因
        }
    } else {
        std::cout << "[DEBUG] Removed existing socket file" << std::endl;
    }

    // 绑定套接字
    if (bind(m_serverFd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        std::cerr << "[ERROR] Failed to bind socket: " << strerror(errno) << std::endl;
        std::cerr << "[ERROR] Check if path " << addr.sun_path << " is accessible" << std::endl;
        close(m_serverFd);
        m_serverFd = -1;
        return false;
    }
    std::cout << "[DEBUG] Socket bound successfully" << std::endl;

    // 监听连接
    if (listen(m_serverFd, 1) == -1) {
        std::cerr << "[ERROR] Failed to listen on socket: " << strerror(errno) << std::endl;
        close(m_serverFd);
        m_serverFd = -1;
        return false;
    }
    std::cout << "[DEBUG] Socket listening for connections" << std::endl;

    std::cout << "[SUCCESS] Charger control initialized successfully, listening on socket: " << m_socketPath << std::endl;
    
    // 检查套接字文件是否存在
    if (access(m_socketPath.c_str(), F_OK) != 0) {
        std::cerr << "[CRITICAL] Socket file was not created after initialization: " << strerror(errno) << std::endl;
    } else {
        std::cout << "[DEBUG] Socket file exists after initialization" << std::endl;
    }
    
    // 创建一个简单的状态文件，记录套接字文件的状态
    std::ofstream statusFile("/tmp/charger_control_status.txt");
    if (statusFile.is_open()) {
        statusFile << "Socket Path: " << m_socketPath << std::endl;
        statusFile << "Socket Created: " << (access(m_socketPath.c_str(), F_OK) == 0 ? "Yes" : "No") << std::endl;
        statusFile.close();
        std::cout << "[DEBUG] Status file created at /tmp/charger_control_status.txt" << std::endl;
    }
    
    return true;
}

void ChargerControlBase::run() {
    std::cout << "[INFO] Charger Control Process Started" << std::endl;

    if (m_serverFd == -1) {
        std::cerr << "[ERROR] Server socket not initialized. Call initialize() first." << std::endl;
        return;
    }

    m_isRunning = true;
    
    // 外层循环：控制整体运行状态
    while (m_isRunning) {
        // 接受连接前检查套接字文件是否存在
        if (access(m_socketPath.c_str(), F_OK) != 0) {
            std::cerr << "[CRITICAL] Socket file does not exist before accept! Attempting to reinitialize..." << std::endl;
            
            // 清理旧的套接字资源
            cleanup();
            
            // 重新初始化套接字
            if (!initialize(m_socketPath)) {
                std::cerr << "[ERROR] Failed to reinitialize socket, retrying in 2 seconds..." << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(2));
                continue;
            }
            
            std::cout << "[SUCCESS] Socket reinitialized successfully" << std::endl;
        }
        
        // 接受连接
        std::cout << "[INFO] Waiting for GUI connection on socket: " << m_socketPath << std::endl;
        m_clientFd = accept(m_serverFd, nullptr, nullptr);
        if (m_clientFd == -1) {
            // 检查是否是因为运行状态变化导致的错误
            if (!m_isRunning) {
                std::cout << "[INFO] Server is shutting down, stopping accept loop" << std::endl;
                break;
            }
            
            // 详细的错误处理
            int err = errno;
            std::cerr << "[ERROR] Failed to accept connection: " << strerror(err) << std::endl;
            
            // 特殊处理ENOENT错误(No such file or directory)，这表示套接字文件可能被意外删除
            if (err == ENOENT) {
                std::cerr << "[CRITICAL] Socket file was deleted! Attempting to reinitialize..." << std::endl;
                
                // 清理旧的套接字资源
                cleanup();
                
                // 重新初始化套接字
                if (!initialize(m_socketPath)) {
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
        while (m_isRunning && m_clientFd != -1) {
            simulateCharging();

            // 检查是否需要退出
            if (!m_isRunning || m_clientFd == -1) {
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

void ChargerControlBase::stop() {
    m_isRunning = false;
}

void ChargerControlBase::cleanup() {
    if (m_clientFd != -1) {
        close(m_clientFd);
        m_clientFd = -1;
    }
    if (m_serverFd != -1) {
        close(m_serverFd);
        m_serverFd = -1;
    }
    if (!m_socketPath.empty()) {
        unlink(m_socketPath.c_str());
    }
    m_isRunning = false;
}

bool ChargerControlBase::sendStatus(const StatusMessage& status) {
    if (m_clientFd == -1) {
        std::cerr << "Client socket not connected." << std::endl;
        return false;
    }

    // 调用子类的状态变化处理函数
    processStateChange(status);

    // 构建消息头
    MessageHeader header;
    header.type = MessageType::STATUS;
    header.payloadSize = sizeof(StatusMessage);

    // 先发送消息头
    int headerRet = send(m_clientFd, &header, sizeof(MessageHeader), 0);
    if (headerRet == -1) {
        std::cerr << "Failed to send message header: " << strerror(errno) << std::endl;
        
        // 连接断开，关闭客户端套接字
        if (m_clientFd != -1) {
            close(m_clientFd);
            m_clientFd = -1;
            std::cout << "Client connection closed, waiting for new connection..." << std::endl;
        }
        return false;
    }

    // 再发送消息体
    int payloadRet = send(m_clientFd, &status, sizeof(StatusMessage), 0);
    if (payloadRet == -1) {
        std::cerr << "Failed to send status payload: " << strerror(errno) << std::endl;
        
        // 连接断开，关闭客户端套接字
        if (m_clientFd != -1) {
            close(m_clientFd);
            m_clientFd = -1;
            std::cout << "Client connection closed, waiting for new connection..." << std::endl;
        }
        return false;
    }

    return true;
}

void ChargerControlBase::simulateCharging() {
    StatusMessage status;
    status.gunId = 1;
    status.current = 0.0f;
    status.voltage = 0.0f;
    status.chargingTime = 0;

    // 1. 待机状态
    status.state = AppState::Standby;  // 待机状态
    status.batteryLevel = 20.0f;
    sendStatus(status);
    std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // 2. 启动中状态
    if (!m_isRunning) return;
    status.state = AppState::Starting;  // 启动中状态
    sendStatus(status);
    std::cout << "发送启动中状态数据" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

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
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // 4. 充电完成状态
    if (m_isRunning) {
        status.state = AppState::Charged;  // 充电完成状态
        status.current = 0.0f;
        sendStatus(status);
        std::cout << "发送充电完成状态数据" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    // 5. 维护中状态
    if (m_isRunning) {
        status.state = AppState::Maintenance;  // 维护中状态
        sendStatus(status);
        std::cout << "发送维护中状态数据" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }

    // 6. 回到待机状态
    if (m_isRunning) {
        status.state = AppState::Standby;  // 待机状态
        status.batteryLevel = 95.0f;  // 略微降低电量表示有少量耗电
        sendStatus(status);
        std::cout << "发送待机状态数据：电量=" << status.batteryLevel << "%" << std::endl;
    }
}