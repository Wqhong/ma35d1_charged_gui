#include "ma35_hwmonitor.h"
#include <QFile>
#include <QDateTime>
#include "../infrastructure/logging/logmanager.h"
#include <cmath>
#include <unistd.h>  // 用于usleep函数

MA35HwMonitor::MA35HwMonitor(QObject *parent)
    : QObject(parent)
    , m_monitorTimer(new QTimer(this))
    , m_monitoringInterval(5000) // 默认5秒检查一次
    , m_lastTemperature(0)
    , m_lastCpuLoad(0.0)
    , m_currentFrameInterval(33) // 默认30FPS
    , m_lowTempThreshold(60000)  // 60°C阈值
    , m_highTempThreshold(70000) // 70°C阈值
    , m_highLoadThreshold(0.7)   // 70%负载阈值
{
    // 连接定时器信号和槽
    connect(m_monitorTimer, &QTimer::timeout, this, &MA35HwMonitor::onMonitorTimerTimeout);
}

MA35HwMonitor::~MA35HwMonitor()
{
    stopMonitoring();
}

bool MA35HwMonitor::initialize()
{
    // 检查温度传感器文件是否可访问
    QFile tempFile("/sys/class/thermal/thermal_zone0/temp");
    if (!tempFile.exists() || !tempFile.open(QIODevice::ReadOnly)) {
        LOG_WARNING("MA35HwMonitor: Failed to access temperature sensor");
        
        // 即使无法访问温度传感器，也继续初始化其他功能
    }
    
    // 检查/proc/stat文件是否可访问（用于获取CPU负载）
    QFile cpuStatFile("/proc/stat");
    if (!cpuStatFile.exists() || !cpuStatFile.open(QIODevice::ReadOnly)) {
        LOG_WARNING("MA35HwMonitor: Failed to access /proc/stat");
        
        // 即使无法访问/proc/stat，也继续初始化
    }
    
    return true;
}

void MA35HwMonitor::startMonitoring()
{
    if (!m_monitorTimer->isActive()) {
        m_monitorTimer->start(m_monitoringInterval);
        LOG_INFO("MA35HwMonitor: Started monitoring with interval %d ms", m_monitoringInterval);
        
        // 立即执行一次监控，获取初始状态
        onMonitorTimerTimeout();
    }
}

void MA35HwMonitor::stopMonitoring()
{
    if (m_monitorTimer->isActive()) {
        m_monitorTimer->stop();
        LOG_INFO("MA35HwMonitor: Stopped monitoring");
    }
}

int MA35HwMonitor::readCpuTemperature(const QString &tempPath)
{
    QFile file(tempPath);
    if (!file.open(QIODevice::ReadOnly)) {
        LOG_WARNING("MA35HwMonitor: Failed to open temperature file %s", qPrintable(tempPath));
        return -1;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    bool ok;
    int temperature = data.toInt(&ok);
    
    if (!ok) {
        LOG_WARNING("MA35HwMonitor: Failed to parse temperature data");
        return -1;
    }
    
    return temperature;
}

double MA35HwMonitor::getCpuLoad()
{
    // 第一次读取CPU时间
    long user1, nice1, system1, idle1;
    if (!readCpuTimes(user1, nice1, system1, idle1)) {
        return 0.0;
    }
    
    // 等待一小段时间
    usleep(100000); // 100ms
    
    // 第二次读取CPU时间
    long user2, nice2, system2, idle2;
    if (!readCpuTimes(user2, nice2, system2, idle2)) {
        return 0.0;
    }
    
    // 计算CPU总时间差
    long total1 = user1 + nice1 + system1 + idle1;
    long total2 = user2 + nice2 + system2 + idle2;
    long totalDiff = total2 - total1;
    
    // 计算空闲时间差
    long idleDiff = idle2 - idle1;
    
    // 计算CPU负载
    if (totalDiff <= 0) {
        return 0.0;
    }
    
    double load = 1.0 - (static_cast<double>(idleDiff) / totalDiff);
    
    // 确保负载在合理范围内
    load = qBound(0.0, load, 1.0);
    
    return load;
}

void MA35HwMonitor::setTemperatureCallback(const std::function<void(int)> &callback)
{
    m_temperatureCallback = callback;
}

void MA35HwMonitor::setCpuLoadCallback(const std::function<void(double)> &callback)
{
    m_cpuLoadCallback = callback;
}

int MA35HwMonitor::adjustFrameRate()
{
    int temperature = readCpuTemperature();
    double load = getCpuLoad();
    
    // 根据温度确定基础帧率
    int base_fps;
    if (temperature < 0) {
        // 如果无法读取温度，使用默认帧率
        base_fps = 30;
    } else if (temperature < m_lowTempThreshold) {
        base_fps = 30;
    } else if (temperature < m_highTempThreshold) {
        base_fps = 25;
    } else {
        base_fps = 20;
    }
    
    // 根据CPU负载二次调整
    if (load > m_highLoadThreshold) {
        base_fps -= 5;
    }
    
    // 确保FPS在合理范围内
    base_fps = qMax(10, qMin(30, base_fps));
    
    // 计算帧间隔（毫秒）
    int frameInterval = 1000 / base_fps;
    m_currentFrameInterval = frameInterval;
    
    LOG_DEBUG("MA35HwMonitor: Adjusted FPS: %d Temp: %.1f°C Load: %.2f", base_fps, temperature / 1000.0, load);
    
    // 发出帧率调整信号
    emit frameRateAdjusted(base_fps);
    
    // 调用回调函数（如果设置）
    if (m_frameRateCallback) {
        m_frameRateCallback(base_fps);
    }
    
    return base_fps;
}

int MA35HwMonitor::getCurrentFrameInterval() const
{
    return m_currentFrameInterval;
}

void MA35HwMonitor::setFrameRateCallback(const std::function<void(int)> &callback)
{
    m_frameRateCallback = callback;
}

bool MA35HwMonitor::isThrottlingRequired() const
{
    // 如果温度超过高温阈值，需要降频
    return (m_lastTemperature >= m_highTempThreshold);
}

void MA35HwMonitor::setMonitoringInterval(int interval)
{
    m_monitoringInterval = interval;
    
    // 如果定时器正在运行，更新定时器间隔
    if (m_monitorTimer->isActive()) {
        m_monitorTimer->setInterval(interval);
    }
}

int MA35HwMonitor::getMonitoringInterval() const
{
    return m_monitoringInterval;
}

void MA35HwMonitor::onMonitorTimerTimeout()
{
    // 读取并处理温度
    int temperature = readCpuTemperature();
    if (temperature > 0 && temperature != m_lastTemperature) {
        m_lastTemperature = temperature;
        emit temperatureChanged(temperature);
        
        // 调用温度回调函数（如果设置）
        if (m_temperatureCallback) {
            m_temperatureCallback(temperature);
        }
    }
    
    // 读取并处理CPU负载
    double load = getCpuLoad();
    if (fabs(load - m_lastCpuLoad) > 0.05) { // 变化超过5%时触发更新
        m_lastCpuLoad = load;
        emit cpuLoadChanged(load);
        
        // 调用CPU负载回调函数（如果设置）
        if (m_cpuLoadCallback) {
            m_cpuLoadCallback(load);
        }
    }
    
    // 调整UI帧率
    adjustFrameRate();
}

bool MA35HwMonitor::readCpuTimes(long &user, long &nice, long &system, long &idle)
{
    QFile file("/proc/stat");
    if (!file.open(QIODevice::ReadOnly)) {
        LOG_WARNING("MA35HwMonitor: Failed to open /proc/stat");
        return false;
    }
    
    QByteArray line = file.readLine();
    file.close();
    
    // 解析第一行（CPU总体信息）
    QString cpuLine = line;
    QStringList parts = cpuLine.split(' ', QString::SkipEmptyParts);
    
    if (parts.size() < 5) {
        LOG_WARNING("MA35HwMonitor: Invalid /proc/stat format");
        return false;
    }
    
    // 提取CPU时间信息
    user = parts[1].toLong();
    nice = parts[2].toLong();
    system = parts[3].toLong();
    idle = parts[4].toLong();
    
    return true;
}