#pragma once

#include <Arduino.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

constexpr uint8_t RED_LED_PIN = 4;
constexpr uint8_t GREEN_LED_PIN = LED_BUILTIN;
constexpr int8_t MIDDLE_LED_PIN = -1;

constexpr uint32_t BLINK_SLOW_MS = 500;
constexpr uint32_t BLINK_NORMAL_MS = 150;
constexpr uint32_t BLINK_FAST_MS = 40;
constexpr uint32_t BLINK_DEFAULT_MS = BLINK_FAST_MS;

constexpr char AP_SSID[] = "ESP32-Control";
constexpr char AP_PASSWORD[] = "12345678";
