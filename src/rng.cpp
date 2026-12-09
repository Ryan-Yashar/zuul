#include "../include/RNG.h"

//takes a vector of rooms (their position in vector is assumed to be id), the current room as an id in rooms, and the random generator
vector<coord> initExits(const vector<coord>& rooms, int currentRoom, mt19937& generator) {
  //location of current room
  coord currentRoomLoc = rooms[currentRoom];
  //4 cardinal directions
  vector<coord> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  //for each room answer if it already exists
  bool roomExists;
  //test a particular coordinate
  coord testRoom;
  //list of actual possible exits
  vector<coord> exits;
  //loop through the adjacent squares
  for (coord dir : dirs) {
    testRoom = currentRoomLoc+dir;
    roomExists = false;
    //loop through the rooms to see if the room is already there
    for (coord room : rooms) {
      if (room == testRoom) {
        roomExists = true;
        break;
      }
    }
    //add the room to possible exits if it doesn't already exist
    if (!roomExists) {
      exits.push_back(testRoom);
    }
  }
  //select one of them randomly with 100% chance, then select each successive one randomly with 50% chance
  uniform_int_distribution<int> boolean(0, 1);
  vector<coord> finalExits = {};
  if (exits.size() > 0) {
    int randomExit = uniform_int_distribution<int>(0, exits.size()-1)(generator);
    finalExits.push_back(exits[randomExit]);
    exits.erase(exits.begin()+randomExit);
    for (int i=0; i<exits.size(); i++) {
      if (boolean(generator)) {
        randomExit = uniform_int_distribution<int>(0, exits.size()-1)(generator);
        finalExits.push_back(exits[randomExit]);
        exits.erase(exits.begin()+randomExit);
      } else {
        break;
      }
    }
  }
  return finalExits;
}
vector<coord> generateRooms(vector<coord> rooms, mt19937& generator) {
  vector<int> oldqueue; 
  vector<int> newqueue = {0};
  vector<coord> exitsAdded;
  while (rooms.size()<25) {
    oldqueue = newqueue;
    newqueue = {};
    if (oldqueue.empty()) {
      return rooms; //end early to avoid infinite loop
    }
    for (int room : oldqueue) {
      exitsAdded = initExits(rooms, room, generator);
      for (int i = rooms.size(); i<rooms.size()+exitsAdded.size(); i++) {
        newqueue.push_back(i);
      }
      rooms.insert(rooms.end(), exitsAdded.begin(), exitsAdded.end());
    }
  }
  while (rooms.size()>25) {
    rooms.erase(rooms.begin()+25);
  }
  return rooms;
}
//returns a set of room ids
vector<int> selectNRooms(mt19937& generator, int count) {
  vector<int> ids;
  for (int i=1; i<24; i++) {
    ids.push_back(i);
  }
  vector<int> selected;
  int roomChosen;
  for (int i = 0; i<count; i++) {
    //select a random room
    roomChosen = uniform_int_distribution<int>(0, 23-i)(generator);
    //find that room in vector
    selected.push_back(ids[roomChosen]);
    ids.erase(ids.begin()+roomChosen);
  }
  return selected;
}
//returns a set of gold values for the rooms.
vector<int> generateGold(mt19937& generator) {
  vector<int> counts = {0};
  uniform_int_distribution<int> goldGen(0, 100);
  for (int i=1; i<25; i++) {
    counts.push_back(goldGen(generator));
  }
  return counts;
}
