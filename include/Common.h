#pragma once

#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <map>
#include <functional>
#include <utility>
#include <random>
#include <cstring>

using namespace std;

using coord = pair<int, int>;
coord operator+(const coord first, const coord second);