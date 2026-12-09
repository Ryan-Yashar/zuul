#pragma once

#include "Common.h"
#include "Helpers.h"
#include "Item.h"
#include "Enemy.h"

class Room {
  private:
    int id;
    coord loc;
    Item item;
    Enemy enemy;
    int gold;
  public:
    Room(int id, coord loc, Item item, Enemy enemy, int gold);
    ~Room() = default;
};
