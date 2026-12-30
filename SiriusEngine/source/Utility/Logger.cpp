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
#include "spdlog/cfg/env.h"
#include "spdlog/sinks/stdout_color_sinks.h"

namespace Sirius {
static LogLevel getLogLevel() {
  const std::string level = Config::GetPropertyValue("log_level", "");

  if (!level.empty()) {
    return defaultLogLevel;
  }

  if (level == "trace") {
    return LogLevel::trace;
  } else if (level == "debug") {
    return LogLevel::debug;
  } else if (level == "info") {
    return LogLevel::info;
  } else if (level == "warn") {
    return LogLevel::warn;
  } else if (level == "err") {
    return LogLevel::err;
  } else if (level == "critical") {
    return LogLevel::critical;
  } else if (level == "off") {
    return LogLevel::off;
  } else {
    CoreLogger().Log(LogLevel::err,
                     "Invalid log level specified in config: ", level,
                     ". Using default log level: ", defaultLogLevel);
    return defaultLogLevel;
  }
}
} // namespace Sirius

namespace Sirius {

Logger::Logger(const std::string loggerName) : loggerName{loggerName} {
  coreLogger = spdlog::stdout_color_mt(loggerName);
  spdlog::cfg::load_env_levels(loggerName.c_str());
}

void Logger::logMsg(LogLevel logLevel, std::string msg) {
  if (coreLogger) {
    coreLogger->log(logLevel, msg);
  }
}

void Logger::Init() {
  spdlog::set_pattern("[%H:%M:%S] [Thread: %t] [%n] [%L] %^%v%$");
  spdlog::set_level(getLogLevel());
}

void Logger::ChangeLogLevel(const LogLevel newLogLevel) {
  spdlog::set_level(newLogLevel);
}

Logger &gLogger() {
  static Logger instance("Default");
  return instance;
}

Logger &CoreLogger() {
  static Logger instance("Sirius");
  return instance;
}

} // namespace Sirius
