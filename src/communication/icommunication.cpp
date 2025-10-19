#include "icommunication.h"
#include "ipc_communication_adapter.h"
#include <memory>

// 实现CommunicationFactory类的createCommunication方法
std::shared_ptr<ICommunication> CommunicationFactory::createCommunication(
    CommunicationFactory::CommunicationType type, 
    const std::string& connectionString) {
    
    if (type == CommunicationFactory::IPC) {
        // 为了简化测试，直接返回一个不使用Qt父对象管理的适配器
        // 在实际应用中应该正确管理Qt对象的生命周期
        return std::shared_ptr<ICommunication>(
            new IpcCommunicationAdapter(connectionString, nullptr)
        );
    }
    
    // 其他通信类型暂未实现
    return nullptr;
}