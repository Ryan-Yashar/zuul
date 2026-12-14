#include "../include/Room.h"

Room::Room(int id, coord loc, int item, int enemy, int gold) : id(id), loc(loc), item(item), enemy(enemy), gold(gold), door(false) {}
