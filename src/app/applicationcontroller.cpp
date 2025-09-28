#include "applicationcontroller.h"
#include "../ui/mainwindow/mainwindow.h"
#include "../interface/businessinterface.h"
#include "../statemanagement/uistatemanager.h"
#include "../business/chargerbusiness.h"
#include <QTextCodec>
#include <QFontDatabase>
#include <QStyleFactory>
#include "../log/logmanager.h"

ApplicationController::ApplicationController(QApplication *app, QObject *parent)
    : QObject(parent)
    , m_application(app)
    , m_mainWindow(nullptr)
    , m_businessInterface(nullptr)
    , m_uiStateManager(nullptr)
    , m_chargerBusiness(nullptr)
{
}

ApplicationController::~ApplicationController()
{
    // 清理资源
    if (m_chargerBusiness) {
        delete m_chargerBusiness;
        m_chargerBusiness = nullptr;
    }
    
    if (m_uiStateManager) {
        delete m_uiStateManager;
        m_uiStateManager = nullptr;
    }
    
    if (m_businessInterface) {
        delete m_businessInterface;
        m_businessInterface = nullptr;
    }
    
    if (m_mainWindow) {
        delete m_mainWindow;
        m_mainWindow = nullptr;
    }
}

bool ApplicationController::initialize()
{
    // 设置字体和编码
    setupFontAndEncoding();
    
    // 设置应用程序样式
    m_application->setStyle(QStyleFactory::create("Fusion"));
    
    // 设置应用程序图标和标题
    QIcon appIcon(":/images/app_icon.svg");
    m_application->setWindowIcon(appIcon);
    m_application->setApplicationName(QString::fromUtf8("薯条充电有限公司"));
    
    // 创建主窗口
    m_mainWindow = new MainWindow();
    
    // 创建业务接口（中间层）
    m_businessInterface = new BusinessInterface();
    
    // 创建UI状态管理器
    m_uiStateManager = new UIStateManager(m_mainWindow, m_businessInterface);
    m_uiStateManager->initialize();
    
    // 创建充电桩业务逻辑
    m_chargerBusiness = new ChargerBusiness(m_businessInterface);
    if (!m_chargerBusiness->initialize()) {
        LOG_ERROR("充电桩业务逻辑初始化失败");
        return false;
    }
    
    // 将充电管理器设置到主窗口
    m_mainWindow->setChargeManager(m_chargerBusiness);
    
    return true;
}

int ApplicationController::start()
{
    // 显示主窗口
    m_mainWindow->show();
    
    // 启动业务逻辑
    m_chargerBusiness->start();
    
    // 运行应用程序的事件循环
    int result = m_application->exec();
    
    // 停止业务逻辑
    m_chargerBusiness->stop();
    
    return result;
}

void ApplicationController::setupFontAndEncoding()
{
    // 设置UTF-8编码
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QTextCodec::setCodecForLocale(codec);
    
    // 兼容Qt4/Qt5的编码设置
    #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
        QTextCodec::setCodecForCStrings(codec);
        QTextCodec::setCodecForTr(codec);
    #endif
}

void ApplicationController::resetIPCConnection()
{
    LOG_INFO("ApplicationController: 开始重置IPC连接");
    
    if (m_chargerBusiness) {
        m_chargerBusiness->resetIPCConnection();
    } else {
        LOG_WARNING("ApplicationController: 充电业务实例不存在，无法重置IPC连接");
    }
    
    LOG_INFO("ApplicationController: IPC连接重置操作已发送");
}