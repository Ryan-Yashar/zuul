#include "../include/Enemy.h"

Enemy::Enemy(const char* name, int id, int hp, int damage, const char* description) : id(id), damage(damage), hp(hp) {
  strncpy(this->name, name, 50);
  strncpy(this->description, description, 200);
}
