#pragma once

#include <WebServer.h>

#include "core/i_board_info_provider.h"
#include "features/device/i_device_controller.h"
#include "features/network/i_wifi_ap_service.h"

class WebServerApp {
 public:
  WebServerApp(IDeviceController& controller,
               const IBoardInfoProvider& boardInfoProvider,
               IWifiApService& wifiApService);

  void begin();
  void handleClient();

 private:
  void setupRoutes();
  void redirectHome();
  String buildPage() const;
  String buildStateJson() const;
  String buildBoardInfoJson() const;

  IDeviceController& controller_;
  const IBoardInfoProvider& boardInfoProvider_;
  IWifiApService& wifiApService_;
  WebServer server_;
};
