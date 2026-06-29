#include <Arduino.h>

#include "core/board_info.h"
#include "features/device/device_controller.h"
#include "features/network/wifi_ap_service.h"
#include "features/web/web_server_app.h"

EspBoardInfoProvider boardInfoProvider;
DeviceController deviceController;
WifiApService wifiApService;
WebServerApp webServerApp(deviceController, boardInfoProvider, wifiApService);

void setup() {
  Serial.begin(115200);
  delay(200);

  printBoardInfo(boardInfoProvider);

  deviceController.beginHardware();

  webServerApp.begin();
}

void loop() {
  webServerApp.handleClient();
  deviceController.tick(millis());
}