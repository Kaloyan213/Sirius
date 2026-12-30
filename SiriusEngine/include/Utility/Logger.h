/*
 * Filename: Logger.h
 * Path: /SiriusEngine/include/Utility
 * Created Date: Wednesday, December 30th 2026, 1:00:46 am
 * Author: Kaloyan Badankov
 * Brief: Provides logging functionality with different log levels
 *
 * Copyright (c) 2026 Kaloyan Badankov
 */

#pragma once

#include "Core/Core.h"
#include "LoggerDefinitions.h"

#include <atomic>
#include <cstddef>
#include <string>
#include <sstream>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>
#include <new>

namespace Sirius {

class SIRIUS_API Logger {
public:
    Logger();
    ~Logger();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void setLevel(LogLevel level) noexcept;
    LogLevel getLevel() const noexcept;

    void logMsg(LogLevel level, std::string_view message);

    template <typename... Args>
    void Log(LogLevel logLevel, Args&&... args);

    template <typename... Args>
    void trace(Args&&... args);

    template <typename... Args>
    void debug(Args&&... args);

    template <typename... Args>
    void info(Args&&... args);

    template <typename... Args>
    void warn(Args&&... args);

    template <typename... Args>
    void error(Args&&... args);

    template <typename... Args>
    void critical(Args&&... args);

    void flush();

private:
    struct alignas(std::hardware_destructive_interference_size) Slot {
        std::atomic<size_t> sequence{0};
        uint64_t timestampNs{0};
        std::thread::id threadId{};
        LogLevel level{LogLevel::info};
        std::string message;

        Slot ();
    };


    static uint64_t currentTimestampNs() noexcept;
    static constexpr std::string_view levelColor(LogLevel level) noexcept;
    static constexpr std::string_view levelName(LogLevel level) noexcept;
    void formatEntry(std::string& out, const Slot& slot) const;

    const size_t capacity;
    const size_t mask;
    std::vector<Slot> buffer;

    alignas(std::hardware_destructive_interference_size) std::atomic<size_t> writePos{0};
    alignas(std::hardware_destructive_interference_size) std::atomic<size_t> readPos{0};
    alignas(std::hardware_destructive_interference_size) std::atomic_flag flushing = ATOMIC_FLAG_INIT;

    std::atomic<LogLevel> minLevel;
};

/* Common, global logger instance, used where no specific logger is declared */
SIRIUS_API Logger& gLogger();

/* Common, engine logger instance, used where no specific logger is declared */
Logger& CoreLogger();

template <typename... Args>
inline void Logger::Log(LogLevel logLevel, Args&&... args) {
    if (logLevel < getLevel() || logLevel == LogLevel::off) {
        return;
    }

    if constexpr (sizeof...(Args) == 0) {
        logMsg(logLevel, {});
    } else {
        std::ostringstream ss;
        (ss << ... << std::forward<Args>(args));
        logMsg(logLevel, ss.str());
    }
}

template <typename... Args>
inline void Logger::trace(Args&&... args) {
    Log(LogLevel::trace, std::forward<Args>(args)...);
}

template <typename... Args>
inline void Logger::debug(Args&&... args) {
    Log(LogLevel::debug, std::forward<Args>(args)...);
}

template <typename... Args>
inline void Logger::info(Args&&... args) {
    Log(LogLevel::info, std::forward<Args>(args)...);
}

template <typename... Args>
inline void Logger::warn(Args&&... args) {
    Log(LogLevel::warn, std::forward<Args>(args)...);
}

template <typename... Args>
inline void Logger::error(Args&&... args) {
    Log(LogLevel::error, std::forward<Args>(args)...);
}

template <typename... Args>
inline void Logger::critical(Args&&... args) {
    Log(LogLevel::critical, std::forward<Args>(args)...);
}

} // namespace Sirius