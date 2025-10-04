#include "applicationcontroller.h"
#include "../ui/mainwindow/mainwindow.h"
#include "../interface/businessinterface.h"
#include "../statemanagement/uistatemanager.h"
#include "../business/chargerbusiness.h"
#include <QTextCodec>
#include <QFontDatabase>
#include <QStyleFactory>
#include "../infrastructure/logging/logmanager.h"

ApplicationController::ApplicationController(QApplication *app, 
                                          MainWindow *mainWindow,
                                          BusinessInterface *businessInterface,
                                          UIStateManager *uiStateManager,
                                          ChargerBusiness *chargerBusiness,
                                          QObject *parent)
    : QObject(parent)
    , m_application(app)
    , m_mainWindow(mainWindow)
    , m_businessInterface(businessInterface)
    , m_uiStateManager(uiStateManager)
    , m_chargerBusiness(chargerBusiness)
    , m_shouldCleanupMainWindow(mainWindow == nullptr)
    , m_shouldCleanupBusinessInterface(businessInterface == nullptr)
    , m_shouldCleanupUIStateManager(uiStateManager == nullptr)
    , m_shouldCleanupChargerBusiness(chargerBusiness == nullptr)
{
    // 订阅事件总线中的事件
    EventBus::instance()->subscribe<UserActionEvent>([this](const UserActionEvent& event) {
        this->handleUserActionEvent(event);
    });
    
    EventBus::instance()->subscribe<SystemMessageEvent>([this](const SystemMessageEvent& event) {
        this->handleSystemMessageEvent(event);
    });
}

ApplicationController::~ApplicationController()
{
    // 在这个实现中，我们不需要显式取消订阅事件总线中的事件，因为EventBus使用的是函数对象，而不是对象指针。
    // 当控制器被销毁时，lambda函数中捕获的this指针将不再有效，但EventBus不会自动清理这些订阅。
    // 在更完整的实现中，我们可能需要一个更复杂的订阅管理机制。
    
    // 清理资源 - 根据是否是内部创建的来决定是否删除
    if (m_shouldCleanupChargerBusiness && m_chargerBusiness) {
        delete m_chargerBusiness;
        m_chargerBusiness = nullptr;
    }
    
    if (m_shouldCleanupUIStateManager && m_uiStateManager) {
        delete m_uiStateManager;
        m_uiStateManager = nullptr;
    }
    
    if (m_shouldCleanupBusinessInterface && m_businessInterface) {
        delete m_businessInterface;
        m_businessInterface = nullptr;
    }
    
    if (m_shouldCleanupMainWindow && m_mainWindow) {
        delete m_mainWindow;
        m_mainWindow = nullptr;
    }
}

void ApplicationController::createDefaultDependencies()
{
    // 创建必要的默认依赖项
    if (!m_mainWindow) {
        m_mainWindow = new MainWindow();
        m_shouldCleanupMainWindow = true;
    }
    
    if (!m_businessInterface) {
        m_businessInterface = new BusinessInterface();
        m_shouldCleanupBusinessInterface = true;
    }
    
    if (!m_uiStateManager && m_mainWindow && m_businessInterface) {
        m_uiStateManager = new UIStateManager(m_mainWindow, m_businessInterface);
        m_shouldCleanupUIStateManager = true;
    }
    
    if (!m_chargerBusiness && m_businessInterface) {
        m_chargerBusiness = new ChargerBusiness(m_businessInterface);
        m_shouldCleanupChargerBusiness = true;
    }
}

bool ApplicationController::initialize()
{
    // 设置字体和编码
    setupFontAndEncoding();
    
    // 设置应用程序样式
    m_application->setStyle(QStyleFactory::create("Fusion"));
    
    // 设置应用程序图标
    QIcon appIcon(":/images/app_icon.svg");
    m_application->setWindowIcon(appIcon);
    
    // 创建必要的默认依赖项（如果没有通过依赖注入提供）
    createDefaultDependencies();
    
    // 初始化UI状态管理器
    if (m_uiStateManager) {
        m_uiStateManager->initialize();
    }
    
    // 初始化充电桩业务逻辑
    if (m_chargerBusiness && !m_chargerBusiness->initialize()) {
        LOG_ERROR("充电桩业务逻辑初始化失败");
        return false;
    }
    
    // 将充电管理器设置到主窗口
    if (m_mainWindow && m_chargerBusiness) {
        m_mainWindow->setChargeManager(m_chargerBusiness);
    }
    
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
    // 设置UTF-8编码 - 增强版
    // 明确指定locale为C，避免系统locale影响
    setlocale(LC_ALL, "C");
    
    // 强制使用UTF-8编码
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    if (codec) {
        QTextCodec::setCodecForLocale(codec);
        LOG_INFO("System locale codec set to UTF-8");
    } else {
        LOG_WARNING("Failed to set UTF-8 codec for locale");
    }
    
    // 兼容Qt4/Qt5的编码设置
    #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
        QTextCodec::setCodecForCStrings(codec);
        QTextCodec::setCodecForTr(codec);
        LOG_INFO("Qt4 compatibility codecs set");
    #else
        LOG_INFO("Running on Qt5 or newer, codecForCStrings and codecForTr not needed");
    #endif
    
    // 确保环境变量正确设置
    qputenv("QT_FONT_DPI", "96");  // 设置默认DPI
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");  // 禁用高DPI缩放，避免字体问题
    LOG_INFO("Qt environment variables set");
    
    // 加载中文字体，解决中文乱码问题 - 增强版
    QStringList fontPaths = {
        ":/fonts/wqy-microhei.ttf",
        "/home/wqhong/arm-gui-demo/src/resources/fonts/wqy-microhei.ttf",
        "/home/wqhong/arm-gui-demo/src/resources/fonts/wqy-microhei/wqy-microhei.ttc",
        "/usr/share/fonts/wqy-microhei/wqy-microhei.ttc"
    };
    
    bool fontLoaded = false;
    QString loadedFontFamily;
    
    // 尝试从多种路径加载中文字体
    for (const QString &path : fontPaths) {
        LOG_DEBUG("Trying to load font from: %s", path.toStdString().c_str());
        int fontId = QFontDatabase::addApplicationFont(path);
        if (fontId != -1) {
            QString fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
            LOG_INFO("Successfully loaded Chinese font: %s from %s", fontFamily.toStdString().c_str(), path.toStdString().c_str());
            
            loadedFontFamily = fontFamily;
            fontLoaded = true;
            break;
        } else {
            LOG_WARNING("Failed to load font from: %s", path.toStdString().c_str());
        }
    }
    
    // 为应用程序设置全局字体
    if (fontLoaded) {
        // 使用加载的字体
        QFont appFont(loadedFontFamily, 12);
        QApplication::setFont(appFont);
        LOG_INFO("Global application font set to %s, size 12", loadedFontFamily.toStdString().c_str());
    } else {
        // 如果无法加载指定字体，设置系统默认中文字体
        LOG_INFO("Setting default Chinese font family");
        QFont defaultFont;
        defaultFont.setFamily("WenQuanYi Micro Hei, SimHei, Microsoft YaHei, NSimSun, Sans Serif");
        defaultFont.setPointSize(12);
        QApplication::setFont(defaultFont);
    }
    
    // 增强版：为所有UI组件类型明确设置字体
    QStringList widgetTypes = {
        "QWidget", "QLabel", "QPushButton", "QLineEdit", 
        "QComboBox", "QTextEdit", "QGroupBox", "QDialog",
        "QMainWindow", "QMessageBox"
    };
    
    for (const QString &widgetType : widgetTypes) {
        QApplication::setFont(QApplication::font(), widgetType.toUtf8().constData());
        LOG_DEBUG("Font set for widget type: %s", widgetType.toStdString().c_str());
    }
    
    // 检查当前字体设置
    QFont currentFont = QApplication::font();
    LOG_INFO("Final application font: family=%s, size=%d", 
             currentFont.family().toStdString().c_str(), 
             currentFont.pointSize());
    
    // 应用程序名称已在main.cpp中设置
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

void ApplicationController::handleUserActionEvent(const UserActionEvent& event)
{
    LOG_INFO("ApplicationController: 处理用户操作事件 - 操作类型: %d, 充电枪ID: %d", 
             static_cast<int>(event.action), event.gunId);
    
    // 根据用户操作类型执行相应的业务逻辑
    switch (event.action) {
    case UserActionEvent::ScanCodeCharging:
        // 扫码充电操作
        LOG_INFO("ApplicationController: 扫码充电操作，充电枪ID: %d", event.gunId);
        if (m_businessInterface) {
            m_businessInterface->executeBusinessOperation("startCharging", event.gunId);
        }
        break;
    case UserActionEvent::ContinueCharging:
        // 继续充电操作
        LOG_INFO("ApplicationController: 继续充电操作，充电枪ID: %d", event.gunId);
        if (m_businessInterface) {
            m_businessInterface->executeBusinessOperation("continueCharging", event.gunId);
        }
        break;
    case UserActionEvent::ReturnToStandby:
        // 返回待机操作
        LOG_INFO("ApplicationController: 返回待机操作");
        if (m_businessInterface) {
            m_businessInterface->executeBusinessOperation("returnToStandby");
        }
        break;
    case UserActionEvent::ResetIPCConnection:
        // 重置IPC连接操作
        LOG_INFO("ApplicationController: 重置IPC连接操作");
        resetIPCConnection();
        break;
    case UserActionEvent::ToggleFullScreen:
        // 切换全屏/窗口模式操作
        LOG_INFO("ApplicationController: 切换全屏/窗口模式操作");
        if (m_mainWindow) {
            m_mainWindow->toggleFullScreen();
        }
        break;
    default:
        LOG_DEBUG("ApplicationController: 未处理的用户操作类型");
        break;
    }
}

void ApplicationController::handleSystemMessageEvent(const SystemMessageEvent& event)
{
    LOG_INFO("ApplicationController: 处理系统消息事件 - 消息类型: %d, 消息内容: %s", 
             static_cast<int>(event.type), event.message.toStdString().c_str());
    
    // 根据消息类型执行相应的处理
    switch (event.type) {
    case SystemMessageEvent::Error:
        // 显示系统错误消息
        LOG_ERROR("ApplicationController: 系统错误: %s", event.message.toStdString().c_str());
        if (m_mainWindow) {
            m_mainWindow->showErrorMessage(event.message);
        }
        break;
    case SystemMessageEvent::Info:
        // 显示系统通知消息
        LOG_INFO("ApplicationController: 系统通知: %s", event.message.toStdString().c_str());
        if (m_mainWindow) {
            m_mainWindow->showNotification(event.message);
        }
        break;
    case SystemMessageEvent::Warning:
        // 显示系统警告消息
        LOG_WARNING("ApplicationController: 系统警告: %s", event.message.toStdString().c_str());
        if (m_mainWindow) {
            m_mainWindow->showNotification(event.message);
        }
        break;
    case SystemMessageEvent::Success:
        // 显示系统成功消息
        LOG_INFO("ApplicationController: 系统成功: %s", event.message.toStdString().c_str());
        if (m_mainWindow) {
            m_mainWindow->showNotification(event.message);
        }
        break;
    default:
        LOG_DEBUG("ApplicationController: 未处理的系统消息类型");
        break;
    }
}