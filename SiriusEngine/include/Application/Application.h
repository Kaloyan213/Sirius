/*
 * Filename: Application.h
 * Path: /SiriusEngine/include/Application
 * Created Date: Wednesday, December 30th 2026, 12:52:55 am
 * Author: Kaloyan Badankov
 * Brief: Responsible for the app loop, thread pool, etc
 *
 * Copyright (c) 2026 Kaloyan Badankov
 */

#pragma once

#include "Core/Core.h"

namespace Sirius {
class SIRIUS_API Application {
public:
  /**
   * @brief Construct a new Application object
   *
   */
  Application();

  /**
   * @brief Destroy the Application object
   *
   */
  virtual ~Application() = default;

  /**
   * @brief Initializes the engine subsystems, should be called before
   * application run
   *
   * @return int 0 on success, non-zero on failure
   */
  int Initialize();

  /**
   * @brief Starts the main engine loop
   *
   * @return int 0 on success, non-zero on failure
   */
  int Run();

  /**
   * @brief Shutdowns the application gracefully
   *
   */
  void Shutdown();

protected:
  /**
   * @brief Gets called once all the modules are initialized
   *
   */
  virtual void OnInit();

  /**
   * @brief Gets called on every loop of the application
   *
   */
  virtual void OnTick();

private:
  void Deinit();

private:
  bool exitRequested{false};
};
} // namespace Sirius