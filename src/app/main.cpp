#include <QApplication>
#include "applicationcontroller.h"
#include "../infrastructure/logging/logmanager.h"
#include <QTextCodec>

int main(int argc, char *argv[]) {
    // 1. 设置环境变量，确保系统使用UTF-8编码
    qputenv("LC_CTYPE", "en_US.UTF-8");
    qputenv("LANG", "en_US.UTF-8");
    qputenv("LC_ALL", "en_US.UTF-8");
    
    // 初始化日志系统 - 直接使用LogManager
    LogManager::getInstance()->initialize(LogLevel::DEBUG, "/tmp/charger_gui.log", 1024 * 1024);
    
    // 2. 创建Qt应用程序实例
    QApplication a(argc, argv);
    
    // 3. 提前设置应用程序名称和显示名称
    QString appName = "Charger Company Limited";
    a.setApplicationName(appName);
    a.setApplicationDisplayName(appName);
    
    // 4. 设置全局编码
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    
    // 创建应用程序控制器
    ApplicationController controller(&a);
    
    // 初始化应用程序
    if (controller.initialize()) {
        // 启动应用程序
        int result = controller.start();
        
        // 关闭日志系统
        LogManager::getInstance()->shutdown();
        
        return result;
    }
    
    // 关闭日志系统
    LogManager::getInstance()->shutdown();
    
    return -1;
}