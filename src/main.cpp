#include "Common.h"
#include "Item.h"
#include "Enemy.h"
#include "Room.h"

//define coordinate and coordinate math
using coord = pair<int, int>;
coord operator+(const coord first, const coord second) {
  return {first.first+second.first, first.second+second.second};
}
coord operator-(const coord first, const coord second) {
  return {first.first-second.first, first.second-second.second};
}
//check if a vector of type T contains an item of type T. if true, returns the id for where it is true, if false returns -1
template <typename T>
int vecHas(const vector<T>& vec, T item) {
  for (int itemID = 0; itemID<vec.size(); itemID++) {
    if (vec[itemID] == item) {
      return itemID;
    }
  }
  return -1;
}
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
int main() {
  //get some randomness
  random_device rand;
  //set up generator
  mt19937 generator(rand());
  //generate items, enemies and gold
  vector<int> itemRooms = selectNRooms(generator, 5);
  vector<int> enemyRooms = selectNRooms(generator, 7);
  vector<int> goldCounts = generateGold(generator);

  //name, id, type, damage, description
  vector<Item> items = {
    Item("Empty", -1, 0, 0, "Presumably doesn't exist."),
    Item("BigStick", 0, 0, 5, "Very sticky..."),
    Item("IronSword", 1, 0, 10, "Unlike Shield, can't be used as a plate."),
    Item("Shield", 2, 2, -3, "Unlike IronSword, can't be used to stab enemies."),
    Item("Key", 3, 2, 0, "Does not taste as good as bread."),
    Item("Bread", 4, 1, -10, "Tastes better than key."),
    Item("HandGrenade", 5, 1, 1000, "Ends the game.")
  };
  //name, id, hp, damage, description
  vector<Enemy> enemies = {
    Enemy("Empty", -1, 0, 0, "Presumably doesn't exist."),
    Enemy("Zombie", 0, 25, 5, "Employed by BrainCorp to harvest your brain. Underpaid."),
    Enemy("Skeleton", 1, 25, 5, "The only difference between this and a Zombie is the helpful nametag this Skeleton wears."),
    Enemy("Slime", 2, 5, 100, "The weakest enemy."),
    Enemy("Golem", 3, 1000, 0, "Too slow to damage you. Nevertheless the enemy UI is active and so you cannot exit the room until you kill it."),
    Enemy("FreshBanana", 4, 1, -1, "mmm so fresh yummy in my tummy"),
    Enemy("Skeleton", 1, 25, 5, "The only difference between this and a Zombie is the helpful nametag this Skeleton wears."),
    Enemy("Zombie", 0, 25, 5, "Employed by BrainCorp to harvest your brain. Underpaid.")
  };
  const int PLAYER_HP = 100;
  vector<coord> rooms = {{0, 0}}; //start with only 1 room at 0, 0
  while (rooms.size() < 25) {
    rooms = generateRooms({{0, 0}}, generator);
  }
  vector<Room> roomList;
  int inVec;
  for (int id=0; id<25; id++) {
    //returns the next item in the item vector if this particular room contains an item, otherwise returns the first item in the vector which is "Empty". skips BigStick because we start with that
    Item item = (inVec = hasVec(itemRooms, id)) != -1 ? items[inVec+3] : items[0];
    //same as previous but doesn't skip the second thing
    Enemy enemy = (inVec = hasVec(itemRooms, id)) != -1 ? items[inVec+2] : items[0];
    roomList.push_back(Room(id, rooms[id], item, enemy, goldCounts[id]));
  }
  return 0;
}