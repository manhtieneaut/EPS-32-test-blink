#pragma once

#include <Arduino.h>

class IWifiApService {
 public:
  virtual ~IWifiApService() = default;

  virtual bool begin() = 0;
  virtual String localIp() const = 0;
};
