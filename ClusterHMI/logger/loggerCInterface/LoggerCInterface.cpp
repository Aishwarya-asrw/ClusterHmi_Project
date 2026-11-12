#include "LoggerCInterface.h"
#include "Logger.h"

static LogLevel toCppLogLevel(CLogLevel level) {
    switch (level) {
    case LOG_LEVEL_DEBUG:   return LogLevel::Debug;
    case LOG_LEVEL_INFO:    return LogLevel::Info;
    case LOG_LEVEL_WARNING: return LogLevel::Warning;
    case LOG_LEVEL_ERROR:   return LogLevel::Error;
    case LOG_LEVEL_FATAL:   return LogLevel::Fatal;
    default:                return LogLevel::Debug;
    }
}

static CLogLevel toCLogLevel(LogLevel level) {
    switch (level) {
    case LogLevel::Debug:   return LOG_LEVEL_DEBUG;
    case LogLevel::Info:    return LOG_LEVEL_INFO;
    case LogLevel::Warning: return LOG_LEVEL_WARNING;
    case LogLevel::Error:   return LOG_LEVEL_ERROR;
    case LogLevel::Fatal:   return LOG_LEVEL_FATAL;
    default:                return LOG_LEVEL_DEBUG;
    }
}

extern "C" {

void Logger_Init(const char* processTag, CLogLevel minLevel) {
    Logger::getInstance().init(processTag ? processTag : "HMI", toCppLogLevel(minLevel));
}

void Logger_SetProcessTag(const char* processTag) {
    Logger::getInstance().setProcessTag(processTag ? processTag : "HMI");
}

void Logger_SetLogLevel(CLogLevel level) {
    Logger::getInstance().setLogLevel(toCppLogLevel(level));
}

CLogLevel Logger_GetLogLevel(void) {
    return toCLogLevel(Logger::getInstance().getLogLevel());
}

void Logger_Print(CLogLevel level,
                  const char* file,
                  int32_t line,
                  const char* func,
                  const char* message) {
    Logger::getInstance().print(
        toCppLogLevel(level),
        file ? file : "unknown",
        line,
        func ? func : "unknown",
        message ? message : ""
        );
}

void Logger_Debug(const char* file, int32_t line, const char* func, const char* message) {
    Logger_Print(LOG_LEVEL_DEBUG, file, line, func, message);
}

void Logger_Info(const char* file, int32_t line, const char* func, const char* message) {
    Logger_Print(LOG_LEVEL_INFO, file, line, func, message);
}

void Logger_Warn(const char* file, int32_t line, const char* func, const char* message) {
    Logger_Print(LOG_LEVEL_WARNING, file, line, func, message);
}

void Logger_Error(const char* file, int32_t line, const char* func, const char* message) {
    Logger_Print(LOG_LEVEL_ERROR, file, line, func, message);
}

void Logger_Fatal(const char* file, int32_t line, const char* func, const char* message) {
    Logger_Print(LOG_LEVEL_FATAL, file, line, func, message);
}

}