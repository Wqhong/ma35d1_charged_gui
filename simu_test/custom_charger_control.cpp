#include "charger_control_base.h"
#include <iostream>
#include <signal.h>
#include "charger_control_base.h"

// 全局实例指针，用于信号处理
ChargerControlBase* g_chargerControl = nullptr;

// 信号处理函数
void signalHandler(int signal) {
    std::cout << "接收到信号：" << signal << "，正在退出程序..." << std::endl;
    if (g_chargerControl) {
        g_chargerControl->stop();
    }
}

// 自定义业务逻辑类 - 继承基类
class CustomChargerControl : public ChargerControlBase {
protected:
    // 实现状态变化处理方法 - 保持与LinuxControlTest一致的黑盒行为
    void processStateChange(const StatusMessage& status) override {
        // 不输出额外的业务逻辑日志，保持黑盒行为与LinuxControlTest一致
    }

    // 重写模拟充电过程方法 - 保持与LinuxControlTest一致
    void simulateCharging() override {
        // 直接调用基类方法，不添加额外的日志输出
        ChargerControlBase::simulateCharging();
    }

private:
    // 保持空的私有部分，与LinuxControlTest保持一致的黑盒行为
};

// 主函数
int main() {
    // 创建自定义充电控制实例
    CustomChargerControl chargerControl;

    // 设置全局指针，用于信号处理
    g_chargerControl = &chargerControl;

    // 注册信号处理函数
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    std::cout << "Charger Control Test Process Started" << std::endl;

    // 初始化
    if (!chargerControl.initialize()) {
        std::cerr << "初始化失败" << std::endl;
        return 1;
    }

    // 运行
    chargerControl.run();

    // 清理
    chargerControl.cleanup();

    return 0;
}