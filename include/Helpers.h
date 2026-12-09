#pragma once

#include "Common.h"

//check if a vector of type T contains an item of type T. if true, returns the id for where it is true, if false returns -1
using coord = pair<int, int>;
coord operator+(const coord first, const coord second);
template <typename T>
int vecHas(const vector<T>& vec, T item) {
  for (int itemID = 0; itemID<vec.size(); itemID++) {
    if (vec[itemID] == item) {
      return itemID;
    }
  }
  return -1;
}