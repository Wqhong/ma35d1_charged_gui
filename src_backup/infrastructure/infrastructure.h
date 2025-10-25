#ifndef INFRASTRUCTURE_H
#define INFRASTRUCTURE_H

/**
 * @brief 基础设施模块统一入口头文件
 * 
 * 包含所有基础设施模块的公共头文件，提供统一的使用接口。
 */

// 日志模块
#include "logging/Logger.h"
#include "logging/LogFactory.h"
#include "logging/LogLevel.h"

// 事件总线模块
#include "eventbus/IEvent.h"
#include "eventbus/IEventBus.h"
#include "eventbus/BaseEvent.h"
#include "eventbus/EventBus.h"

// 配置管理模块
#include "config/IConfigManager.h"
#include "config/ConfigManager.h"

// 错误处理模块
#include "errorhandling/IErrorHandler.h"
#include "errorhandling/StdErrorHandler.h"
#include "errorhandling/ErrorHandlerManager.h"

#endif // INFRASTRUCTURE_H