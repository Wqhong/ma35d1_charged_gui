#ifndef MA35_WATCHDOG_H
#define MA35_WATCHDOG_H

#include <QObject>
#include <QThread>
#include <atomic>
#include <functional>

/**
 * @brief MA35D1硬件看门狗管理器类
 * 
 * 负责管理MA35D1平台的硬件看门狗，实现关键进程监控和自动重启功能
 * 看门狗会定期检查指定进程的状态，并在进程异常时触发系统重启
 */
class MA35Watchdog : public QObject {
    Q_OBJECT
    
public:
    /**
     * @brief 构造函数
     * @param parent 父对象
     */
    explicit MA35Watchdog(QObject *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~MA35Watchdog();
    
    /**
     * @brief 初始化看门狗
     * @param watchdogPath 看门狗设备路径，默认为"/dev/watchdog"
     * @param timeout 看门狗超时时间（秒），默认为5秒
     * @return 初始化是否成功
     */
    bool initialize(const QString &watchdogPath = "/dev/watchdog", int timeout = 5);
    
    /**
     * @brief 启动看门狗监控
     */
    void start();
    
    /**
     * @brief 停止看门狗监控
     */
    void stop();
    
    /**
     * @brief 喂狗
     * @return 喂狗是否成功
     */
    bool feed();
    
    /**
     * @brief 添加需要监控的进程名称
     * @param processName 进程名称
     */
    void addMonitoredProcess(const QString &processName);
    
    /**
     * @brief 移除需要监控的进程名称
     * @param processName 进程名称
     */
    void removeMonitoredProcess(const QString &processName);
    
    /**
     * @brief 检查指定进程是否存在
     * @param processName 进程名称
     * @return 进程是否存在
     */
    static bool checkProcessExists(const QString &processName);
    
    /**
     * @brief 设置看门狗超时时间
     * @param timeout 超时时间（秒）
     * @return 设置是否成功
     */
    bool setTimeout(int timeout);
    
    /**
     * @brief 获取当前看门狗超时时间
     * @return 超时时间（秒）
     */
    int getTimeout() const;
    
    /**
     * @brief 设置喂狗间隔
     * @param interval 喂狗间隔（毫秒）
     */
    void setFeedInterval(int interval);
    
    /**
     * @brief 获取当前喂狗间隔
     * @return 喂狗间隔（毫秒）
     */
    int getFeedInterval() const;
    
    /**
     * @brief 设置进程检查失败回调函数
     * @param callback 回调函数
     */
    void setProcessFailureCallback(const std::function<void(const QString&)> &callback);
    
    /**
     * @brief 检查看门狗是否正在运行
     * @return 是否正在运行
     */
    bool isRunning() const;
    
    /**
     * @brief 启用或禁用系统重启功能
     * @param enable 是否启用
     */
    void enableSystemReboot(bool enable);
    
    /**
     * @brief 系统重启功能是否启用
     * @return 是否启用
     */
    bool isSystemRebootEnabled() const;
    
signals:
    /**
     * @brief 进程检查失败信号
     * @param processName 失败的进程名称
     */
    void processCheckFailed(const QString &processName);
    
    /**
     * @brief 看门狗状态变化信号
     * @param running 当前看门狗是否运行
     */
    void watchdogStateChanged(bool running);
    
private slots:
    /**
     * @brief 看门狗线程槽函数
     */
    void watchdogThreadFunction();
    
private:
    int m_watchdogFd;                // 看门狗设备文件描述符
    int m_timeout;                   // 看门狗超时时间（秒）
    int m_feedInterval;              // 喂狗间隔（毫秒）
    QThread m_watchdogThread;        // 看门狗线程
    std::atomic<bool> m_running;
    std::atomic<bool> m_systemRebootEnabled;
    QStringList m_monitoredProcesses; // 监控的进程列表
    std::function<void(const QString&)> m_processFailureCallback;
    
    /**
     * @brief 关闭看门狗
     */
    void shutdown();
    
    /**
     * @brief 执行系统重启
     */
    void rebootSystem();
    
    /**
     * @brief 检查所有监控的进程
     * @return 是否所有进程都正常运行
     */
    bool checkAllMonitoredProcesses();
};

#endif // MA35_WATCHDOG_H