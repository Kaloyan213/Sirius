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
#include "spdlog/spdlog.h"
#include <memory.h>
#include <stdint.h>

namespace Sirius {

using LogLevel = spdlog::level::level_enum; // Default log level is info
using SpdLogger = std::shared_ptr<spdlog::logger>;

static constexpr const LogLevel defaultLogLevel = LogLevel::info;
} // namespace Sirius