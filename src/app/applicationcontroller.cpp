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
    
    // 设置应用程序图标
    QIcon appIcon(":/images/app_icon.svg");
    m_application->setWindowIcon(appIcon);
    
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