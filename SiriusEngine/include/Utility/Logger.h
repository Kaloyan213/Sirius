/*
 * Filename: Logger.h
 * Path: /SiriusEngine/include/Utility
 * Created Date: Wednesday, December 30th 2026, 1:00:46 am
 * Author: Kaloyan Badankov
 * Brief: Provides logging functionality with different log levels and
 *
 * Copyright (c) 2026 Kaloyan Badankov
 */

#pragma once

#include <sstream>

#include "Core/Core.h"
#include "LoggerDefinitions.h"

namespace Sirius {

class SIRIUS_API Logger {
public:
  Logger(const std::string loggerName);

  /**
   * @brief Init the logger with the specified log level. Default log level is
   * LogLevel::info.
   *
   */
  static void Init();

  static void ChangeLogLevel(const LogLevel newLogLevel);

  template <typename... Args>
  inline void Log(LogLevel logLevel, Args &&...args);

protected:
  void logMsg(LogLevel logLevel, std::string msg);

private:
  SpdLogger coreLogger;
  std::string loggerName{};
};

/*_ Common, global logger instance, used where no specific logger is declared
 * _*/
SIRIUS_API Logger &gLogger();

/*_ Common, engine logger instance, used where no specific logger is declared
 * _*/
SIRIUS_API Logger &CoreLogger();

template <typename... Args>
inline void Logger::Log(LogLevel logLevel, Args &&...args) {
  std::stringstream ss;
  (ss << ... << args);
  logMsg(logLevel, ss.str());
};
} // namespace Sirius
