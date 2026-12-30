/*
 * Filename: Logger.cpp
 * Path: /SiriusEngine/source/Utility
 * Created Date: Wednesday, December 30th 2026, 1:04:13 am
 * Author: Kaloyan Badankov
 *
 * Copyright (c) 2026 Kaloyan Badankov
 */

#include "Utility/Logger.h"
#include "Application/Config.h"

#include "Utility/Logger.h" // Adjust include path to match your project setup

#include <chrono>
#include <cstdio>
#include <ctime>
#include <sstream>

static constexpr const size_t defaultCapacity = 4096;


namespace Sirius {

Logger& gLogger() {
    static Logger instance;
    return instance;
}

Logger& CoreLogger() {
    static Logger instance;
    return instance;
}

Logger::Slot::Slot() {
    message.reserve(128);
}

Logger::Logger()
    : capacity(defaultCapacity),
      mask(defaultCapacity - 1),
      buffer(defaultCapacity),
      minLevel(defaultLogLevel) {
    for (size_t i = 0; i < capacity; ++i) {
        buffer[i].sequence.store(i, std::memory_order_relaxed);
    }
}

Logger::~Logger() {
    flush();
}

void Logger::setLevel(LogLevel level) noexcept {
    minLevel.store(level, std::memory_order_relaxed);
}

LogLevel Logger::getLevel() const noexcept {
    return minLevel.load(std::memory_order_relaxed);
}

void Logger::logMsg(LogLevel level, std::string_view message) {
    if (level < minLevel.load(std::memory_order_relaxed) || level == LogLevel::off) {
        return;
    }

    Slot* slot = nullptr;
    size_t pos = writePos.load(std::memory_order_relaxed);

    for (;;) {
        slot = &buffer[pos & mask];
        size_t seq = slot->sequence.load(std::memory_order_acquire);
        intptr_t diff = static_cast<intptr_t>(seq) - static_cast<intptr_t>(pos);

        if (diff == 0) {
            if (writePos.compare_exchange_weak(pos, pos + 1, std::memory_order_relaxed)) {
                break;
            }
        } else if (diff < 0) {
            flush();
            pos = writePos.load(std::memory_order_relaxed);
        } else {
            pos = writePos.load(std::memory_order_relaxed);
        }
    }

    slot->level = level;
    slot->timestampNs = currentTimestampNs();
    slot->threadId = std::this_thread::get_id();
    slot->message.assign(message.data(), message.size());

    slot->sequence.store(pos + 1, std::memory_order_release);

    if (level == LogLevel::critical) {
        flush();
    }
}

void Logger::trace(std::string_view msg)    { logMsg(LogLevel::trace, msg); }
void Logger::debug(std::string_view msg)    { logMsg(LogLevel::debug, msg); }
void Logger::info(std::string_view msg)     { logMsg(LogLevel::info, msg); }
void Logger::warn(std::string_view msg)     { logMsg(LogLevel::warn, msg); }
void Logger::error(std::string_view msg)    { logMsg(LogLevel::error, msg); }
void Logger::critical(std::string_view msg) { logMsg(LogLevel::critical, msg); }

void Logger::flush() {
    if (flushing.test_and_set(std::memory_order_acquire)) {
        return;
    }

    std::string batchOutput;
    batchOutput.reserve(4096);

    size_t pos = readPos.load(std::memory_order_relaxed);

    for (;;) {
        Slot& slot = buffer[pos & mask];
        size_t seq = slot.sequence.load(std::memory_order_acquire);
        intptr_t diff = static_cast<intptr_t>(seq) - static_cast<intptr_t>(pos + 1);

        if (diff == 0) {
            formatEntry(batchOutput, slot);
            slot.sequence.store(pos + capacity, std::memory_order_release);
            ++pos;

            if (batchOutput.size() >= 16384) {
                std::fwrite(batchOutput.data(), 1, batchOutput.size(), stdout);
                batchOutput.clear();
            }
        } else {
            break;
        }
    }

    readPos.store(pos, std::memory_order_relaxed);

    if (!batchOutput.empty()) {
        std::fwrite(batchOutput.data(), 1, batchOutput.size(), stdout);
    }
    std::fflush(stdout);

    flushing.clear(std::memory_order_release);
}

uint64_t Logger::currentTimestampNs() noexcept {
    auto now = std::chrono::system_clock::now().time_since_epoch();
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());
}

constexpr std::string_view Logger::levelColor(LogLevel level) noexcept {
    switch (level) {
        case LogLevel::trace:    return "\033[90m";      // Gray
        case LogLevel::debug:    return "\033[36m";      // Cyan
        case LogLevel::info:     return "\033[32m";      // Green
        case LogLevel::warn:     return "\033[33m";      // Yellow
        case LogLevel::error:    return "\033[31m";      // Red
        case LogLevel::critical: return "\033[1;37;41m"; // Bold White on Red
        default:                 return "\033[0m";
    }
}

constexpr std::string_view Logger::levelName(LogLevel level) noexcept {
    switch (level) {
        case LogLevel::trace:    return "TRACE";
        case LogLevel::debug:    return "DEBUG";
        case LogLevel::info:     return "INFO ";
        case LogLevel::warn:     return "WARN ";
        case LogLevel::error:    return "ERROR";
        case LogLevel::critical: return "CRIT ";
        default:                 return "OFF  ";
    }
}

void Logger::formatEntry(std::string& out, const Slot& slot) const {
    constexpr std::string_view resetColor = "\033[0m";

    out.append(levelColor(slot.level));

    time_t seconds = static_cast<time_t>(slot.timestampNs / 1'000'000'000ULL);
    uint32_t millis = static_cast<uint32_t>((slot.timestampNs / 1'000'000ULL) % 1000ULL);

    std::tm tmBuf{};
#if defined(_WIN32)
    localtime_s(&tmBuf, &seconds);
#else
    localtime_r(&seconds, &tmBuf);
#endif
    char timeStr[32];
    int len = std::snprintf(timeStr, sizeof(timeStr), "%02d:%02d:%02d.%03u",
                            tmBuf.tm_hour, tmBuf.tm_min, tmBuf.tm_sec, millis);

    out.push_back('[');
    if (len > 0) {
        out.append(timeStr, static_cast<size_t>(len));
    }
    out.append("] [");
    out.append(levelName(slot.level));
    out.append("] [tid:");

    std::ostringstream tidStream;
    tidStream << slot.threadId;
    out.append(tidStream.str());

    out.append("] ");
    out.append(slot.message);
    out.append(resetColor);
    out.push_back('\n');
}

} // namespace Sirius