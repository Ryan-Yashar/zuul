#pragma once

#include "Common.h"
#include "Helpers.h"
#include "Item.h"
#include "Enemy.h"

class Room {
  public:
    int id;
    coord loc;
    Item item;
    Enemy enemy;
    int gold;
    bool door;
    Room(int id, coord loc, Item item, Enemy enemy, int gold);
    ~Room() = default;
};
