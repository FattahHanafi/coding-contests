#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

void readFile(const std::string filename, std::vector<int32_t> *values) {
  std::ifstream file(filename);
  std::string str;
  std::getline(file, str);
  for (const char v : str) {
    switch (v) {
    case 'r':
      values->emplace_back(1);
      break;
    case 'o':
      values->emplace_back(2);
      break;
    case 'y':
      values->emplace_back(3);
      break;
    case 'g':
      values->emplace_back(4);
      break;
    case 'b':
      values->emplace_back(5);
      break;
    case 'v':
      values->emplace_back(6);
      break;
    }
  }
}

void part1(const std::vector<int32_t> &values) {
  int32_t current = 1;
  int32_t total = 0;
  for (const auto v : values) {
    int32_t dis = (v - current);
    if (dis <= 0) {
      dis += 6;
    }
    total += dis;
    current = v;
  }
  std::cout << total << '\n';
}

void part2(const std::vector<int32_t> &values) {
  int32_t current = 1;
  int32_t total = 0;
  auto r_dist = std::count(values.cbegin(), values.cend(), 1);
  total += 6 * r_dist;

  auto v_dist = std::count(values.cbegin(), values.cend(), 6);
  if (v_dist) {
    int32_t dis = 6 - current;
    if (dis <= 0)
      dis += 6;
    total += dis + (v_dist - 1) * 6;
    current = 6;
  }

  auto b_dist = std::count(values.cbegin(), values.cend(), 5);
  if (b_dist) {
    int32_t dis = 5 - current;
    if (dis <= 0)
      dis += 6;
    total += dis + (b_dist - 1) * 6;
    current = 5;
  }

  auto g_dist = std::count(values.cbegin(), values.cend(), 4);
  if (g_dist) {
    int32_t dis = 4 - current;
    if (dis <= 0)
      dis += 6;
    total += dis + (g_dist - 1) * 6;
    current = 4;
  }

  auto y_dist = std::count(values.cbegin(), values.cend(), 3);
  if (y_dist) {
    int32_t dis = 3 - current;
    if (dis <= 0)
      dis += 6;
    total += dis + (y_dist - 1) * 6;
    current = 3;
  }

  auto o_dist = std::count(values.cbegin(), values.cend(), 2);
  if (o_dist) {
    int32_t dis = 2 - current;
    if (dis <= 0)
      dis += 6;
    total += dis + (o_dist - 1) * 6;
    current = 2;
  }

  std::cout << total << '\n';
}

int main(int argc, char *argv[]) {
  std::vector<int32_t> values;
  readFile("input.txt", &values);

  part1(values);

  part2(values);
}
