#pragma once

#include <Arduino.h>

#include "core/i_board_info_provider.h"

struct BoardInfo {
  String chipModel;
  uint32_t chipRevision;
  uint8_t cpuCores;
  uint32_t cpuFreqMHz;
  uint32_t flashSize;
  uint32_t flashSpeed;
  bool hasPsram;
  uint32_t psramSize;
  uint32_t freeHeap;
  String sdkVersion;
};

class EspBoardInfoProvider : public IBoardInfoProvider {
 public:
  BoardInfo getBoardInfo() const override;
};

void printBoardInfo(const IBoardInfoProvider& provider);
