/*
 * Filename: Application.cpp
 * Path: /SiriusEngine/source/Application
 * Created Date: Wednesday, December 30th 2026, 1:04:13 am
 * Author: Kaloyan Badankov
 *
 * Copyright (c) 2026 Kaloyan Badankov
 */

#include "Application/Application.h"
#include "Application/Config.h"
#include "Utility/Logger.h"

namespace Sirius {

Application::Application() {}

int Application::Run() {
  while (!exitRequested) {
    OnTick();
  };

  Deinit();
  return true;
}

int Application::Initialize() {
  Config::ReadAllConfigs(true);
  Logger::Init();
  CoreLogger().Log(LogLevel::info, "Engine Initialized!");

  OnInit();
  return 0;
}

void Application::OnInit() {}

void Application::OnTick() {}

void Application::Shutdown() { exitRequested = true; }

void Application::Deinit() {}

} // namespace Sirius
