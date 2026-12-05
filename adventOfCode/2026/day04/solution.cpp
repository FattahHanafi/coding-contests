#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

void readFile(const std::string filename,
              std::vector<std::vector<int32_t>> *values) {
  std::ifstream file(filename);
  std::string str;
  while (std::getline(file, str)) {
    values->emplace_back(std::vector<int32_t>());
    for (const char v : str) {
      switch (v) {
      case 'r':
        values->back().emplace_back(1);
        break;
      case 'o':
        values->back().emplace_back(2);
        break;
      case 'y':
        values->back().emplace_back(3);
        break;
      case 'g':
        values->back().emplace_back(4);
        break;
      case 'b':
        values->back().emplace_back(5);
        break;
      case 'v':
        values->back().emplace_back(6);
        break;
      case '?':
        values->back().emplace_back(0);
        break;
      }
    }
  }
}

void part1(const std::vector<std::vector<int32_t>> &values) {
  int32_t total = 0;
  for (const auto &value : values) {
    std::unordered_set<int32_t> all;

    for (const auto v : value) {
      if (v != 0) {
        all.insert(v);
      }
    }

    size_t s = all.size();
    if (s <= 1) {
      total += 1;
    } else {
      const size_t width = value.size();
      while (s < width) {
        std::vector<std::set<int32_t>> sets;
        sets.resize(s);
        for (size_t i = 0; i < width; ++i) {
          if (value[i] != 0) {
            sets[i % s].insert(value[i]);
          }
        }

        bool all_set =
            std::all_of(sets.cbegin(), sets.cend(),
                        [](std::set<int32_t> set) { return set.size() <= 1; });

        if (all_set) {
          break;
        } else {
          s += 1;
        }
      }
      total += s;
    }
  }

  std::cout << total << '\n';
}

void part2(std::vector<std::vector<int32_t>> &values) {
  std::vector<std::vector<int32_t>> con_vec;
  con_vec.emplace_back(std::vector<int32_t>());
  for (const auto v : values) {
    con_vec.front().insert(con_vec.front().end(), v.begin(), v.end());
  }
  part1(con_vec);
}

int main(int argc, char *argv[]) {
  std::vector<std::vector<int32_t>> values;
  readFile("input.txt", &values);

  part1(values);

  part2(values);
}
