#ifndef CHARGEMANAGER_H
#define CHARGEMANAGER_H

#include <QObject>
#include <QDateTime>

class ChargeManager : public QObject
{
    Q_OBJECT
public:
    explicit ChargeManager(QObject *parent = nullptr);

    // 开始充电
    void startCharging(int gunId, double startSoc);

    // 停止充电
    void stopCharging(int gunId, const QString &reason);

    // 继续充电
    void continueCharging(int gunId);

    // 获取充电状态
    bool isCharging(int gunId) const;

    // 获取充电信息
    struct ChargeInfo {
        double chargedEnergy; // kWh
        double chargedAmount; // 元
        QDateTime startTime;
        int chargingTime; // 分钟
        int startSoc; // %
        QString endReason;
        double currentSoc; // %
    };

    ChargeInfo getChargeInfo(int gunId) const;

signals:
    // 充电状态变化
    void chargingStateChanged(int gunId, bool isCharging);

    // 充电进度更新
    void chargingProgressUpdated(int gunId, double soc);

    // 充电完成
    void chargingCompleted(int gunId, const ChargeInfo &info);

private:
    // 充电枪状态
    struct GunState {
        bool isCharging = false;
        ChargeInfo chargeInfo;
    };

    // 充电枪状态映射
    QMap<int, GunState> m_gunStates;
};

#endif // CHARGEMANAGER_H