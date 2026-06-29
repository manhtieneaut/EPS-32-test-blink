#pragma once

#include <Arduino.h>

#include "core/app_state.h"

class IDeviceController {
 public:
  virtual ~IDeviceController() = default;

  virtual void ledOn() = 0;
  virtual void ledOff() = 0;
  virtual void blinkOn(uint32_t nowMs) = 0;
  virtual void blinkOff() = 0;

  virtual void setBlinkSlow() = 0;
  virtual void setBlinkNormal() = 0;
  virtual void setBlinkFast() = 0;

  virtual const AppState& state() const = 0;
};
