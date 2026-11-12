#include "Logger.h"

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger()
    : m_processTag("HMI")
    , m_minLevel(LogLevel::Debug) {
}

void Logger::init(const std::string& processTag, LogLevel minLevel) {
    m_processTag = processTag;
    m_minLevel = minLevel;

    std::cout << "[INFO][" << m_processTag << "] Logger initialized. Minimum Level: "
              << levelToString(m_minLevel) << std::endl;
}

void Logger::print(LogLevel level,
                   const char* file,
                   int line,
                   const char* func,
                   const std::string& message) {
    if (level < m_minLevel) {
        return;
    }

    std::cout << "[" << levelToString(level) << "]"
              << "[" << m_processTag << "]"
              << "[" << file << ":" << line << "]"
              << "[" << func << "] "
              << message << std::endl;
}

void Logger::setLogLevel(LogLevel level) {
    m_minLevel = level;
}

LogLevel Logger::getLogLevel() const {
    return m_minLevel;
}

void Logger::setProcessTag(const std::string& processTag) {
    m_processTag = processTag.empty() ? "HMI" : processTag;
}

const char* Logger::levelToString(LogLevel level) const {
    switch (level) {
    case LogLevel::Debug:   return "DEBUG";
    case LogLevel::Info:    return "INFO";
    case LogLevel::Warning: return "WARN";
    case LogLevel::Error:   return "ERROR";
    case LogLevel::Fatal:   return "FATAL";
    default:                return "UNKNOWN";
    }
}