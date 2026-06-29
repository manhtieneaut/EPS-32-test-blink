#include "board_info.h"

#include <WiFi.h>

BoardInfo EspBoardInfoProvider::getBoardInfo() const {
  BoardInfo info;
  info.chipModel = ESP.getChipModel();
  info.chipRevision = ESP.getChipRevision();
  info.cpuCores = ESP.getChipCores();
  info.cpuFreqMHz = ESP.getCpuFreqMHz();
  info.flashSize = ESP.getFlashChipSize();
  info.flashSpeed = ESP.getFlashChipSpeed();
  info.hasPsram = psramFound();
  info.psramSize = info.hasPsram ? ESP.getPsramSize() : 0;
  info.freeHeap = ESP.getFreeHeap();
  info.sdkVersion = ESP.getSdkVersion();
  return info;
}

void printBoardInfo(const IBoardInfoProvider& provider) {
  const BoardInfo info = provider.getBoardInfo();

  Serial.println("===== BOARD INFO =====");
  Serial.printf("Chip model   : %s\n", info.chipModel.c_str());
  Serial.printf("Revision     : %lu\n", static_cast<unsigned long>(info.chipRevision));
  Serial.printf("CPU cores    : %u\n", info.cpuCores);
  Serial.printf("CPU freq     : %lu MHz\n", static_cast<unsigned long>(info.cpuFreqMHz));
  Serial.printf("Flash size   : %lu bytes\n", static_cast<unsigned long>(info.flashSize));
  Serial.printf("Flash speed  : %lu Hz\n", static_cast<unsigned long>(info.flashSpeed));
  Serial.printf("PSRAM        : %s\n", info.hasPsram ? "YES" : "NO");
  Serial.printf("PSRAM size   : %lu bytes\n", static_cast<unsigned long>(info.psramSize));
  Serial.printf("Free heap    : %lu bytes\n", static_cast<unsigned long>(info.freeHeap));
  Serial.printf("SDK version  : %s\n", info.sdkVersion.c_str());
  Serial.println("======================");
}
