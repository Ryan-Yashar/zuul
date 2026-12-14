#pragma once

#include "Common.h"
#include "Room.h"
#include "Enemy.h"
#include "Item.h"
int min(int first, int second);
void intToStr(char* buffer, int toStr);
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

vector<coord> roomToCoord(const vector<Room>& roomList);

inline const char* getName(const char* name) {return name;}
inline const char* getName(const Item& item) {return item.name;}
//does not work with 0 items case
template <typename T>
void itemsInList(const char* description, vector<T> itemsList) {
  cout << description;
  for (int id = 0; id<itemsList.size(); id++) {
    if (id == itemsList.size()-1) {
      if (itemsList.size() == 1) {
        cout << "\"" << getName(itemsList[id]) << "\".";
      } else {
        cout << "and \"" << getName(itemsList[id]) << "\".";
      }
    } else {
      cout << "\"" << getName(itemsList[id]) << "\", ";
    }
  }
}
void capitalizeInput(char* input);
//gets string of n size from cin without blowing things up
void get(char* buffer, size_t size);
bool useItem(const char* valuetoprint);
pair<bool, int> fixedPrompt(const char* message, vector<const char*> allowableWords, vector<Item> allowableItems);
