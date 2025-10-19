#include "ma35_watchdog.h"
#include <QFile>
#include <QDebug>
#include <QProcess>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/watchdog.h>

MA35Watchdog::MA35Watchdog(QObject *parent)
    : QObject(parent)
    , m_watchdogFd(-1)
    , m_timeout(5)
    , m_feedInterval(1000) // 默认1秒喂一次狗
    , m_running(false)
    , m_systemRebootEnabled(true)
{
    // 移动自身到看门狗线程
    moveToThread(&m_watchdogThread);
    
    // 连接线程启动信号到看门狗线程函数
    connect(&m_watchdogThread, &QThread::started, this, &MA35Watchdog::watchdogThreadFunction);
    
    // 连接线程结束信号到删除自身
    connect(&m_watchdogThread, &QThread::finished, this, &MA35Watchdog::deleteLater);
}

MA35Watchdog::~MA35Watchdog()
{
    stop();
    shutdown();
}

bool MA35Watchdog::initialize(const QString &watchdogPath, int timeout)
{
    // 关闭已有的看门狗（如果存在）
    shutdown();
    
    // 打开看门狗设备
    m_watchdogFd = open(watchdogPath.toStdString().c_str(), O_RDWR);
    if (m_watchdogFd < 0) {
        qWarning() << "MA35Watchdog: Failed to open watchdog device" << watchdogPath;
        return false;
    }
    
    // 设置看门狗超时时间
    if (!setTimeout(timeout)) {
        qWarning() << "MA35Watchdog: Failed to set watchdog timeout";
        close(m_watchdogFd);
        m_watchdogFd = -1;
        return false;
    }
    
    // 添加默认监控进程
    addMonitoredProcess("ui_process");
    addMonitoredProcess("biz_process");
    
    qInfo() << "MA35Watchdog: Initialized successfully with timeout" << timeout << "seconds";
    return true;
}

void MA35Watchdog::start()
{
    if (m_running) {
        return;
    }
    
    if (m_watchdogFd < 0) {
        qWarning() << "MA35Watchdog: Cannot start watchdog, not initialized";
        return;
    }
    
    m_running = true;
    
    // 启动看门狗线程
    if (!m_watchdogThread.isRunning()) {
        m_watchdogThread.start();
    }
    
    qInfo() << "MA35Watchdog: Started monitoring";
    emit watchdogStateChanged(true);
}

void MA35Watchdog::stop()
{
    if (!m_running) {
        return;
    }
    
    m_running = false;
    
    // 等待线程结束
    if (m_watchdogThread.isRunning()) {
        m_watchdogThread.wait(2000); // 最多等待2秒
        
        if (m_watchdogThread.isRunning()) {
            qWarning() << "MA35Watchdog: Watchdog thread did not stop in time";
            m_watchdogThread.terminate();
        }
    }
    
    qInfo() << "MA35Watchdog: Stopped monitoring";
    emit watchdogStateChanged(false);
}

bool MA35Watchdog::feed()
{
    if (m_watchdogFd < 0) {
        qWarning() << "MA35Watchdog: Cannot feed watchdog, not initialized";
        return false;
    }
    
    // 喂狗操作
    int result = ioctl(m_watchdogFd, WDIOC_KEEPALIVE, 0);
    if (result < 0) {
        qWarning() << "MA35Watchdog: Failed to feed watchdog";
        return false;
    }
    
    return true;
}

void MA35Watchdog::addMonitoredProcess(const QString &processName)
{
    if (!m_monitoredProcesses.contains(processName)) {
        m_monitoredProcesses.append(processName);
        qInfo() << "MA35Watchdog: Added monitored process" << processName;
    }
}

void MA35Watchdog::removeMonitoredProcess(const QString &processName)
{
    m_monitoredProcesses.removeAll(processName);
    qInfo() << "MA35Watchdog: Removed monitored process" << processName;
}

bool MA35Watchdog::checkProcessExists(const QString &processName)
{
    // 使用ps命令检查进程是否存在
    QString command = QString("pgrep -f '%1'").arg(processName);
    QProcess process;
    process.start(command);
    process.waitForFinished(1000); // 最多等待1秒
    
    QString output = process.readAllStandardOutput().trimmed();
    return !output.isEmpty();
}

bool MA35Watchdog::setTimeout(int timeout)
{
    if (m_watchdogFd < 0) {
        qWarning() << "MA35Watchdog: Cannot set timeout, not initialized";
        return false;
    }
    
    // 设置看门狗超时时间
    int result = ioctl(m_watchdogFd, WDIOC_SETTIMEOUT, &timeout);
    if (result < 0) {
        qWarning() << "MA35Watchdog: Failed to set timeout";
        return false;
    }
    
    // 读取实际设置的超时时间（可能被硬件限制）
    int actualTimeout;
    result = ioctl(m_watchdogFd, WDIOC_GETTIMEOUT, &actualTimeout);
    if (result >= 0) {
        m_timeout = actualTimeout;
        qInfo() << "MA35Watchdog: Watchdog timeout set to" << m_timeout << "seconds";
    }
    
    return true;
}

int MA35Watchdog::getTimeout() const
{
    return m_timeout;
}

void MA35Watchdog::setFeedInterval(int interval)
{
    m_feedInterval = interval;
    qInfo() << "MA35Watchdog: Feed interval set to" << m_feedInterval << "ms";
}

int MA35Watchdog::getFeedInterval() const
{
    return m_feedInterval;
}

void MA35Watchdog::setProcessFailureCallback(const std::function<void(const QString&)> &callback)
{
    m_processFailureCallback = callback;
}

bool MA35Watchdog::isRunning() const
{
    return m_running;
}

void MA35Watchdog::enableSystemReboot(bool enable)
{
    m_systemRebootEnabled = enable;
    qInfo() << "MA35Watchdog: System reboot" << (enable ? "enabled" : "disabled");
}

bool MA35Watchdog::isSystemRebootEnabled() const
{
    return m_systemRebootEnabled;
}

void MA35Watchdog::watchdogThreadFunction()
{
    qInfo() << "MA35Watchdog: Watchdog thread started";
    
    while (m_running) {
        // 检查所有监控的进程
        bool allProcessesOk = checkAllMonitoredProcesses();
        
        if (!allProcessesOk) {
            qCritical() << "MA35Watchdog: One or more monitored processes are not running";
            
            // 如果启用了系统重启功能，则重启系统
            if (m_systemRebootEnabled) {
                qCritical() << "MA35Watchdog: Triggering system reboot due to process failure";
                rebootSystem();
            }
        }
        
        // 喂狗
        if (!feed()) {
            qWarning() << "MA35Watchdog: Failed to feed watchdog, stopping";
            break;
        }
        
        // 等待下一次喂狗间隔
        QThread::msleep(m_feedInterval);
    }
    
    qInfo() << "MA35Watchdog: Watchdog thread stopped";
}

void MA35Watchdog::shutdown()
{
    if (m_watchdogFd >= 0) {
        // 尝试禁用看门狗（如果支持）
        int magicClose = 1;
        ioctl(m_watchdogFd, WDIOC_SETOPTIONS, &magicClose);
        
        // 关闭看门狗设备
        close(m_watchdogFd);
        m_watchdogFd = -1;
        
        qInfo() << "MA35Watchdog: Watchdog device closed";
    }
}

void MA35Watchdog::rebootSystem()
{
    // 在实际应用中，可以使用系统调用或命令重启系统
    // 注意：在非特权模式下可能需要特殊权限
    
    // 这里使用system命令作为示例
    // 注意：此命令在生产环境中需要谨慎使用
    int result = system("reboot");
    // 记录重启结果（在实际场景中，system调用之后的代码可能不会执行）
    (void)result; // 避免未使用变量警告
}

bool MA35Watchdog::checkAllMonitoredProcesses()
{
    bool allOk = true;
    
    for (const QString &processName : m_monitoredProcesses) {
        bool exists = checkProcessExists(processName);
        
        if (!exists) {
            allOk = false;
            
            // 发出进程检查失败信号
            emit processCheckFailed(processName);
            
            // 调用回调函数（如果设置）
            if (m_processFailureCallback) {
                m_processFailureCallback(processName);
            }
            
            qWarning() << "MA35Watchdog: Process" << processName << "is not running";
        }
    }
    
    return allOk;
}