#include "chargemanager.h"
#include <QDebug>

ChargeManager::ChargeManager(QObject *parent) : QObject(parent)
{
    // 初始化充电枪状态
    for (int i = 1; i <= 2; ++i) {
        m_gunStates[i] = GunState();
    }
}

void ChargeManager::startCharging(int gunId, double startSoc)
{
    if (!m_gunStates.contains(gunId)) {
        qWarning() << QString("Invalid gun id: %1").arg(gunId);
        return;
    }

    GunState &state = m_gunStates[gunId];
    if (state.isCharging) {
        qWarning() << QString("Gun %1 is already charging").arg(gunId);
        return;
    }

    state.isCharging = true;
    state.chargeInfo.startTime = QDateTime::currentDateTime();
    state.chargeInfo.startSoc = startSoc;
    state.chargeInfo.currentSoc = startSoc;
    state.chargeInfo.chargedEnergy = 0.0;
    state.chargeInfo.chargedAmount = 0.0;
    state.chargeInfo.chargingTime = 0;
    state.chargeInfo.endReason = "";

    qDebug() << QString("Start charging gun %1 at SOC %2%").arg(gunId).arg(startSoc);
    emit chargingStateChanged(gunId, true);
}

void ChargeManager::stopCharging(int gunId, const QString &reason)
{
    if (!m_gunStates.contains(gunId)) {
        qWarning() << QString("Invalid gun id: %1").arg(gunId);
        return;
    }

    GunState &state = m_gunStates[gunId];
    if (!state.isCharging) {
        qWarning() << QString("Gun %1 is not charging").arg(gunId);
        return;
    }

    state.isCharging = false;
    state.chargeInfo.chargingTime = state.chargeInfo.startTime.secsTo(QDateTime::currentDateTime()) / 60;
    state.chargeInfo.endReason = reason;

    // 模拟计算充电量和金额
    double energy = (state.chargeInfo.currentSoc - state.chargeInfo.startSoc) * 0.1; // 假设每1% SOC对应0.1kWh
    state.chargeInfo.chargedEnergy = energy;
    state.chargeInfo.chargedAmount = energy * 1.5; // 假设每kWh 1.5元

    qDebug() << QString("Stop charging gun %1, reason: %2").arg(gunId).arg(reason);
    qDebug() << QString("当前SOC: %1%, 是否达到充电完成条件? %2").arg(state.chargeInfo.currentSoc).arg(state.chargeInfo.currentSoc >= 100 ? "是" : "否");
    emit chargingStateChanged(gunId, false);
    qDebug() << "发出充电完成信号";
    emit chargingCompleted(gunId, state.chargeInfo);
}

void ChargeManager::continueCharging(int gunId)
{
    if (!m_gunStates.contains(gunId)) {
        qWarning() << QString("Invalid gun id: %1").arg(gunId);
        return;
    }

    GunState &state = m_gunStates[gunId];
    if (state.isCharging) {
        qWarning() << QString("Gun %1 is already charging").arg(gunId);
        return;
    }

    state.isCharging = true;
    state.chargeInfo.startTime = QDateTime::currentDateTime();

    qDebug() << QString("Continue charging gun %1").arg(gunId);
    emit chargingStateChanged(gunId, true);
}

bool ChargeManager::isCharging(int gunId) const
{
    if (!m_gunStates.contains(gunId)) {
        qWarning() << QString("Invalid gun id: %1").arg(gunId);
        return false;
    }

    return m_gunStates[gunId].isCharging;
}

ChargeManager::ChargeInfo ChargeManager::getChargeInfo(int gunId) const
{
    if (!m_gunStates.contains(gunId)) {
        qWarning() << QString("Invalid gun id: %1").arg(gunId);
        return ChargeInfo();
    }

    return m_gunStates[gunId].chargeInfo;
}