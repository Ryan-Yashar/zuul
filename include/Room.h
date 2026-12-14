#pragma once

#include "Common.h"

class Room {
  public:
    int id;
    coord loc;
    int item;
    int enemy;
    int gold;
    bool door;
    Room(int id, coord loc, int item, int enemy, int gold);
    ~Room() = default;
};
