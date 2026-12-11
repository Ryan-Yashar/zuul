#include "../include/Helpers.h"

using coord = pair<int, int>;
coord operator+(const coord first, const coord second) {
  return {first.first+second.first, first.second+second.second};
}
int min(int first, int second) {
  if (first < second) {
    return first;
  } else {
    return second;
  }
}
//does not work with INT_MIN as this is greater magnitude than INT_MAX. but i don't plan to use INT_MIN
void intToStr(char* buffer, int toStr) {
  if (toStr == 0) {
    buffer[0] = '0';
    buffer[1] = '\0';
    return;
  }
  bool sign = (toStr>0);
  int len = 0;
  int rem;
  if (!sign) {
    toStr = -toStr; //work with int's magnitude rather than actual value
  }
  //puts toStr into buffer but in reverse 
  while (toStr != 0) {
    rem = toStr % 10; //take last digit
    len += 1;
    buffer[len-1] = rem+'0';
    toStr = (toStr-rem)/10;
  }
  if (!sign) {
    len += 1;
    buffer[len-1] = '-';
  }
  int right = len-1;
  int left = 0;
  char mid;
  while (left<right) {
    mid = buffer[left];
    buffer[left] = buffer[right];
    buffer[right] = mid;
    left += 1;
    right -= 1;
  }
  buffer[len] = '\0';
}
void capitalizeInput(char* input) {
  for (int i=0; input[i] != '\0'; i++) {
    if ('a' <= input[i] && 'z' >= input[i]) {
      input[i] -= 32; //capitalize everything
    }
  }
}
//gets string of n size from cin without blowing things up
void get(char* buffer, size_t size) {
  cin.get(buffer, size);
  cin.clear();
  while (cin.get() != '\n') {}
}
//from classes assignment so a lot of the var names are weird
bool useItem(char* valuetoprint) {
  while (true) {
    char correct;
    while (correct != 'y' && correct != 'n') {
      cout << "Do you want to use the " << valuetoprint << "? (y/n)";
      cin.get(correct);
      if (correct != '\n') {
        while (cin.get() != '\n') {}
      }
      if (correct == 'y') {
        return true;
      } else if (correct == 'n') {
        cout << "Retrying...\n";
        return false;
      } else {
        cout << "You must enter y or n.\n";
      }
    }
  }
}
const char* getName(const char* name) {return name;}
const char* getName(Item item) {return item.name;}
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
//returns which vec to draw the return from and what the loc in the vec is
pair<bool, int> fixedPrompt(const char* message, vector<const char*> allowableWords, vector<Item> allowableItems) {
  while (true) {
    cout << message;
    //if there are word options available
    if (allowableWords.size()>0) {
      itemsInList("Valid options include ", allowableWords);
    }
    //if there are items available
    if (allowableItems.size()>0) {
      if (allowableWords.size()>0) {
        cout << " ";
      }
      itemsInList("You may use items ", allowableItems);
    }
    cout << "\n";
    //get input
    int max = 0;
    for (const char* item : allowableWords) {
      if (strlen(item) > max) {
        max = strlen(item);
      }
    }
    for (int id=0; id<allowableItems.size(); id++) {
      if (strlen(allowableItems[id].name) > max) {
        max = strlen(allowableItems[id].name);
      }
    }
    char buffer[max+1];
    get(buffer, max+1);
    capitalizeInput(buffer);
    int id = 0;
    bool found = false;
    bool which = 0;
    for (id=0; id<allowableWords.size(); id++) {
      if (!strcmp(buffer, allowableWords[id])) {
        found = true;
        which = 0;
        break;
      }
    }
    for (int itemID=0; itemID<allowableItems.size(); itemID++) {
      if (!strcmp(buffer, allowableItems[itemID].name)) {
        id=itemID;
        found = true;
        which = 1;
        break;
      }
    }
    if (found) {
      return {which, id};
    } else {
      cout << "Error: command not found. Try again.\n";
    }
  }
}
