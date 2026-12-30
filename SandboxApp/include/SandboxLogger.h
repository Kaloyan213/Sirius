#pragma once

#include "Utility/Logger.h"

Sirius::Logger& SandboxLogger() {
  static Sirius::Logger instance("Sandbox");
  return instance;
}