#include "Room.h"
Room::Room(int id, map<int, int> exits, vector<Item> items) : id(id), exits(exits), items(items) {}