#include "../include/Helpers.h"

using coord = pair<int, int>;
coord operator+(const coord first, const coord second) {
  return {first.first+second.first, first.second+second.second};
}