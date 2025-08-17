#ifndef CHARGEMANAGER_H
#define CHARGEMANAGER_H

#include <QObject>
#include <QDateTime>
#include <QMetaType>
#include <QMap>

class ChargeManager : public QObject
{
    Q_OBJECT
public:
    explicit ChargeManager(QObject *parent = nullptr);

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

    // 充电枪状态
    struct GunState {
        bool isCharging = false;
        ChargeInfo chargeInfo;
    };

    // 开始充电
    void startCharging(int gunId, double startSoc);

    // 停止充电
    void stopCharging(int gunId, const QString &reason);

    // 继续充电
    void continueCharging(int gunId);

    // 获取充电状态
    bool isCharging(int gunId) const;

    ChargeInfo getChargeInfo(int gunId) const;

signals:
    // 充电状态变化
    void chargingStateChanged(int gunId, bool isCharging);

    // 充电进度更新
    void chargingProgressUpdated(int gunId, double soc);

    // 充电完成
    void chargingCompleted(int gunId, const ChargeInfo &info);

private:
    // 充电枪状态映射
    QMap<int, GunState> m_gunStates;
};


#endif // CHARGEMANAGER_H

// 为ChargeManager::GunState类型声明元类型
#ifndef Q_METATYPE_DECLARATION_CHARGE_MANAGER_GUN_STATE
#define Q_METATYPE_DECLARATION_CHARGE_MANAGER_GUN_STATE
Q_DECLARE_METATYPE(ChargeManager::GunState)
#endif // Q_METATYPE_DECLARATION_CHARGE_MANAGER_GUN_STATE