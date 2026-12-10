#include "../include/Common.h"
#include "../include/Helpers.h"
#include "../include/Item.h"
#include "../include/Enemy.h"
#include "../include/Room.h"
#include "../include/RNG.h"

//1=win, 0=loss
bool fight(Enemy enemy, int& health, vector<Item> inventory) {
  int enemyHealth;
  int choice;
  vector<const char*> actions = {"ATTACK", "ITEM", "INSPECT", "RUN"};
  cout << "A " << enemy.name << " appeared!";
  while (true) {
    switch(fixedPrompt("What will you do? Valid options are \"Attack\", \"Item\", \"Inspect\", and \"Run\".\n", actions)) {
      case 0:
        int maxDamage = 0;
        for (Item item: inventory) {
          if (item.type == 0 && item.damage > maxDamage) {
            maxDamage = item.damage
          }
        }
        char str[25];
        cout << "Attacked " << enemy.name << " for " << intToStr(str, maxDamage) "!\n";
        break;
      case 1:
        //can we just remove cstrings
        //like remove them from the language
        
        //very bad code coming up
        char prompt[300] = "What item will you choose? You have \"";
        vector<char*> items;
        char charitems[10][20];
        for (int id = 0; id<inventory.size(); id++) {
          if (id != 0 && id == inventory.size()-1) {
            strcat(prompt, "\", and \"");
          } else if (id != 0) {
            strcat(prompt, "\", \"");
          }
          strcat(prompt, inventory[id].name);
          strcpy(charitems[id], inventory[id].name);
          capitalizeInput(charitems[id]);
          items.push_back(charitems[id]);
        }
        strcat(prompt, "\".\n\0");
        int choice = fixedPrompt(prompt, items);
        break;
      case 2:
        break;
      case 3:
  }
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
  const int PLAYER_HP = 100;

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
    Item item = (inVec = vecHas(itemRooms, id)) != -1 ? items[inVec+3] : items[0];
    //same as previous but doesn't skip the second thing
    Enemy enemy = (inVec = vecHas(enemyRooms, id)) != -1 ? enemies[inVec+2] : enemies[0];
    roomList.push_back(Room(id, rooms[id], item, enemy, goldCounts[id]));
  }

  /*
  <<<END SUPERSECTION: GENERATE GAME WORLD>>>
   */
  
  
  return 0;
}
