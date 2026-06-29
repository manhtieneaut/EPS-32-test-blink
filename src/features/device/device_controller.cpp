#include "device_controller.h"

#include "core/config.h"

DeviceController::DeviceController() {
  state_.blinkEnabled = true;
  state_.blinkIntervalMs = BLINK_DEFAULT_MS;
  state_.lastBlinkTickMs = 0;
  state_.greenLedState = false;
}

void DeviceController::beginHardware() {
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  digitalWrite(RED_LED_PIN, LOW);
  setGreenLed(false);

  if (MIDDLE_LED_PIN >= 0) {
    pinMode(MIDDLE_LED_PIN, OUTPUT);
    digitalWrite(MIDDLE_LED_PIN, LOW);
  }
}

void DeviceController::tick(uint32_t nowMs) {
  digitalWrite(RED_LED_PIN, LOW);

  if (MIDDLE_LED_PIN >= 0) {
    digitalWrite(MIDDLE_LED_PIN, LOW);
  }

  if (!state_.blinkEnabled) {
    return;
  }

  if (nowMs - state_.lastBlinkTickMs >= state_.blinkIntervalMs) {
    state_.lastBlinkTickMs = nowMs;
    setGreenLed(!state_.greenLedState);
  }
}

void DeviceController::ledOn() {
  state_.blinkEnabled = false;
  setGreenLed(true);
}

void DeviceController::ledOff() {
  state_.blinkEnabled = false;
  setGreenLed(false);
}

void DeviceController::blinkOn(uint32_t nowMs) {
  state_.blinkEnabled = true;
  state_.lastBlinkTickMs = nowMs;
}

void DeviceController::blinkOff() {
  state_.blinkEnabled = false;
  setGreenLed(false);
}

void DeviceController::setBlinkSlow() {
  setBlinkInterval(BLINK_SLOW_MS);
}

void DeviceController::setBlinkNormal() {
  setBlinkInterval(BLINK_NORMAL_MS);
}

void DeviceController::setBlinkFast() {
  setBlinkInterval(BLINK_FAST_MS);
}

const AppState& DeviceController::state() const {
  return state_;
}

void DeviceController::setGreenLed(bool on) {
  state_.greenLedState = on;
  digitalWrite(GREEN_LED_PIN, on ? HIGH : LOW);
}

void DeviceController::setBlinkInterval(uint32_t intervalMs) {
  state_.blinkIntervalMs = intervalMs;
}
