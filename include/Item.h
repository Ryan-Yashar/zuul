#pragma once

#include "Common.h"
#include "Helpers.h"

class Item {
  public:
    //these need to be public because an Item is more like a data collection than a code thing
    int id;
    char name[50];
    char description[200];
    int type;
    int damage;
    Item(const char* name, int id, int type, int damage, const char* description);
    ~Item() = default;
};
