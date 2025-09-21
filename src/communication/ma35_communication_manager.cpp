#include "ma35_communication_manager.h"
#include <QDebug>
#include <QCoreApplication>
#include <sched.h>
#include <sys/resource.h>

MA35CommunicationManager::MA35CommunicationManager(QObject *parent)
    : QObject(parent)
    , m_ipcClient(nullptr)
    , m_sharedMemoryManager(nullptr)
    , m_hwMonitor(nullptr)
    , m_watchdog(nullptr)
    , m_serverAddress(MA35_SOCKET_PATH)
    , m_lowTempThreshold(60)    // 默认低温阈值60°C
    , m_highTempThreshold(70)   // 默认高温阈值70°C
    , m_highLoadThreshold(0.7)  // 默认高负载阈值0.7
    , m_currentFrameRate(30)    // 默认帧率30FPS
    , m_performanceMonitorInterval(1000) // 默认性能监控间隔1秒
{
    // 创建定时器
    m_frameRateAdjustTimer = new QTimer(this);
    m_performanceMonitorTimer = new QTimer(this);

    // 连接定时器信号和槽
    connect(m_frameRateAdjustTimer, &QTimer::timeout, this, &MA35CommunicationManager::adjustFrameRate);
    connect(m_performanceMonitorTimer, &QTimer::timeout, this, &MA35CommunicationManager::monitorPerformance);
}

MA35CommunicationManager::~MA35CommunicationManager()
{
    shutdown();

    // 清理定时器
    if (m_frameRateAdjustTimer) {
        m_frameRateAdjustTimer->stop();
        delete m_frameRateAdjustTimer;
        m_frameRateAdjustTimer = nullptr;
    }

    if (m_performanceMonitorTimer) {
        m_performanceMonitorTimer->stop();
        delete m_performanceMonitorTimer;
        m_performanceMonitorTimer = nullptr;
    }
}

bool MA35CommunicationManager::initialize()
{
    QMutexLocker locker(&m_mutex);

    // 配置系统资源
    configureSystemResources();

    // 初始化UDS客户端
    if (!initializeIpcClient()) {
        qCritical() << "MA35CommunicationManager: Failed to initialize IPC client";
        return false;
    }

    // 初始化共享内存
    if (!initializeSharedMemory()) {
        qCritical() << "MA35CommunicationManager: Failed to initialize shared memory";
        shutdown();
        return false;
    }

    // 初始化硬件监控
    if (!initializeHardwareMonitor()) {
        qCritical() << "MA35CommunicationManager: Failed to initialize hardware monitor";
        shutdown();
        return false;
    }

    // 初始化硬件看门狗
    if (!initializeWatchdog()) {
        qWarning() << "MA35CommunicationManager: Failed to initialize watchdog, continuing without it";
        // 看门狗初始化失败，继续其他功能
    }

    // 启动帧率调整定时器（每500ms调整一次）
    m_frameRateAdjustTimer->start(500);

    // 启动性能监控定时器
    m_performanceMonitorTimer->start(m_performanceMonitorInterval);

    qInfo() << "MA35CommunicationManager: Initialized successfully";
    return true;
}

void MA35CommunicationManager::shutdown()
{
    QMutexLocker locker(&m_mutex);

    // 停止定时器
    if (m_frameRateAdjustTimer) {
        m_frameRateAdjustTimer->stop();
    }

    if (m_performanceMonitorTimer) {
        m_performanceMonitorTimer->stop();
    }

    // 断开与服务器的连接
    disconnectFromServer();

    // 停止看门狗
    if (m_watchdog) {
        stopWatchdog();
        delete m_watchdog;
        m_watchdog = nullptr;
    }

    // 清理硬件监控
    if (m_hwMonitor) {
        delete m_hwMonitor;
        m_hwMonitor = nullptr;
    }

    // 清理共享内存
    if (m_sharedMemoryManager) {
        m_sharedMemoryManager->cleanup();
        delete m_sharedMemoryManager;
        m_sharedMemoryManager = nullptr;
    }

    // 清理UDS客户端
    if (m_ipcClient) {
        delete m_ipcClient;
        m_ipcClient = nullptr;
    }

    qInfo() << "MA35CommunicationManager: Shutdown completed";
}

bool MA35CommunicationManager::sendCommand(MA35_CommandType command, const uint8_t *data, uint8_t dataLen)
{
    QMutexLocker locker(&m_mutex);

    if (!m_ipcClient || !m_ipcClient->isConnected()) {
        qWarning() << "MA35CommunicationManager: Not connected to server, cannot send command";
        return false;
    }

    // 创建命令帧
    MA35_Frame frame;
    frame.seq = 0; // 序列号可以根据需要设置
    frame.type = MA35_TYPE_COMMAND;
    frame.cmd = command;

    // 复制数据
    frame.len = (dataLen > MA35_MAX_DATA_SIZE) ? MA35_MAX_DATA_SIZE : dataLen;
    if (data && dataLen > 0) {
        memcpy(frame.data, data, frame.len);
    }

    // 转换为字节数组
    QByteArray buffer(reinterpret_cast<const char*>(&frame), sizeof(MA35_Frame));

    // 发送数据
    bool success = m_ipcClient->sendMessage(buffer);
    if (!success) {
        qWarning() << "MA35CommunicationManager: Failed to send command";
    }

    return success;
}

bool MA35CommunicationManager::sendStateData(const void *stateData, size_t dataLen)
{
    QMutexLocker locker(&m_mutex);

    if (!m_sharedMemoryManager) {
        qWarning() << "MA35CommunicationManager: Shared memory not initialized";
        return false;
    }

    // 通过共享内存发送数据
    bool success = m_sharedMemoryManager->writeData(stateData, dataLen);
    if (!success) {
        qWarning() << "MA35CommunicationManager: Failed to write to shared memory";
    }

    return success;
}

void MA35CommunicationManager::setServerAddress(const QString &serverAddress)
{
    QMutexLocker locker(&m_mutex);
    m_serverAddress = serverAddress;
}

bool MA35CommunicationManager::connectToServer()
{
    QMutexLocker locker(&m_mutex);

    if (!m_ipcClient) {
        qWarning() << "MA35CommunicationManager: IPC client not initialized";
        return false;
    }

    return m_ipcClient->connectToServer(m_serverAddress);
}

void MA35CommunicationManager::disconnectFromServer()
{
    QMutexLocker locker(&m_mutex);

    if (m_ipcClient) {
        m_ipcClient->disconnectFromServer();
    }
}

bool MA35CommunicationManager::isConnected() const
{
    QMutexLocker locker(&m_mutex);

    return (m_ipcClient && m_ipcClient->isConnected());
}

void MA35CommunicationManager::setTemperatureRefreshThresholds(int lowTempThreshold, int highTempThreshold)
{
    QMutexLocker locker(&m_mutex);
    m_lowTempThreshold = lowTempThreshold;
    m_highTempThreshold = highTempThreshold;
}

void MA35CommunicationManager::setCpuLoadRefreshThreshold(double highLoadThreshold)
{
    QMutexLocker locker(&m_mutex);
    m_highLoadThreshold = highLoadThreshold;
}

bool MA35CommunicationManager::startWatchdog(int timeout)
{
    QMutexLocker locker(&m_mutex);

    if (!m_watchdog) {
        qWarning() << "MA35CommunicationManager: Watchdog not initialized";
        return false;
    }

    return m_watchdog->initialize("/dev/watchdog", timeout) && m_watchdog->start();
}

void MA35CommunicationManager::stopWatchdog()
{
    QMutexLocker locker(&m_mutex);

    if (m_watchdog) {
        m_watchdog->stop();
    }
}

void MA35CommunicationManager::addMonitoredProcess(const QString &processName)
{
    QMutexLocker locker(&m_mutex);

    if (m_watchdog) {
        m_watchdog->addMonitoredProcess(processName);
    }
}

int MA35CommunicationManager::getCurrentTemperature() const
{
    QMutexLocker locker(&m_mutex);

    if (m_hwMonitor) {
        return m_hwMonitor->getTemperature();
    }

    return -1;
}

double MA35CommunicationManager::getCurrentCpuLoad() const
{
    QMutexLocker locker(&m_mutex);

    if (m_hwMonitor) {
        return m_hwMonitor->getCpuLoad();
    }

    return -1.0;
}

int MA35CommunicationManager::getCurrentFrameRate() const
{
    QMutexLocker locker(&m_mutex);
    return m_currentFrameRate;
}

void MA35CommunicationManager::setPerformanceMonitorInterval(int interval)
{
    QMutexLocker locker(&m_mutex);
    m_performanceMonitorInterval = interval;

    if (m_performanceMonitorTimer && m_performanceMonitorTimer->isActive()) {
        m_performanceMonitorTimer->start(m_performanceMonitorInterval);
    }
}

void MA35CommunicationManager::onConnectionStateChanged(bool connected)
{
    emit connectionStateChanged(connected);
}

void MA35CommunicationManager::onDataReceived(const QByteArray &data)
{
    // 检查数据长度是否足够
    if (data.size() < sizeof(MA35_Frame)) {
        qWarning() << "MA35CommunicationManager: Received data too short for MA35_Frame";
        return;
    }

    // 解析MA35_Frame
    MA35_Frame frame = *reinterpret_cast<const MA35_Frame*>(data.constData());

    // 发出命令接收信号
    emit commandReceived(frame);
}

void MA35CommunicationManager::adjustFrameRate()
{
    QMutexLocker locker(&m_mutex);

    if (!m_hwMonitor) {
        return;
    }

    // 获取当前温度和CPU负载
    int temperature = m_hwMonitor->getTemperature();
    double cpuLoad = m_hwMonitor->getCpuLoad();

    // 根据温度调整基础帧率
    int baseFps;
    if (temperature < m_lowTempThreshold * 1000) {
        baseFps = 30; // 低温下使用30FPS
    } else if (temperature >= m_highTempThreshold * 1000) {
        baseFps = 20; // 高温下降至20FPS
    } else {
        baseFps = 25; // 中等温度使用25FPS
    }

    // 根据CPU负载二次调整
    if (cpuLoad > m_highLoadThreshold) {
        baseFps -= 5;
        // 确保帧率不低于10FPS
        if (baseFps < 10) {
            baseFps = 10;
        }
    }

    // 更新当前帧率
    m_currentFrameRate = baseFps;

    qDebug() << "MA35CommunicationManager: Adjusted FPS to" << baseFps << ", Temperature:" << temperature / 1000 << "°C, CPU Load:" << cpuLoad;
}

void MA35CommunicationManager::monitorPerformance()
{
    QMutexLocker locker(&m_mutex);

    if (!m_hwMonitor) {
        return;
    }

    // 获取当前状态
    int temperature = m_hwMonitor->getTemperature();
    double cpuLoad = m_hwMonitor->getCpuLoad();

    // 发出硬件状态更新信号
    emit hardwareStatusUpdated(temperature, cpuLoad, m_currentFrameRate);

    // 检查共享内存是否有新数据
    uint8_t buffer[SHM_BLOCK_SIZE];
    size_t dataLen = readSharedMemoryData(buffer, SHM_BLOCK_SIZE);
    if (dataLen > 0) {
        emit sharedMemoryDataUpdated(buffer, dataLen);
    }
}

bool MA35CommunicationManager::initializeIpcClient()
{
    // 创建UDS客户端
    m_ipcClient = new IPCClient(this);

    // 设置心跳超时时间（毫秒）
    m_ipcClient->setHeartbeatTimeout(15000); // 默认15秒

    // 连接信号和槽
    connect(m_ipcClient, &IPCClient::connectionStateChanged, this, &MA35CommunicationManager::onConnectionStateChanged);
    connect(m_ipcClient, &IPCClient::dataReceived, this, &MA35CommunicationManager::onDataReceived);
    connect(m_ipcClient, &IPCClient::heartbeatTimeout, this, &MA35CommunicationManager::onHeartbeatTimeout);

    return true;
}

bool MA35CommunicationManager::initializeSharedMemory()
{
    // 创建共享内存管理器
    m_sharedMemoryManager = new SharedMemoryManager(this);

    // 初始化共享内存
    if (!m_sharedMemoryManager->initialize()) {
        qCritical() << "MA35CommunicationManager: Failed to initialize shared memory";
        delete m_sharedMemoryManager;
        m_sharedMemoryManager = nullptr;
        return false;
    }

    return true;
}

bool MA35CommunicationManager::initializeHardwareMonitor()
{
    // 创建硬件监控器
    m_hwMonitor = new MA35HwMonitor(this);

    // 初始化硬件监控
    if (!m_hwMonitor->initialize()) {
        qCritical() << "MA35CommunicationManager: Failed to initialize hardware monitor";
        delete m_hwMonitor;
        m_hwMonitor = nullptr;
        return false;
    }

    return true;
}

bool MA35CommunicationManager::initializeWatchdog()
{
    // 创建硬件看门狗
    m_watchdog = new MA35Watchdog(this);

    // 初始化看门狗（在startWatchdog中完成实际初始化）
    return true;
}

void MA35CommunicationManager::configureSystemResources()
{
    // 设置CPU亲和性（UI进程绑核0，业务进程绑核1）
    // 注意：实际绑定需要根据进程类型和当前进程ID来设置
    // 这里仅作为示例，实际使用时需要根据具体情况调整

    #if 0 // 示例代码，根据实际需要启用
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);

    // 假设当前是UI进程，绑定到CPU 0
    CPU_SET(0, &cpuset);

    // 设置CPU亲和性
    if (sched_setaffinity(0, sizeof(cpu_set_t), &cpuset) != 0) {
        qWarning() << "MA35CommunicationManager: Failed to set CPU affinity";
    }

    // 设置进程优先级
    if (setpriority(PRIO_PROCESS, 0, -10) != 0) {
        qWarning() << "MA35CommunicationManager: Failed to set process priority";
    }
    #endif
}

size_t MA35CommunicationManager::readSharedMemoryData(void *buffer, size_t bufferSize)
{
    if (!m_sharedMemoryManager || !buffer) {
        return 0;
    }

    // 读取共享内存数据
    return m_sharedMemoryManager->readData(buffer, bufferSize);
}

void MA35CommunicationManager::onHeartbeatTimeout()
{
    QMutexLocker locker(&m_mutex);

    qWarning() << "MA35CommunicationManager: Heartbeat timeout detected, connection may be unstable";

    // 记录心跳超时事件到日志
    qWarning() << "MA35CommunicationManager: Connection health warning - heartbeat timeout at"
               << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    // 触发重新连接机制
    // 注意：这里只设置重连标志，实际重连应由业务层控制
    emit connectionHealthWarning("Heartbeat timeout");
}