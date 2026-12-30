/*
 * Filename: LoggerDefinitions.h
 * Path: /SiriusEngine/include/Utility
 * Created Date: Wednesday, December 30th 2026, 1:01:21 am
 * Author: Kaloyan Badankov
 * Brief: Defines logger levels
 *
 * Copyright (c) 2026 Kaloyan Badankov
 */

#pragma once
#include <stdint.h>

namespace Sirius {

enum class LogLevel : uint8_t {
    trace = 0,
    debug,
    info,
    warn,
    error,
    critical,
    off
};

inline constexpr LogLevel defaultLogLevel = LogLevel::info;
} // namespace Sirius