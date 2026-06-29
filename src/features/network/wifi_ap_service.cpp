#include "wifi_ap_service.h"

#include <WiFi.h>

#include "core/config.h"

bool WifiApService::begin() {
  WiFi.mode(WIFI_AP);
  const bool apOk = WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.printf("AP start     : %s\n", apOk ? "OK" : "FAILED");
  Serial.printf("AP SSID      : %s\n", AP_SSID);
  Serial.printf("AP IP        : %s\n", localIp().c_str());
  return apOk;
}

String WifiApService::localIp() const {
  return WiFi.softAPIP().toString();
}
