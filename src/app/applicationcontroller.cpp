#include "applicationcontroller.h"
#include "../ui/mainwindow/mainwindow.h"
#include "../interface/businessinterface.h"
#include "../statemanagement/uistatemanager.h"
#include "../business/chargerbusiness.h"
#include <QTextCodec>
#include <QFontDatabase>
#include <QStyleFactory>
#include <QDebug>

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
    qInfo() << "ApplicationController::initialize() 开始初始化应用程序";
    
    // 设置字体和编码
    setupFontAndEncoding();
    
    // 创建主窗口
    m_mainWindow = new MainWindow();
    qInfo() << "主窗口创建完成";
    
    // 创建业务接口
    m_businessInterface = new BusinessInterface(this);
    qInfo() << "业务接口创建完成";
    
    // 创建UI状态管理器，传入正确的参数
    m_uiStateManager = new UIStateManager(m_mainWindow, m_businessInterface, this);
    qInfo() << "UI状态管理器创建完成";
    
    // 初始化UI状态管理器
    m_uiStateManager->initialize();
    qInfo() << "UI状态管理器初始化完成";
    
    // 创建充电业务逻辑
    m_chargerBusiness = new ChargerBusiness(m_businessInterface);
    qInfo() << "充电业务逻辑创建完成";
    
    // 将充电管理器设置到主窗口
    m_mainWindow->setChargeManager(m_chargerBusiness);
    qInfo() << "充电管理器已设置到主窗口";
    
    // 初始化充电业务
    if (!m_chargerBusiness->initialize()) {
        qCritical() << "充电业务初始化失败";
        return false;
    }
    
    qInfo() << "ApplicationController::initialize() 初始化完成";
    return true;
}

int ApplicationController::start()
{
    qInfo() << "ApplicationController::start() 开始启动应用程序";
    
    // 先显示主窗口，确保UI更新在可见窗口上进行
    m_mainWindow->show();
    qInfo() << "主窗口已显示";
    
    // 添加短暂延迟，确保窗口完全可见后再触发状态切换
    QThread::msleep(500); // 延迟500毫秒
    
    // 强制刷新主窗口
    m_mainWindow->update();
    m_mainWindow->repaint();
    QCoreApplication::processEvents();
    
    // 设置UI初始化标志为true，触发状态切换
    qInfo() << "设置UI初始化标志为true";
    m_businessInterface->setUiInitialized(true);
    
    // 启动充电业务
    qInfo() << "准备启动充电业务";
    m_chargerBusiness->start();
    qInfo() << "充电业务已启动";
    
    qInfo() << "ApplicationController::start() 应用程序启动完成";
    
    // 运行应用程序的事件循环
    qInfo() << "准备进入事件循环";
    int result = m_application->exec();
    
    // 停止业务逻辑
    qInfo() << "事件循环已退出，准备停止充电业务";
    m_chargerBusiness->stop();
    qInfo() << "充电业务已停止";
    
    return result;
}

void ApplicationController::resetIPCConnection()
{
    qInfo() << "ApplicationController::resetIPCConnection() 重置IPC连接";
    
    if (m_chargerBusiness) {
        m_chargerBusiness->resetIPCConnection();
    } else {
        qWarning() << "充电业务实例不存在，无法重置IPC连接";
    }
}

void ApplicationController::setupFontAndEncoding()
{
    qInfo() << "ApplicationController::setupFontAndEncoding() 设置字体和编码";
    
    // 设置默认编码为UTF-8
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    
    // 尝试多种字体路径，包括绝对路径和相对路径
    const QStringList fontPaths = {
        "../resources/fonts/simhei.ttf",
        "resources/fonts/simhei.ttf",
        "/home/wqhong/arm-gui-demo/resources/fonts/simhei.ttf",
        "../resources/fonts/simsun.ttc",
        "resources/fonts/simsun.ttc",
        "/home/wqhong/arm-gui-demo/resources/fonts/simsun.ttc"
    };
    
    bool fontLoaded = false;
    QString fontFamily;
    
    // 尝试加载中文字体
    for (const QString &fontPath : fontPaths) {
        int fontId = QFontDatabase::addApplicationFont(fontPath);
        if (fontId != -1) {
            fontFamily = QFontDatabase::applicationFontFamilies(fontId).at(0);
            qInfo() << "成功加载字体:" << fontFamily << "from" << fontPath;
            fontLoaded = true;
            break;
        }
    }
    
    // 设置全局字体
    QFont appFont;
    if (fontLoaded) {
        appFont.setFamily(fontFamily);
    } else {
        // 如果自定义字体加载失败，使用系统默认中文字体
        appFont.setFamily("WenQuanYi Micro Hei, Heiti TC, SimHei, Microsoft YaHei, Arial Unicode MS, FreeSans");
        qWarning() << "无法加载指定的中文字体，使用系统默认字体";
    }
    
    appFont.setPointSize(12);
    m_application->setFont(appFont);
    
    // 设置字体渲染提示
    QFont::insertSubstitution("SimHei", "WenQuanYi Micro Hei");
    QFont::insertSubstitution("Microsoft YaHei", "WenQuanYi Micro Hei");
    
    qInfo() << "ApplicationController::setupFontAndEncoding() 字体和编码设置完成";
}