#ifndef LOGGER_C_INTERFACE_H
#define LOGGER_C_INTERFACE_H

#include <stdint.h>
#include <stdbool.h>

#if defined(_WIN32) || defined(__WIN32__) || defined(WIN32)
#if defined(LOGGER_C_EXPORTS)
#define LOGGER_C_API __declspec(dllexport)
#else
#define LOGGER_C_API __declspec(dllimport)
#endif
#else
#define LOGGER_C_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} CLogLevel;

LOGGER_C_API void Logger_Init(const char* processTag, CLogLevel minLevel);
LOGGER_C_API void Logger_SetProcessTag(const char* processTag);
LOGGER_C_API void Logger_SetLogLevel(CLogLevel level);
LOGGER_C_API CLogLevel Logger_GetLogLevel(void);

LOGGER_C_API void Logger_Print(CLogLevel level,
                               const char* file,
                               int32_t line,
                               const char* func,
                               const char* message);

LOGGER_C_API void Logger_Debug(const char* file, int32_t line, const char* func, const char* message);
LOGGER_C_API void Logger_Info(const char* file, int32_t line, const char* func, const char* message);
LOGGER_C_API void Logger_Warn(const char* file, int32_t line, const char* func, const char* message);
LOGGER_C_API void Logger_Error(const char* file, int32_t line, const char* func, const char* message);
LOGGER_C_API void Logger_Fatal(const char* file, int32_t line, const char* func, const char* message);

#ifdef __cplusplus
}
#endif

#endif // LOGGER_C_INTERFACE_H