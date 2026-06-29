#pragma once

#include <Arduino.h>

struct AppState {
  bool blinkEnabled = true;
  uint32_t blinkIntervalMs = 0;
  uint32_t lastBlinkTickMs = 0;
  bool greenLedState = false;
};
