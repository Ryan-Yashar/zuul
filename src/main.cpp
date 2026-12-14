#include "../include/Common.h"
#include "../include/Helpers.h"
#include "../include/Item.h"
#include "../include/Enemy.h"
#include "../include/Room.h"
#include "../include/RNG.h"

//1=win, 0=loss
bool fight(Enemy enemy, int& health, vector<Item>& inventory) {
  int choice;
  vector<const char*> actions = {"ATTACK", "ITEM", "INSPECT", "RUN"};
  cout << "A " << enemy.name << " appeared!";
  bool foundShield;
  while (true) {
    //YOUR TURN
    switch(fixedPrompt("What will you do? ", actions, {}).second) {
      case 0:
        {
          int maxDamage = 0;
          for (Item item: inventory) {
            if (item.type == 0 && item.damage > maxDamage) {
              maxDamage = item.damage;
            }
          }
          cout << "Attacked " << enemy.name << " for " << maxDamage << " damage!\n";
          enemy.hp -= maxDamage;
        }
        break;
      case 1:
        {
          int choice = fixedPrompt("What item will you choose? ", {}, inventory).second;
          if (inventory[choice].type != 1) {
            cout << "You looked at the " << inventory[choice].name << ". Nothing happened.\n";
          } else {
            cout << "You used the " << inventory[choice].name << ", healing you for " << (-inventory[choice].damage) << "health points!\n";
            health -= inventory[choice].damage;
            if (health > 100) {
              health = 100;
            }
            inventory.erase(inventory.begin()+choice);
          }
        }
        break;
      case 2:
        cout << enemy.name << ". " << enemy.description << "\n";
        break;
      case 3:
        cout << "You tried running. You ran in place for 30 seconds. Exercise improved by 1 point!\n...unfortunately this game doesn't track your fitness.";
        break;
    }
    if (health < 1) {
      return 0;
    } else if (enemy.hp < 1) {
      return 1;
    }
    //OPPONENT TURN
    cout << enemy.name << " attacked you for " << enemy.damage << " damage!";
    foundShield = false;
    for (Item item : inventory) {
      if (item.id == 2) {
        foundShield = true;
        break;
      }
    }
    if (foundShield) {
      cout << "Shield blocked " << min(enemy.damage-3, min(0, enemy.damage)) << " damage!";
      health -= min(enemy.damage-3, min(0, enemy.damage));
    } else {
      health -= enemy.damage;
    }
    if (health < 1) {
      return 0;
    }
  }
}
//returns a list of the ids of all currently reachable rooms
vector<int> roomsinone(vector<Room> roomList, coord currentRoom) {
  vector<coord> dirs = {{0,1}, {1,0}, {-1,0}, {0,-1}};
  coord currentDir;
  vector<int> ret = {};
  for (coord dir : dirs) {
    currentDir = currentRoom+dir;
    for (int id = 0; id<roomList.size(); id++) {
      if (roomList[id].loc == currentDir) {
        ret.push_back(id);
        break;
      }
    }
  }
  return ret;
}
//returns the furthest room's id
int furthest(vector<Room> roomList) {
  vector<pair<coord, int>> oldqueue;
  vector<pair<coord, int>> newqueue = {{{0, 0}, 0}};
  pair<coord, int> currentMax = {{0, 0}, 0};
  vector<coord> searchedRooms = {{0, 0}};
  while (newqueue.size()>0) {
    oldqueue = newqueue;
    newqueue = {};
    for (int current = 0; current<oldqueue.size(); current++) {
      for (int id : roomsinone(roomList, oldqueue[current].first)) {
        if (vecHas(searchedRooms, roomList[id].loc) == -1) {
          searchedRooms.push_back(roomList[id].loc);
          newqueue.push_back({roomList[id].loc, oldqueue[current].second+1});
          if (oldqueue[current].second+1>currentMax.second) {
            currentMax = {roomList[id].loc, oldqueue[current].second+1};
          }
        }
      }
    }
  }
  return vecHas(roomToCoord(roomList), currentMax.first);
}
int main() {

  /*
  <<<BEGIN SUPERSECTION: GENERATE GAME WORLD>>>
  */
  
  /*
  ---SECTION: GENERATE ROOM CONTENTS---
   */

  //get some randomness
  random_device rand;
  //set up generator
  mt19937 generator(rand());
  //generate items, enemies and gold
  vector<int> itemRooms = selectNRooms(generator, 5);
  vector<int> enemyRooms = selectNRooms(generator, 7);
  vector<int> goldCounts = generateGold(generator);

  /*
  ---SECTION: INITIALIZE CLASS MEMBER LISTS---
   */

  //name, id, type, damage, description
  const vector<Item> items = {
    Item("Empty", -1, 0, 0, "Presumably doesn't exist."),
    Item("BigStick", 0, 0, 5, "Very sticky..."),
    Item("IronSword", 1, 0, 10, "Unlike Shield, can't be used as a plate."),
    Item("Shield", 2, 2, -3, "Unlike IronSword, can't be used to stab enemies."),
    Item("Key", 3, 2, 0, "Does not taste as good as bread."),
    Item("Bread", 4, 1, -10, "Tastes better than key."),
    Item("HandGrenade", 5, 1, 1000, "Ends the game.")
  };
  //name, id, hp, damage, description
  const vector<Enemy> enemies = {
    Enemy("Empty", -1, 0, 0, "Presumably doesn't exist."),
    Enemy("Zombie", 0, 25, 5, "Employed by BrainCorp to harvest your brain. Underpaid."),
    Enemy("Skeleton", 1, 25, 5, "The only difference between this and a Zombie is the helpful nametag this Skeleton wears."),
    Enemy("Slime", 2, 5, 100, "The weakest enemy."),
    Enemy("Golem", 3, 1000, 0, "Too slow to damage you. Nevertheless the enemy UI is active and so you cannot exit the room until you kill it."),
    Enemy("FreshBanana", 4, 1, -1, "mmm so fresh so yummy in my tummy"),
    Enemy("Skeleton", 1, 25, 5, "The only difference between this and a Zombie is the helpful nametag this Skeleton wears."),
    Enemy("Zombie", 0, 25, 5, "Employed by BrainCorp to harvest your brain. Underpaid.")
  };
  int health = 100;
  int gold = 0;
  vector<Item> inventory = {items[1]}; //start with big stick
  coord currentLoc = {0,0};

  /*
  ---SECTION: GENERATE ROOM LOCATIONS---
   */
  
  vector<coord> rooms = {{0, 0}}; //start with only 1 room at 0, 0
  while (rooms.size() < 25) {
    rooms = generateRooms({{0, 0}}, generator);
  }
  vector<Room> roomList;
  int inVec;
  for (int id=0; id<25; id++) {
    //returns the next item in the item vector if this particular room contains an item, otherwise returns the first item in the vector which is "Empty". skips BigStick because we start with that
    int item = (inVec = vecHas(itemRooms, id)) != -1 ? (inVec+3) : 0;
    //same as previous but doesn't skip the second thing
    int enemy = (inVec = vecHas(enemyRooms, id)) != -1 ? (inVec+2) : 0;
    roomList.push_back(Room(id, rooms[id], item, enemy, goldCounts[id]));
  }
  
  /*
  ---SECTION: CREATE EXIT--
    */

  roomList[furthest(roomList)].door = true;
  
  /*
  <<<END SUPERSECTION: GENERATE GAME WORLD>>>
   */
  
  /*
  <<<BEGIN SUPERSECTION: PROMPT FOR USER TURN>>>
   */
  cout << "You are trapped in a dungeon. This is bad. People trapped in dungeons tend not to be happy. Leave the dungeon.\n";
  vector<const char*> actions = {"NORTH", "EAST", "WEST", "SOUTH", "HELP"};
  //Takes an integer index from vector<const char*> actions and returns a coordinate. confusingly named so that i can later stare at my code wondering if i have any braincells left (which is what i ended up doing. that's what the comment here is for)
  vector<coord> loctocoord = {{0,1}, {1,0}, {-1,0}, {0,-1}};
  pair<bool, int> answer;
  coord testloc;
  bool fightResult;
  while (true) {
    answer = fixedPrompt("What will you do? ", actions, inventory);
    if (answer.first) {
      //if selected from inventory
      cout << inventory[answer.second].name << ": " << inventory[answer.second].description << "\n";
      if (inventory[answer.second].type == 1 || inventory[answer.second].id == 3) {
        //item is consumable. or its key
        if (useItem(inventory[answer.second].name)) {
          if (inventory[answer.second].id == 3) {
            //roomList[vecHas(roomToCoord(roomList), currentLoc)] returns current room given a location. maybe i should make a function to do it more efficiently? ..nah
            if ((roomList[vecHas(roomToCoord(roomList), currentLoc)]).door) {
              cout << "You opened the door and won. You were happy forever and ever. Congratulations.";
              return 0;
            } else {
              cout << "You used the key. Unfortunately, this room doesn't contain a door. The key is now gone and you can't escape the dungeon. You wander the dungeon forever and ever and are very sad. The end.";
              return 0;
            }
          } else {
            cout << "You used the " << inventory[answer.second].name << ", healing you for " << (-inventory[answer.second].damage) << " health!";
            health -= inventory[answer.second].damage;
            if (health < 1) {
              cout << "You died. This is bad. Dead people can't escape the dungeon. As we established people in the dungeon are sad. You feel sad forever and ever. The end.\n";
              return 0;
            }
          }
        }
      }
    } else {
      if (answer.second == 4) {
        cout << "Your actions include ";
        for (int i = 0; i<loctocoord.size(); i++) {
          for (Room room : roomList) {
            if (room.loc == loctocoord[i]) {
              cout << actions[i] << ", ";
              break;
            }
          }
        }
        cout << ", and HELP.\n";
        itemsInList("You can inspect items ", inventory);
        cout << "\n";
      } else {
        
        /*
          ---SECTION: MOVEMENT CODE---
          */
        
        {
          testloc = currentLoc+loctocoord[answer.second];
          bool found = false;
          for (Room room : roomList) {
            if (room.loc == testloc) {
              found = true;
              currentLoc = room.loc;
              //check if there's a scary monster
              if (room.enemy != 0) {
                fightResult = fight(enemies[room.enemy], health, inventory);
                if (fightResult) {
                  cout << "good job u win\n";
                } else {
                  cout << "You died. This is bad. Dead people can't escape the dungeon. As we established people in the dungeon are sad. You feel sad forever and ever. The end.\n";
                  return 0;
                }
              }
              //add gold
              if (room.gold > 0) {
                cout << "You got " << room.gold << " gold!\n";
                gold += room.gold;
                room.gold = 0;
              }
              //check if theres stuff in room
              if (room.item != 0) {
                cout << "You got " << items[room.item].name << "!\n";
                inventory.push_back(items[room.item]);
                room.item = -1;
              }
              break;
            }
          }
        }
      }
    }
  }
  return 0;
}
