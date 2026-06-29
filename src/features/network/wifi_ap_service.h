#pragma once

#include "features/network/i_wifi_ap_service.h"

class WifiApService : public IWifiApService {
 public:
  bool begin() override;
  String localIp() const override;
};
