#pragma once

#include <Arduino.h>

#include "core/app_state.h"
#include "features/device/i_device_controller.h"

class DeviceController : public IDeviceController {
 public:
  DeviceController();

  void beginHardware();
  void tick(uint32_t nowMs);

  void ledOn() override;
  void ledOff() override;
  void blinkOn(uint32_t nowMs) override;
  void blinkOff() override;

  void setBlinkSlow() override;
  void setBlinkNormal() override;
  void setBlinkFast() override;

  const AppState& state() const override;

 private:
  void setGreenLed(bool on);
  void setBlinkInterval(uint32_t intervalMs);

  AppState state_;
};
