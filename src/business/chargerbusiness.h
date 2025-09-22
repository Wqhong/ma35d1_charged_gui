#ifndef CHARGERBUSINESS_H
#define CHARGERBUSINESS_H

#include <QObject>
#include <QTimer>
#include "../interface/businessinterface.h"
#include "../communication/ipcclient.h"
#include "../../api/appstates.h"

/**
 * @brief 充电桩业务逻辑类
 *
 * 负责处理充电桩的业务逻辑，包括接收测试进程的状态信息
 * 并通过BusinessInterface转发给UI层
 */
class ChargerBusiness : public QObject
{
    Q_OBJECT
public:
    explicit ChargerBusiness(BusinessInterface *businessInterface, QObject *parent = nullptr);
    ~ChargerBusiness();

    // 初始化业务逻辑
    bool initialize();

    // 启动业务逻辑
    void start();

    // 停止业务逻辑
    void stop();

private slots:
    // 处理连接状态变化
    void onConnected();
    void onDisconnected();

    // 处理状态信息
    void onStatusReceived(const StatusMessage &status);

    // 处理错误
    void onErrorOccurred(const QString &errorMsg);

    // 处理业务操作请求
    void onOperationRequested(const QString &operation, int gunId, const QString &param);
    
    // 执行重连尝试
    void attemptReconnect();

public slots:
    // 重置IPC连接
    void resetIPCConnection();
    
private:
    // 将StatusMessage转换为BusinessData
    BusinessData convertToBusinessData(const StatusMessage &status);
    
    // 将AppState转换为字符串以便调试
    QString stateToString(AppState state);

private:
    // 业务接口
    BusinessInterface *m_businessInterface;

    // IPC客户端
    IPCClient *m_ipcClient;

    // 连接状态
    bool m_isRunning;
    
    // 重连定时器
    QTimer *m_reconnectTimer;
    
    // 重连尝试次数计数
    int m_reconnectAttempts;
    

};

#endif // CHARGERBUSINESS_H