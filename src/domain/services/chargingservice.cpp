#include "chargingservice.h"
#include "../../infrastructure/logging/logmanager.h"
#include "../../infrastructure/errorhandling/IErrorHandler.h"
#include "../../common/utils/errorhandler.h"
#include "../models/errorcodes.h"
#include <stdexcept>
#include <string>
#include "../../api/businessinterface.h"
#include "../repositories/memorycharginggunrepository.h"
#include "../repositories/memorysessionrepository.h"

ChargingService::ChargingService(std::shared_ptr<ChargingGunRepository> gunRepository,
                                 std::shared_ptr<SessionRepository> sessionRepository,
                                 QObject *parent) 
    : QObject(parent),
      m_gunRepository(gunRepository),
      m_sessionRepository(sessionRepository),
      m_isRunning(false)
{
    LOG_INFO("创建充电服务");
    
    // 如果没有提供仓储实现，使用默认的内存仓储
    if (!m_gunRepository) {
        m_gunRepository = std::make_shared<MemoryChargingGunRepository>();
        LOG_WARNING("未提供充电枪仓储，使用默认的内存实现");
    }
    
    if (!m_sessionRepository) {
        m_sessionRepository = std::make_shared<MemorySessionRepository>();
        LOG_WARNING("未提供会话仓储，使用默认的内存实现");
    }
}

ChargingService::~ChargingService()
{
    stop();
    LOG_INFO("销毁充电服务");
}

// 初始化方法修改
bool ChargingService::initialize(int gunCount)
{
    if (!m_gunRepository || !m_sessionRepository) {
        LOG_ERROR("仓储未初始化，无法初始化充电服务");
        
        // 报告错误
        Domain::Common::ErrorHandler::reportError(
            Domain::Models::ErrorCodes::SYSTEM_INIT_FAILED,
            "仓储未初始化",
            Infrastructure::ErrorHandling::ErrorLevel::CRITICAL,
            "ChargingService"
        );
        return false;
    }
    
    if (gunCount <= 0 || gunCount > 10) {
        LOG_ERROR("无效的充电枪数量: %d", gunCount);
        
        // 报告错误
        Domain::Common::ErrorHandler::reportError(
            Domain::Models::ErrorCodes::CONFIG_INVALID,
            "充电枪数量无效: " + std::to_string(gunCount),
            Infrastructure::ErrorHandling::ErrorLevel::ERROR,
            "ChargingService"
        );
        return false;
    }
    
    try {
        // 清理活跃会话
        m_activeSessions.clear();
        
        // 初始化充电枪仓储
        if (auto memRepo = std::dynamic_pointer_cast<MemoryChargingGunRepository>(m_gunRepository)) {
            memRepo->initialize();
        }
        
        // 初始化会话仓储
        if (auto memRepo = std::dynamic_pointer_cast<MemorySessionRepository>(m_sessionRepository)) {
            memRepo->initialize();
        }
        
        m_isRunning = true;
        LOG_INFO("充电服务初始化成功");
        return true;
    } catch (const std::exception &e) {
        LOG_ERROR("充电服务初始化失败: %s", e.what());
        m_isRunning = false;
        
        // 报告异常
        Domain::Common::ErrorHandler::reportException(
            e,
            Infrastructure::ErrorHandling::ErrorLevel::CRITICAL,
            "ChargingService"
        );
        return false;
    }
}

void ChargingService::start()
{
    if (!m_isRunning) {
        LOG_WARNING("充电服务尚未初始化，无法启动");
        return;
    }
    
    if (!m_gunRepository) {
        LOG_ERROR("充电枪仓储未初始化，无法启动充电服务");
        return;
    }
    
    LOG_INFO("启动充电服务");
    // 在这里可以添加服务启动时需要执行的初始化操作
    
    // 更新所有充电枪为待机状态
    auto allGuns = m_gunRepository->getAllGuns();
    for (auto &gun : allGuns) {
        if (gun) {
            int id = gun->getId();
            gun->setState(ChargerDataTypes::GunState::DISCONNECTED);
            updateAppState(id, AppState::Standby);
        }
    }
}

void ChargingService::stop()
{
    if (!m_isRunning) {
        return;
    }
    
    LOG_INFO("停止充电服务");
    
    // 停止所有活跃会话
    for (auto &pair : m_activeSessions) {
        int id = pair.first;
        ChargingSessionPtr &session = pair.second;
        if (session) {
            if (session->isActive()) {
                session->stop();
                LOG_INFO("停止充电会话: 枪ID=%d", id);
            }
        }
    }
    
    // 重置所有充电枪
    resetAll();
    
    // 关闭仓储
    if (auto memRepo = std::dynamic_pointer_cast<MemoryChargingGunRepository>(m_gunRepository)) {
        memRepo->close();
    }
    
    if (auto memRepo = std::dynamic_pointer_cast<MemorySessionRepository>(m_sessionRepository)) {
        memRepo->close();
    }
    
    m_isRunning = false;
}

ChargingGunPtr ChargingService::getGun(int gunId) const
{
    if (!m_gunRepository) {
        LOG_ERROR("充电枪仓储未初始化");
        return nullptr;
    }
    
    return m_gunRepository->getGunById(gunId);
}

std::vector<ChargingGunPtr> ChargingService::getAllGuns() const
{
    if (!m_gunRepository) {
        LOG_ERROR("充电枪仓储未初始化");
        return {};
    }
    
    return m_gunRepository->getAllGuns();
}

ChargingSessionPtr ChargingService::getSession(int gunId) const
{
    auto it = m_activeSessions.find(gunId);
    if (it != m_activeSessions.end()) {
        return it->second;
    }
    
    LOG_WARNING("找不到充电会话: 枪ID=%d", gunId);
    return nullptr;
}

void ChargingService::processStatusUpdate(const StatusMessage &status)
{
    if (!m_isRunning) {
        LOG_WARNING("充电服务未运行，忽略状态更新");
        return;
    }
    
    if (!m_gunRepository) {
        LOG_ERROR("充电枪仓储未初始化");
        return;
    }
    
    int gunId = status.gunId;
    auto gun = m_gunRepository->getGunById(gunId);
    
    if (!gun) {
        LOG_WARNING("无法处理状态更新: 无效的充电枪ID=%d", gunId);
        return;
    }
    
    // 更新充电枪状态
    ChargerDataTypes::GunState newState = static_cast<ChargerDataTypes::GunState>(status.gunState);
    gun->setState(newState);
    
    // 保存更新后的状态到仓储
    m_gunRepository->saveGun(gun);
    
    // 发送充电枪状态变化信号
    emit gunStateChanged(gunId, newState);
    
    // 处理充电会话
    auto session = getSession(gunId);
    
    if (newState == ChargerDataTypes::GunState::CHARGING) {
        // 如果当前状态是充电，但没有活跃会话，则创建会话
        if (!session || !session->isActive()) {
            session = createSession(gun);
            if (session) {
                session->start();
                m_activeSessions[gunId] = session;
                updateAppState(gunId, AppState::Charging);
            }
        }
        
        // 更新会话数据
        if (session && session->isActive()) {
            session->updateData(status.current, status.voltage, status.batteryLevel);
            
            // 发送状态变化信号
            BusinessData data = convertToBusinessData(session);
            emit stateChanged(AppState::Charging, data);
        }
    } else if (newState == ChargerDataTypes::GunState::CHARGED) {
        // 充电完成，停止会话
        if (session && session->isActive()) {
            session->stop();
            
            // 发送状态变化信号
            BusinessData data = convertToBusinessData(session);
            emit stateChanged(AppState::Charged, data);
            
            // 从活跃会话中移除
            m_activeSessions.erase(gunId);
        }
    } else if (newState == ChargerDataTypes::GunState::DISCONNECTED) {
        // 待机状态
        if (session && session->isActive()) {
            session->stop();
            m_activeSessions.erase(gunId);
        }
        
        updateAppState(gunId, AppState::Standby);
    } else if (newState == ChargerDataTypes::GunState::OFFLINE) {
        // 故障状态
        if (session && session->isActive()) {
            session->stop();
            m_activeSessions.erase(gunId);
        }
        
        updateAppState(gunId, AppState::Maintenance);
    }
    
    LOG_DEBUG("处理充电枪 %d 状态更新: 新状态=%d, 电流=%.2fA, 电压=%.2fV, 电量=%.2f%%",
              gunId, newState, status.current, status.voltage, status.batteryLevel);
}

// 更新attemptStartCharging方法
int ChargingService::attemptStartCharging(int gunId)
{
    try {
        if (!m_isRunning) {
            LOG_WARNING("充电服务未运行，无法启动充电");
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SYSTEM_BUSY,
                "充电服务未运行",
                Infrastructure::ErrorHandling::ErrorLevel::WARNING,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_BUSY;
        }
        
        if (!m_gunRepository) {
            LOG_ERROR("充电枪仓储未初始化");
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR,
                "充电枪仓储未初始化",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
        }
        
        auto gun = m_gunRepository->getGunById(gunId);
        if (!gun) {
            LOG_WARNING("无法启动充电: 无效的充电枪ID=%d", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::GUN_NOT_FOUND,
                "充电枪ID: " + std::to_string(gunId),
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::GUN_NOT_FOUND;
        }
        
        // 检查充电枪是否可用
        if (!gun->isAvailable()) {
            LOG_ERROR("充电枪 %d 不可用，无法启动充电", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::GUN_STATE_INVALID,
                "充电枪不可用，当前状态: " + std::to_string(static_cast<int>(gun->getState())),
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::GUN_STATE_INVALID;
        }
        
        // 检查是否已有活跃会话
        auto session = getSession(gunId);
        if (session && session->isActive()) {
            LOG_WARNING("充电枪 %d 已有活跃会话", gunId);
            return Domain::Models::ErrorCodes::SUCCESS; // 已有活跃会话，视为成功
        }
        
        // 创建并启动新会话
        session = createSession(gun);
        if (!session) {
            LOG_ERROR("充电枪 %d 无法创建充电会话", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SESSION_CREATE_FAILED,
                "创建充电会话失败",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SESSION_CREATE_FAILED;
        }
        
        if (!session->start()) {
            LOG_ERROR("充电枪 %d 无法启动充电会话", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::CHARGING_ALREADY_STARTED,
                "启动充电会话失败",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::CHARGING_ALREADY_STARTED;
        }
        
        m_activeSessions[gunId] = session;
        updateAppState(gunId, AppState::Charging);
        
        LOG_INFO("成功启动充电枪 %d 的充电会话", gunId);
        return Domain::Models::ErrorCodes::SUCCESS;
    }
    catch (const std::exception& e) {
        LOG_ERROR("启动充电失败: %s", e.what());
        
        // 报告异常
            Domain::Common::ErrorHandler::reportException(
                e,
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
    }
}

// 更新attemptStopCharging方法
int ChargingService::attemptStopCharging(int gunId)
{
    try {
        if (!m_isRunning) {
            LOG_WARNING("充电服务未运行，无法停止充电");
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SYSTEM_BUSY,
                "充电服务未运行",
                Infrastructure::ErrorHandling::ErrorLevel::WARNING,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_BUSY;
        }
    
        if (!m_gunRepository) {
            LOG_ERROR("充电枪仓储未初始化");
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR,
                "充电枪仓储未初始化",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
        }
    
        auto gun = m_gunRepository->getGunById(gunId);
        if (!gun) {
            LOG_WARNING("无法停止充电: 无效的充电枪ID=%d", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::GUN_NOT_FOUND,
                "充电枪ID: " + std::to_string(gunId),
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::GUN_NOT_FOUND;
        }
    
        // 检查是否有活跃会话
        auto session = getSession(gunId);
        if (!session || !session->isActive()) {
            LOG_WARNING("充电枪 %d 没有活跃会话", gunId);
            return Domain::Models::ErrorCodes::SUCCESS; // 没有活跃会话，视为成功
        }
    
        // 停止会话
        if (!session->stop()) {
            LOG_ERROR("充电枪 %d 无法停止充电会话", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::CHARGING_STOP_FAILED,
                "停止充电会话失败",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::CHARGING_STOP_FAILED;
        }
    
        // 从活跃会话中移除
        m_activeSessions.erase(gunId);
        updateAppState(gunId, AppState::Charged);
    
        LOG_INFO("成功停止充电枪 %d 的充电会话", gunId);
        return Domain::Models::ErrorCodes::SUCCESS;
    }
    catch (const std::exception& e) {
        LOG_ERROR("停止充电失败: %s", e.what());
        
        // 报告异常
            Domain::Common::ErrorHandler::reportException(
                e,
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
    }
}

// 添加新方法getGunState
int ChargingService::getGunState(int gunId, ChargerDataTypes::GunState& state)
{
    try {
        if (!m_gunRepository) {
            LOG_ERROR("充电枪仓储未初始化");
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR,
                "充电枪仓储未初始化",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
        }
        
        auto gun = m_gunRepository->getGunById(gunId);
        if (!gun) {
            LOG_WARNING("无法获取充电枪状态: 无效的充电枪ID=%d", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::GUN_NOT_FOUND,
                "充电枪ID: " + std::to_string(gunId),
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::GUN_NOT_FOUND;
        }
        
        state = gun->getState();
        return Domain::Models::ErrorCodes::SUCCESS;
    }
    catch (const std::exception& e) {
        LOG_ERROR("获取充电枪状态失败: %s", e.what());
        
        // 报告异常
            Domain::Common::ErrorHandler::reportException(
                e,
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
    }
}

// 添加新方法setGunState
int ChargingService::setGunState(int gunId, ChargerDataTypes::GunState newState)
{
    try {
        if (!m_gunRepository) {
            LOG_ERROR("充电枪仓储未初始化");
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR,
                "充电枪仓储未初始化",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
        }
        
        auto gun = m_gunRepository->getGunById(gunId);
        if (!gun) {
            LOG_WARNING("无法设置充电枪状态: 无效的充电枪ID=%d", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::GUN_NOT_FOUND,
                "充电枪ID: " + std::to_string(gunId),
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::GUN_NOT_FOUND;
        }
        
        // 设置新状态
        gun->setState(newState);
        
        // 保存更新
        if (!m_gunRepository->saveGun(gun)) {
            LOG_ERROR("保存充电枪状态失败: ID=%d", gunId);
            
            // 报告错误
            Domain::Common::ErrorHandler::reportError(
                Domain::Models::ErrorCodes::GUN_OPERATION_FAILED,
                "保存充电枪状态失败",
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::GUN_OPERATION_FAILED;
        }
        
        // 发送状态变化信号
        emit gunStateChanged(gunId, newState);
        
        return Domain::Models::ErrorCodes::SUCCESS;
    }
    catch (const std::exception& e) {
        LOG_ERROR("设置充电枪状态失败: %s", e.what());
        
        // 报告异常
            Domain::Common::ErrorHandler::reportException(
                e,
                Infrastructure::ErrorHandling::ErrorLevel::ERROR,
                "ChargingService"
            );
            return Domain::Models::ErrorCodes::SYSTEM_INTERNAL_ERROR;
    }
}

void ChargingService::resetAll()
{
    LOG_INFO("重置所有充电枪和会话");
    
    // 停止所有活跃会话
    for (auto &session_pair : m_activeSessions) {
        int id = session_pair.first;
        ChargingSessionPtr session = session_pair.second;
        if (session) {
            if (session->isActive()) {
                session->stop();
                LOG_INFO("重置充电会话: 枪ID=%d", id);
            }
        }
    }
    m_activeSessions.clear();
    
    // 通过Repository重置所有充电枪
    if (m_gunRepository) {
        auto allGuns = m_gunRepository->getAllGuns();
        for (auto &gun : allGuns) {
            if (gun) {
                int id = gun->getId();
                gun->reset();
                LOG_INFO("重置充电枪: ID=%d", id);
                // 保存重置后的状态
                m_gunRepository->saveGun(gun);
                updateAppState(id, AppState::Standby);
            }
        }
    }
}

ChargingSessionPtr ChargingService::createSession(ChargingGunPtr gun)
{
    if (!gun) {
        LOG_ERROR("无法创建充电会话: 无效的充电枪指针");
        return nullptr;
    }
    
    try {
        return std::make_shared<ChargingSession>(gun);
    } catch (const std::exception &e) {
        LOG_ERROR("创建充电会话失败: %s", e.what());
        return nullptr;
    }
}

BusinessData ChargingService::convertToBusinessData(const ChargingSessionPtr &session) const
{
    BusinessData data;
    
    if (!session) {
        return data;
    }
    
    data.gunId = session->getGunId();
    data.current = session->getCurrent();
    data.voltage = session->getVoltage();
    data.soc = session->getBatteryLevel();
    data.chargingTime = session->getChargingTime();
    data.energy = session->getEnergy();
    data.chargedAmount = session->getChargedAmount();
    
    return data;
}

void ChargingService::updateAppState(int gunId, AppState newState)
{
    auto session = getSession(gunId);
    BusinessData data;
    
    if (session) {
        data = convertToBusinessData(session);
    } else {
        data.gunId = gunId;
        data.soc = 0;
        data.current = 0;
        data.voltage = 0;
    }
    
    emit stateChanged(newState, data);
    LOG_INFO("更新充电枪 %d 应用状态: %d", gunId, newState);
}