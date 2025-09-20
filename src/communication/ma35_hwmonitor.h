#ifndef MA35_HWMONITOR_H
#define MA35_HWMONITOR_H

#include <QString>
#include <QTimer>
#include <functional>

/**
 * @brief MA35D1硬件监控类
 * 
 * 负责监控MA35D1平台的硬件状态，包括温度、CPU负载等
 * 提供温度自适应刷新机制，根据硬件状态动态调整UI刷新率
 */
class MA35HwMonitor : public QObject {
    Q_OBJECT
    
public:
    /**
     * @brief 构造函数
     * @param parent 父对象
     */
    explicit MA35HwMonitor(QObject *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~MA35HwMonitor();
    
    /**
     * @brief 初始化硬件监控
     * @return 初始化是否成功
     */
    bool initialize();
    
    /**
     * @brief 启动监控
     */
    void startMonitoring();
    
    /**
     * @brief 停止监控
     */
    void stopMonitoring();
    
    /**
     * @brief 读取CPU温度
     * @param tempPath 温度传感器路径，默认为"/sys/class/thermal/thermal_zone0/temp"
     * @return CPU温度（单位：摄氏度，乘以1000的整数）
     */
    int readCpuTemperature(const QString &tempPath = "/sys/class/thermal/thermal_zone0/temp");
    
    /**
     * @brief 获取CPU负载
     * @return CPU负载（0.0-1.0表示0%-100%）
     */
    double getCpuLoad();
    
    /**
     * @brief 设置温度监控回调函数
     * @param callback 回调函数
     */
    void setTemperatureCallback(const std::function<void(int)> &callback);
    
    /**
     * @brief 设置CPU负载监控回调函数
     * @param callback 回调函数
     */
    void setCpuLoadCallback(const std::function<void(double)> &callback);
    
    /**
     * @brief 根据当前硬件状态调整UI帧率
     * @return 推荐的帧率值（FPS）
     */
    int adjustFrameRate();
    
    /**
     * @brief 获取当前推荐的UI刷新率
     * @return 刷新率（毫秒间隔）
     */
    int getCurrentFrameInterval() const;
    
    /**
     * @brief 设置UI刷新率调整回调函数
     * @param callback 回调函数
     */
    void setFrameRateCallback(const std::function<void(int)> &callback);
    
    /**
     * @brief 检查是否需要降频
     * @return 是否需要降频
     */
    bool isThrottlingRequired() const;
    
    /**
     * @brief 设置监控间隔
     * @param interval 间隔时间（毫秒）
     */
    void setMonitoringInterval(int interval);
    
    /**
     * @brief 获取监控间隔
     * @return 间隔时间（毫秒）
     */
    int getMonitoringInterval() const;
    
signals:
    /**
     * @brief 温度变化信号
     * @param temperature CPU温度（摄氏度，乘以1000的整数）
     */
    void temperatureChanged(int temperature);
    
    /**
     * @brief CPU负载变化信号
     * @param load CPU负载（0.0-1.0表示0%-100%）
     */
    void cpuLoadChanged(double load);
    
    /**
     * @brief 帧率调整信号
     * @param frameRate 推荐帧率（FPS）
     */
    void frameRateAdjusted(int frameRate);
    
private slots:
    /**
     * @brief 监控定时器槽函数
     */
    void onMonitorTimerTimeout();
    
private:
    QTimer *m_monitorTimer;         // 监控定时器
    int m_monitoringInterval;       // 监控间隔（毫秒）
    int m_lastTemperature;          // 上次读取的温度
    double m_lastCpuLoad;           // 上次读取的CPU负载
    int m_currentFrameInterval;     // 当前帧率间隔（毫秒）
    int m_lowTempThreshold;         // 低温阈值（摄氏度*1000）
    int m_highTempThreshold;        // 高温阈值（摄氏度*1000）
    double m_highLoadThreshold;     // 高负载阈值
    
    // 回调函数
    std::function<void(int)> m_temperatureCallback;
    std::function<void(double)> m_cpuLoadCallback;
    std::function<void(int)> m_frameRateCallback;
    
    /**
     * @brief 读取/proc/stat文件获取CPU时间
     * @param user 用户态时间
     * @param nice 低优先级用户态时间
     * @param system 系统态时间
     * @param idle 空闲时间
     * @return 读取是否成功
     */
    bool readCpuTimes(long &user, long &nice, long &system, long &idle);
};

#endif // MA35_HWMONITOR_H