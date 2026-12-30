/*
 * Copyright (c) Kaloyan Badankov
 */

#include "SandboxLogger.h"
#include <Core/SiriusCoreMinimal.h>

class SandboxApp : public Sirius::Application {
protected:
  void OnInit() override {
    SandboxLogger().Log(Sirius::LogLevel::info, "Sandbox ready!");
  }

  void OnTick() override {
    SandboxLogger().Log(Sirius::LogLevel::debug, "Sandbox ready!");
  }
};

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
  SandboxApp app;
  app.Initialize();
  app.Run();

  return 0;
}