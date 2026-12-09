#pragma once

#include "Common.h"
#include "Helpers.h"

class Enemy {
  public:
    char name[50];
    char description[200];
    int id;
    int damage;
    int hp;
    Enemy(const char* name, int id, int hp, int damage, const char* description);
    ~Enemy() = default;
};
