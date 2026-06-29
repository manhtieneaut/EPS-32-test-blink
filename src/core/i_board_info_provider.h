#pragma once

struct BoardInfo;

class IBoardInfoProvider {
 public:
  virtual ~IBoardInfoProvider() = default;
  virtual BoardInfo getBoardInfo() const = 0;
};
