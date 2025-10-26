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

# 根据构建类型设置可执行文件名称
if(BUILD_FOR_ARM)
    set(GUI_TARGET_NAME ArmChargerGUI)
else()
    set(GUI_TARGET_NAME LinuxChargerGUI)
endif()

# 添加自定义目标，在构建开始时删除旧的可执行文件
add_custom_target(
    clean_old_target
    COMMAND ${CMAKE_COMMAND} -E remove -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${GUI_TARGET_NAME}"
    COMMENT "Removing old executable: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${GUI_TARGET_NAME}"
)

# 查找Qt包
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# 添加头文件搜索路径
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${ROOT_DIR}/api
)

# 添加源文件
set(GUI_SOURCES
    presentation/ui/mainwindow/mainwindow.cpp
    application/impl/businessinterfaceimpl.cpp
    presentation/statemanagement/uistatemanager.cpp
    application/services/applicationcontroller.cpp
    application/usecases/chargerbusiness.cpp
    presentation/ui/components/basewidget.cpp
    presentation/ui/components/standbystatuswidget.cpp
    presentation/ui/components/startingstatuswidget.cpp
    presentation/ui/components/chargingstatuswidget.cpp
    presentation/ui/components/chargedstatuswidget.cpp
    presentation/ui/components/maintenancewidget.cpp
    infrastructure/eventbus/eventbus.cpp
    infrastructure/eventbus/eventbus.h
    infrastructure/eventbus/applicationevents.h
    # ConfigManager相关文件已删除，因为未被使用
    domain/models/charginggun.cpp
    domain/models/chargingsession.cpp
    domain/services/chargingservice.cpp
    domain/repositories/memorysessionrepository.cpp
    domain/repositories/memorycharginggunrepository.cpp
)

# 添加头文件
set(GUI_HEADERS
    application/usecases/chargerbusiness.h
    presentation/ui/mainwindow/mainwindow.h
    api/businessinterface.h
    # 删除对qt_ui_types.h的引用，该文件已被清理
    presentation/statemanagement/uistatemanager.h
    application/services/applicationcontroller.h
    presentation/ui/components/basewidget.h
    presentation/ui/components/standbystatuswidget.h
    presentation/ui/components/startingstatuswidget.h
    presentation/ui/components/chargingstatuswidget.h
    presentation/ui/components/chargedstatuswidget.h
    presentation/ui/components/maintenancewidget.h
    domain/repositories/standbyinterface.h
    domain/repositories/startinginterface.h
    domain/repositories/charginginterface.h
    domain/repositories/chargedinterface.h
    domain/repositories/maintenanceinterface.h
    domain/models/charginggun.h
    domain/models/chargingsession.h
    domain/services/chargingservice.h
    domain/repositories/sessionrepository.h
    domain/repositories/memorysessionrepository.h
    domain/repositories/charginggunrepository.h
    domain/repositories/memorycharginggunrepository.h
    # errorhandler.h已删除，因为未被使用
)

# 添加UI文件
set(GUI_FORMS
    presentation/ui/mainwindow/mainwindow.ui
    presentation/ui/components/basewidget.ui
    presentation/ui/components/standbystatuswidget.ui
    presentation/ui/components/startingstatuswidget.ui
    presentation/ui/components/chargingstatuswidget.ui
    presentation/ui/components/chargedstatuswidget.ui
    presentation/ui/components/maintenancewidget.ui
)

# 添加资源文件
set(GUI_RESOURCES
    presentation/ui/resources/resources.qrc
)

# 设置包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/api
    ${CMAKE_CURRENT_SOURCE_DIR}/application/services
    ${CMAKE_CURRENT_SOURCE_DIR}/application/usecases
    ${CMAKE_CURRENT_SOURCE_DIR}/domain
    # common目录下的utils和resources已移动/删除
    ${CMAKE_CURRENT_SOURCE_DIR}/domain/models
    ${CMAKE_CURRENT_SOURCE_DIR}/domain/repositories
    ${CMAKE_CURRENT_SOURCE_DIR}/domain/services
    ${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/communication
    ${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/config
    ${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/errorhandling
    ${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/eventbus
    ${CMAKE_CURRENT_SOURCE_DIR}/infrastructure/logging
    ${CMAKE_CURRENT_SOURCE_DIR}/presentation/statemanagement
    ${CMAKE_CURRENT_SOURCE_DIR}/presentation/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/presentation/ui/components
    ${CMAKE_CURRENT_SOURCE_DIR}/presentation/ui/mainwindow
    ${CMAKE_CURRENT_SOURCE_DIR}/presentation/ui/resources
)

# 创建主函数文件
set(MAIN_SOURCE
    application/services/main.cpp
)

# 创建GUI可执行文件
add_executable(${GUI_TARGET_NAME} ${MAIN_SOURCE} ${GUI_SOURCES} ${GUI_HEADERS} ${GUI_FORMS} ${GUI_RESOURCES})
add_dependencies(${GUI_TARGET_NAME} clean_old_target)

# 使用Qt的自动MOC、UIC、RCC
set_target_properties(${GUI_TARGET_NAME} PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 添加基础设施模块目录
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/infrastructure)

# 链接Qt库和各模块
target_link_libraries(${GUI_TARGET_NAME} PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    infrastructure
    ${CMAKE_DL_LIBS}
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
    add_dependencies(LinuxControlTest clean_old_target)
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
    add_dependencies(ArmControlTest clean_old_target)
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
    add_dependencies(ChargerGUIDebug clean_old_target)
   # 链接Qt库和各模块
target_link_libraries(ChargerGUIDebug PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        eventbus
        config
        errorhandling
        logging
        communication
    )
    set_target_properties(ChargerGUIDebug PROPERTIES
        AUTOMOC ON
        AUTOUIC ON
        AUTORCC ON
    )
endif()