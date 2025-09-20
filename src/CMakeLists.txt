# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(ArmChargerGUI VERSION 1.0 LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CXX_STANDARD_REQUIRED ON)

# 构建选项 - 是否为ARM平台构建
option(BUILD_FOR_ARM "Build for ARM platform" OFF)

# 获取项目根目录
get_filename_component(ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)

# 输出目录设置
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${ROOT_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${ROOT_DIR}/lib)

# 如果是ARM平台构建
if(BUILD_FOR_ARM)
    message("-- 配置ARM构建...")
    
    # 只有在实际的交叉编译环境中才设置特定的架构选项
    # 检查是否使用了ARM交叉编译器
    if(CMAKE_CXX_COMPILER MATCHES "aarch64" OR CMAKE_CXX_COMPILER MATCHES "arm")
        # 根据编译器自动设置架构选项
        if(CMAKE_CXX_COMPILER MATCHES "aarch64")
            message("-- 检测到aarch64编译器，设置相应的编译选项")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv8-a")
        elseif(CMAKE_CXX_COMPILER MATCHES "arm")
            message("-- 检测到arm编译器，设置相应的编译选项")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv7-a")
        endif()
    else()
        message("-- 在非交叉编译环境中，跳过ARM特定编译选项设置")
    endif()
    
    # 设置可执行文件名称
    set(GUI_TARGET_NAME ArmChargerGUI)
else()
    # 本地构建
    set(GUI_TARGET_NAME LinuxChargerGUI)
endif()

# 查找Qt包
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# 添加源文件
set(GUI_SOURCES
    app/main.cpp
    ui/mainwindow/mainwindow.cpp
    interface/businessinterface.cpp
    statemanagement/uistatemanager.cpp
    app/applicationcontroller.cpp
    business/chargerbusiness.cpp
    communication/ipcclient.cpp
    ui/components/basewidget.cpp
    ui/components/standbystatuswidget.cpp
    ui/components/startingstatuswidget.cpp
    ui/components/chargingstatuswidget.cpp
    ui/components/chargedstatuswidget.cpp
    ui/components/maintenancewidget.cpp
)

# 添加头文件
set(GUI_HEADERS
    communication/ipcclient.h
    business/chargerbusiness.h
    ui/mainwindow/mainwindow.h
    ${ROOT_DIR}/api/appstates.h
    interface/businessinterface.h
    statemanagement/uistatemanager.h
    app/applicationcontroller.h
    ui/components/basewidget.h
    ui/components/standbystatuswidget.h
    ui/components/startingstatuswidget.h
    ui/components/chargingstatuswidget.h
    ui/components/chargedstatuswidget.h
    ui/components/maintenancewidget.h
    data/standbyinterface.h
    data/startinginterface.h
    data/charginginterface.h
    data/chargedinterface.h
    data/maintenanceinterface.h
)

# 添加UI文件
set(GUI_FORMS
    ui/mainwindow/mainwindow.ui
    ui/components/basewidget.ui
    ui/components/standbystatuswidget.ui
    ui/components/startingstatuswidget.ui
    ui/components/chargingstatuswidget.ui
    ui/components/chargedstatuswidget.ui
    ui/components/maintenancewidget.ui
)

# 添加资源文件
set(GUI_RESOURCES
    resources/resources.qrc
)

# 设置包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/business
    ${CMAKE_CURRENT_SOURCE_DIR}/communication
    ${CMAKE_CURRENT_SOURCE_DIR}/data
    ${CMAKE_CURRENT_SOURCE_DIR}/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/statemanagement
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/components
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/mainwindow
    ${CMAKE_CURRENT_SOURCE_DIR}/resources
    ${ROOT_DIR}/api
)

# 创建GUI可执行文件
add_executable(${GUI_TARGET_NAME} ${GUI_SOURCES} ${GUI_HEADERS} ${GUI_FORMS} ${GUI_RESOURCES})

# 使用Qt的自动MOC、UIC、RCC
set_target_properties(${GUI_TARGET_NAME} PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 链接Qt库
target_link_libraries(${GUI_TARGET_NAME} PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)

# 设置定义
target_compile_definitions(${GUI_TARGET_NAME} PRIVATE
    QT_DISABLE_DEPRECATED_BEFORE=0x050000
)

# 安装配置
install(TARGETS ${GUI_TARGET_NAME}
    RUNTIME DESTINATION bin
)

# 为了生成四个不同的可执行文件，我们将添加额外的构建选项
# 1. 测试版本 - 本地Linux构建
option(BUILD_LINUX_TEST "Build Linux test version" OFF)
if(BUILD_LINUX_TEST)
    add_executable(LinuxControlTest
        ${ROOT_DIR}/simu_test/charger_control_base.cpp
        ${ROOT_DIR}/simu_test/custom_charger_control.cpp
    )
    target_include_directories(LinuxControlTest PRIVATE
        ${ROOT_DIR}/simu_test
        ${ROOT_DIR}/api
    )
    target_link_libraries(LinuxControlTest PRIVATE pthread)
endif()

# 2. 测试版本 - ARM构建
option(BUILD_ARM_TEST "Build ARM test version" OFF)
if(BUILD_ARM_TEST)
    add_executable(ArmControlTest
        ${ROOT_DIR}/simu_test/charger_control_base.cpp
        ${ROOT_DIR}/simu_test/custom_charger_control.cpp
    )
    target_include_directories(ArmControlTest PRIVATE
        ${ROOT_DIR}/simu_test
        ${ROOT_DIR}/api
    )
    target_link_libraries(ArmControlTest PRIVATE pthread)
endif()

# 3. 开发版本 - 添加更多调试信息
option(BUILD_DEBUG_VERSION "Build debug version" OFF)
if(BUILD_DEBUG_VERSION)
    add_executable(ChargerGUIDebug ${GUI_SOURCES} ${GUI_HEADERS} ${GUI_FORMS} ${GUI_RESOURCES})
    target_compile_definitions(ChargerGUIDebug PRIVATE
        QT_DISABLE_DEPRECATED_BEFORE=0x050000
        DEBUG_MODE=1
    )
    target_compile_options(ChargerGUIDebug PRIVATE -g -O0)
    target_link_libraries(ChargerGUIDebug PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
    )
    set_target_properties(ChargerGUIDebug PROPERTIES
        AUTOMOC ON
        AUTOUIC ON
        AUTORCC ON
    )
endif()