#pragma once;

#include "Common.h"
#include "Item.h"
#include "Enemy.h"

class Room {
  private:
    int id;
    map<char*, int> exits;
    vector<Item> items;
  public:
    Room();
    ~Room() = default;
}