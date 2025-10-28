#ifndef LOGMANAGER_MOCK_H
#define LOGMANAGER_MOCK_H

#include <cstdio>
#include <cstdarg>
#include <string>

class LogManager {
private:
    LogManager() {}

public:
    // 使用局部静态变量实现单例模式，避免多文件链接时的重复定义问题
    static LogManager* getInstance() {
        static LogManager instance;
        return &instance;
    }

    // 在单元测试中，只输出错误级别日志，减少输出量
    void debug(const char* format, ...) {
        // 不输出调试日志
        va_list args;
        va_start(args, format);
        va_end(args);
    }

    void info(const char* format, ...) {
        // 不输出信息日志
        va_list args;
        va_start(args, format);
        va_end(args);
    }

    void warning(const char* format, ...) {
        // 不输出警告日志
        va_list args;
        va_start(args, format);
        va_end(args);
    }

    void error(const char* format, ...) {
        // 只输出错误日志
        va_list args;
        va_start(args, format);
        printf("[ERROR] ");
        vprintf(format, args);
        printf("\n");
        va_end(args);
    }
};

#endif // LOGMANAGER_MOCK_H