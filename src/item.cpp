#include "../include/Item.h"

Item::Item(const char* name, int id, int type, int damage, const char* description) : id(id), type(type), damage(damage) {
  strncpy(this->name, name, 50);
  strncpy(this->description, description, 200);
  //type can be 0 (weapon), 1 (consumable), 2 (nonconsumable). weapon does damage without being used up, consumable does damage/heals while being used up, nonconsumables have other uses but are searched by name by other items instead of triggering their own functions
}
