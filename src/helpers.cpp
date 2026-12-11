#include "../include/Helpers.h"

using coord = pair<int, int>;
coord operator+(const coord first, const coord second) {
  return {first.first+second.first, first.second+second.second};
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
void itemsInList(const char* description, vector<Item> itemsList) {
  cout << description;
  for (int id = 0; id<itemsList.size(); id++) {
    if (id == itemsList.size()-1) {
      if (itemsList.size() == 1) {
        cout << "\"" << itemsList[id].name << "\".";
      } else {
        cout << "and \"" << itemsList[id].name << "\".";
      }
    } else {
      cout << "\"" << itemsList[id].name << "\", ";
    }
  }
}
//returns which vec to draw the return from and what the loc in the vec is
pair<bool, int> fixedPrompt(const char* message, vector<const char*> allowableWords, vector<Item> allowableItems) {
  while (true) {
    cout << message;
    //if there are word options available
    if (allowableWords.size()>0) {
      cout << "Valid options include ";
      for (int id = 0; id<allowableWords.size(); id++) {
        if (id == allowableWords.size()-1) {
          if (allowableWords.size() == 1) {
            cout << "\"" << allowableWords[id] << "\".";
          } else {
            cout << "and \"" << allowableWords[id] << "\".";
          }
        } else {
          cout << "\"" << allowableWords[id] << "\", ";
        }
      }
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
