#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

void readFile(const std::string filename, std::vector<int32_t> *values) {
  std::ifstream file(filename);
  std::string str;
  while (std::getline(file, str)) {
    values->emplace_back(std::stoi(str));
  }
}

void part1(const std::vector<int32_t> &values) {
  std::array<int32_t, 1000> m;
  std::fill(m.begin(), m.end(), 0);

  for (const auto v : values) {
    m[v] += 1;
  }

  size_t tot = 1;
  for (size_t i = 0; i < 3; ++i) {
    auto it = std::max_element(m.cbegin(), m.cend());
    auto dis = std::distance(m.cbegin(), it);
    tot *= dis;
    m[dis] = 0;
  }

  std::cout << tot << '\n';
}

void part2(const std::vector<int32_t> &values) {
  int32_t max_val = std::numeric_limits<int32_t>::max();
  std::array<int32_t, 1000> m;
  std::fill(m.begin(), m.end(), max_val);

  for (const auto v : values) {
    m[v] += 1;
  }

  size_t tot = 1;
  for (size_t i = 0; i < 3; ++i) {
    auto it = std::min_element(m.cbegin(), m.cend());
    auto dis = std::distance(m.cbegin(), it);
    tot *= dis;
    m[dis] = max_val;
  }

  std::cout << tot << '\n';
}

int main(int argc, char *argv[]) {
  std::vector<int32_t> values;
  readFile("input.txt", &values);

  part1(values);

  part2(values);
}
