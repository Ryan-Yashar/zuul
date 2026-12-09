#include "../include/Helpers.h"

using coord = pair<int, int>;
coord operator+(const coord first, const coord second) {
  return {first.first+second.first, first.second+second.second};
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
int fixedPrompt(const char* message, vector<const char*> allowable) {
  int max = 0;
  bool found = false;
  int id = 0;
  for (const char* item : allowable) {
    if (strlen(item) > max) {
      max = strlen(item);
    }
  }
  char* buffer;
  while (true) {
    cout << message;
    get(buffer, max);
    capitalizeInput(buffer);
    found = false;
    for (int id : allowable) {
      if (!strcmp(buffer, allowable[id])) {
        found = true;
        break;
    }
    if (found) {
      return id;
    } else {
      cout << "Error: command not found. Try again.\n";
    }
  }
}
