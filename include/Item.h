#pragma once;

#include "Common.h"

class Item {
  public:
    //these need to be public because an Item is more like a data collection than a code thing
    int id;
    char[50] name;
    char[200] description;
    int type;
    int damage;
    Item();
    ~Item() = default;
}