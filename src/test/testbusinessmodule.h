#ifndef TESTBUSINESSMODULE_H
#define TESTBUSINESSMODULE_H

#include <QObject>
#include <QTimer>
#include "../common/businessinterface.h"

/**
 * @brief 测试业务模块
 * 
 * 用于模拟真实业务场景，提供测试数据和业务逻辑
 * 通过BusinessInterface与UI层通信
 */
class TestBusinessModule : public QObject
{
    Q_OBJECT
public:
    explicit TestBusinessModule(BusinessInterface *businessInterface, QObject *parent = nullptr);
    ~TestBusinessModule();

    // 开始模拟业务流程
    void startSimulation();
    
    // 停止模拟业务流程
    void stopSimulation();
    
    // 触发状态变化
    void triggerStateChange(AppState state);
    
    // 触发充电完成测试
    void triggerChargingCompletedTest();

private slots:
    // 处理业务操作请求
    void onOperationRequested(const QString &operation, int gunId, const QString &param);
    
    // 更新模拟数据
    void updateSimulationData();

private:
    // 生成随机业务数据
    BusinessData generateRandomBusinessData(int gunId = 1);
    
    // 业务接口指针
    BusinessInterface *m_businessInterface;
    
    // 模拟定时器
    QTimer *m_simulationTimer;
    
    // 模拟数据
    BusinessData m_currentData;
    
    // 是否已开始模拟
    bool m_isSimulationRunning;
};

#endif // TESTBUSINESSMODULE_H