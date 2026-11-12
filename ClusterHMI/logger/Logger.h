#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <utility>

// If Qt Core is available in the current translation unit, provide QString conversion
#if defined(QT_CORE_LIB) || defined(QT_VERSION) || __has_include(<QString>)
#include <QString>
inline std::string formatArg(const QString& str) {
    return str.toStdString();
}
#endif

// Generic fallback: passes standard types straight to ostream
template <typename T>
inline decltype(auto) formatArg(T&& val) {
    return std::forward<T>(val);
}

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error,
    Fatal
};

class Logger {
public:
    static Logger& getInstance();

    void init(const std::string& processTag = "HMI", LogLevel minLevel = LogLevel::Debug);
    void setLogLevel(LogLevel level);
    LogLevel getLogLevel() const;
    void setProcessTag(const std::string& processTag);
    const char* levelToString(LogLevel level) const;

    void print(LogLevel level,
               const char* file,
               int line,
               const char* func,
               const std::string& message);

    // Variadic log using formatArg() to handle QString, std::string, numbers, and pointers
    template <typename... Args>
    void log(LogLevel level, const char* file, int line, const char* func, Args&&... args) {
        if (level < m_minLevel) {
            return;
        }

        std::ostringstream oss;
        (oss << ... << formatArg(std::forward<Args>(args)));
        print(level, file, line, func, oss.str());
    }

private:
    Logger();
    ~Logger() = default;

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    std::string m_processTag;
    LogLevel m_minLevel;
};

#define LOG_DEBUG(...)   Logger::getInstance().log(LogLevel::Debug,   __FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)
#define LOG_INFO(...)    Logger::getInstance().log(LogLevel::Info,    __FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)
#define LOG_WARNING(...) Logger::getInstance().log(LogLevel::Warning, __FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)
#define LOG_ERROR(...)   Logger::getInstance().log(LogLevel::Error,   __FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)
#define LOG_FATAL(...)   Logger::getInstance().log(LogLevel::Fatal,   __FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)