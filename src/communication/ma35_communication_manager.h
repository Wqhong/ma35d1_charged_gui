#ifndef MA35_COMMUNICATION_MANAGER_H
#define MA35_COMMUNICATION_MANAGER_H

#include <QObject>
#include <QMutex>
#include <QTimer>
#include "ipcclient.h"
#include "ma35_frame.h"
#include "ma35_shm.h"
#include "ma35_hwmonitor.h"
#include "ma35_watchdog.h"

/**
 * @brief MA35D1平台通信管理器类
 *
 * 集成所有通信组件，提供业务进程与UI进程之间的统一通信接口
 * 负责管理UDS通信、共享内存通信、硬件监控和看门狗功能
 */
class MA35CommunicationManager : public QObject {
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父对象
     */
    explicit MA35CommunicationManager(QObject *parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~MA35CommunicationManager();

    /**
     * @brief 初始化通信管理器
     * @return 初始化是否成功
     */
    bool initialize();

    /**
     * @brief 关闭通信管理器
     */
    void shutdown();

    /**
     * @brief 通过UDS发送控制命令
     * @param command 命令类型
     * @param data 命令数据
     * @param dataLen 数据长度
     * @return 发送是否成功
     */
    bool sendCommand(MA35_CommandType command, const uint8_t *data = nullptr, uint8_t dataLen = 0);

    /**
     * @brief 通过共享内存发送状态数据
     * @param stateData 状态数据
     * @param dataLen 数据长度
     * @return 发送是否成功
     */
    bool sendStateData(const void *stateData, size_t dataLen);

    /**
     * @brief 设置UDS服务器地址
     * @param serverAddress 服务器地址
     */
    void setServerAddress(const QString &serverAddress);

    /**
     * @brief 连接到服务器
     * @return 连接是否成功
     */
    bool connectToServer();

    /**
     * @brief 断开与服务器的连接
     */
    void disconnectFromServer();

    /**
     * @brief 检查连接状态
     * @return 是否已连接
     */
    bool isConnected() const;

    /**
     * @brief 设置温度自适应刷新阈值
     * @param lowTempThreshold 低温阈值（摄氏度）
     * @param highTempThreshold 高温阈值（摄氏度）
     */
    void setTemperatureRefreshThresholds(int lowTempThreshold, int highTempThreshold);

    /**
     * @brief 设置CPU负载自适应刷新阈值
     * @param highLoadThreshold 高负载阈值（0.0-1.0）
     */
    void setCpuLoadRefreshThreshold(double highLoadThreshold);

    /**
     * @brief 启动硬件看门狗
     * @param timeout 看门狗超时时间（秒）
     * @return 启动是否成功
     */
    bool startWatchdog(int timeout = 5);

    /**
     * @brief 停止硬件看门狗
     */
    void stopWatchdog();

    /**
     * @brief 添加需要监控的进程
     * @param processName 进程名称
     */
    void addMonitoredProcess(const QString &processName);

    /**
     * @brief 获取当前系统温度
     * @return 温度（摄氏度）
     */
    int getCurrentTemperature() const;

    /**
     * @brief 获取当前CPU负载
     * @return CPU负载（0.0-1.0）
     */
    double getCurrentCpuLoad() const;

    /**
     * @brief 获取当前UI刷新率
     * @return 刷新率（FPS）
     */
    int getCurrentFrameRate() const;

    /**
     * @brief 设置性能监控间隔
     * @param interval 间隔（毫秒）
     */
    void setPerformanceMonitorInterval(int interval);

signals:
    /**
     * @brief 连接状态变化信号
     * @param connected 是否已连接
     */
    void connectionStateChanged(bool connected);

    /**
     * @brief 连接健康警告信号
     * @param warning 警告信息
     */
    void connectionHealthWarning(const QString &warning);

    /**
     * @brief 接收到命令信号
     * @param frame 接收到的帧数据
     */
    void commandReceived(const MA35_Frame &frame);

    /**
     * @brief 硬件状态更新信号
     * @param temperature 温度
     * @param cpuLoad CPU负载
     * @param frameRate 当前帧率
     */
    void hardwareStatusUpdated(int temperature, double cpuLoad, int frameRate);

    /**
     * @brief 共享内存数据更新信号
     * @param data 数据指针
     * @param dataLen 数据长度
     */
    void sharedMemoryDataUpdated(const void *data, size_t dataLen);

private slots:
    /**
     * @brief 处理连接状态变化
     * @param connected 是否已连接
     */
    void onConnectionStateChanged(bool connected);

    /**
     * @brief 处理心跳超时
     */
    void onHeartbeatTimeout();

    /**
     * @brief 处理接收到的数据
     * @param data 数据
     */
    void onDataReceived(const QByteArray &data);

    /**
     * @brief 调整刷新率
     */
    void adjustFrameRate();

    /**
     * @brief 性能监控
     */
    void monitorPerformance();

private:
    IPCClient *m_ipcClient;                  // UDS客户端
    SharedMemoryManager *m_sharedMemoryManager; // 共享内存管理器
    MA35HwMonitor *m_hwMonitor;              // 硬件监控器
    MA35Watchdog *m_watchdog;                // 硬件看门狗

    QMutex m_mutex;                          // 互斥锁
    QString m_serverAddress;                 // 服务器地址
    int m_lowTempThreshold;                  // 低温阈值
    int m_highTempThreshold;                 // 高温阈值
    double m_highLoadThreshold;              // 高负载阈值
    int m_currentFrameRate;                  // 当前帧率
    int m_performanceMonitorInterval;        // 性能监控间隔
    QTimer *m_frameRateAdjustTimer;          // 帧率调整定时器
    QTimer *m_performanceMonitorTimer;       // 性能监控定时器

    /**
     * @brief 初始化UDS客户端
     * @return 初始化是否成功
     */
    bool initializeIpcClient();

    /**
     * @brief 初始化共享内存
     * @return 初始化是否成功
     */
    bool initializeSharedMemory();

    /**
     * @brief 初始化硬件监控
     * @return 初始化是否成功
     */
    bool initializeHardwareMonitor();

    /**
     * @brief 初始化硬件看门狗
     * @return 初始化是否成功
     */
    bool initializeWatchdog();

    /**
     * @brief 配置系统资源（如CPU亲和性）
     */
    void configureSystemResources();

    /**
     * @brief 读取共享内存数据
     * @param buffer 数据缓冲区
     * @param bufferSize 缓冲区大小
     * @return 读取的数据长度
     */
    size_t readSharedMemoryData(void *buffer, size_t bufferSize);
};

#endif // MA35_COMMUNICATION_MANAGER_H