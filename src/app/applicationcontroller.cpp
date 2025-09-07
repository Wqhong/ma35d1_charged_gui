#include "applicationcontroller.h"
#include "../mainwindow.h"
#include "../common/businessinterface.h"
#include "../common/uistatemanager.h"
#include "../test/testbusinessmodule.h"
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
    , m_testBusinessModule(nullptr)
{
}

ApplicationController::~ApplicationController()
{
    // 清理资源
    if (m_testBusinessModule) {
        delete m_testBusinessModule;
        m_testBusinessModule = nullptr;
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
    
    // 创建主窗口
    m_mainWindow = new MainWindow();
    
    // 创建业务接口（中间层）
    m_businessInterface = new BusinessInterface();
    
    // 创建UI状态管理器
    m_uiStateManager = new UIStateManager(m_mainWindow, m_businessInterface);
    m_uiStateManager->initialize();
    
    // 创建测试业务模块
    m_testBusinessModule = new TestBusinessModule(m_businessInterface);
    
    return true;
}

int ApplicationController::start()
{
    // 显示主窗口
    m_mainWindow->show();
    
    // 开始模拟业务流程
    m_testBusinessModule->startSimulation();
    
    // 运行应用程序的事件循环
    int result = m_application->exec();
    
    // 停止模拟业务流程
    m_testBusinessModule->stopSimulation();
    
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
    
    // 设置中文字体支持
    QFont font;
    QFontDatabase fontDB;
    
    // 尝试加载嵌入式字体
    int fontId = fontDB.addApplicationFont(":/fonts/wqy-microhei.ttf");
    if (fontId != -1) {
        QStringList fontFamilies = fontDB.applicationFontFamilies(fontId);
        if (!fontFamilies.isEmpty()) {
            font.setFamily(fontFamilies.at(0));
            qDebug() << "Loaded embedded font: " << fontFamilies.at(0);
        }
    } else {
        // 如果嵌入式字体加载失败，使用字体回退机制
        font.setFamily("SimHei, WenQuanYi Micro Hei, Heiti TC, Microsoft YaHei, Arial Unicode MS, FreeSans");
        qDebug() << "Embedded font loading failed, using fallback fonts.";
    }
    
    font.setStyleStrategy(QFont::PreferAntialias);
    m_application->setFont(font);
    
    // 验证字体是否设置成功
    if (!fontDB.hasFamily(font.family())) {
        qWarning() << "No Chinese font found. Please install Chinese fonts.";
    }
}