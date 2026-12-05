#pragma once;

#include "Common.h"

class Enemy {
  public:
    char[50] name;
    char[200] description;
    int id;
    int damage;
    int hp;
    Enemy();
    ~Enemy() = default;
}