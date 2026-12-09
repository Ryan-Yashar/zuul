#pragma once

#include "Common.h"
#include "Helpers.h"

//takes a vector of rooms (their position in vector is assumed to be id), the current room as an id in rooms, and the random generator
vector<coord> initExits(const vector<coord>& rooms, int currentRoom, mt19937& generator);
vector<coord> generateRooms(vector<coord> rooms, mt19937& generator);
//returns a set of room ids
vector<int> selectNRooms(mt19937& generator, int count);
//returns a set of gold values for the rooms.
vector<int> generateGold(mt19937& generator);
