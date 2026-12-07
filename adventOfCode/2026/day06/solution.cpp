#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

void readFile(const std::string filename,
              std::unordered_map<int32_t, std::vector<int32_t>> &values) {
  std::ifstream file(filename);
  std::string str;
  size_t start = 0;
  size_t end;
  while (std::getline(file, str)) {
    end = str.find_first_of("-");
    auto key = std::stoi(str.substr(start, end));
    start = end + 1;
    while (end != std::string::npos) {
      end = str.find_first_of(",", start);
      auto value = std::stoi(str.substr(start, end));
      if (values.contains(key)) {
        values[key].emplace_back(value);
      } else {
        std::pair<int32_t, std::vector<int32_t>> pair;
        pair.first = key;
        pair.second.clear();
        pair.second.emplace_back(value);
        values.insert(pair);
      }
      if (values.contains(value)) {
        values[value].emplace_back(key);
      } else {
        std::pair<int32_t, std::vector<int32_t>> pair;
        pair.first = value;
        pair.second.clear();
        pair.second.emplace_back(key);
        values.insert(pair);
      }
      start = end + 1;
    }
  }
}

void part1(std::unordered_map<int32_t, std::vector<int32_t>> &values) {
  std::unordered_set<int32_t> visited;
  int32_t current;
  for (const auto &v : values) {
    if (v.second.size() == 2) {
      current = v.first;
      visited.insert(current);
    }
  }
  const size_t N = 41 / 2;

  for (size_t i = 0; i < N; ++i) {
    const auto adj = values[current];
    std::vector<int32_t> new_adj;
    for (const auto a : adj) {
      if (!visited.contains(a)) {
        new_adj.emplace_back(a);
        visited.insert(a);
      }
    }

    auto v1 = values[new_adj[0]];
    auto v2 = values[new_adj[1]];

    for (const auto v : v1) {
      if (!visited.contains(v)) {
        auto it = std::find(v2.cbegin(), v2.cend(), v);
        if (it != v2.end()) {
          current = v;
          visited.insert(v);
        }
      }
    }
  }
  std::cout << current << '\n';
}

void part2(std::unordered_map<int32_t, std::vector<int32_t>> &values) {
  std::unordered_set<int32_t> visited;
  std::array<std::array<int32_t, 41>, 41> coordinates{0};
  for (const auto &v : values) {
    if (v.second.size() == 2) {
      coordinates[0][0] = v.first;
      visited.insert(v.first);
      break;
    }
  }
  coordinates[0][1] = values[coordinates[0][0]][0];
  coordinates[1][0] = values[coordinates[0][0]][1];
  visited.insert(coordinates[0][1]);
  visited.insert(coordinates[1][0]);

  for (size_t i = 2; i < 41; ++i) {
    int32_t prv = coordinates[0][i - 1];
    auto adj = values[prv];
    for (const auto a : adj) {
      if (!visited.contains(a) && values[a].size() == (i == 40 ? 2 : 3)) {
        coordinates[0][i] = a;
        visited.insert(a);
      }
    }
  }
  for (size_t i = 2; i < 41; ++i) {
    int32_t prv = coordinates[i - 1][0];
    auto adj = values[prv];
    for (const auto a : adj) {
      if (!visited.contains(a) && values[a].size() == (i == 40 ? 2 : 3)) {
        coordinates[i][0] = a;
        visited.insert(a);
      }
    }
  }

  for (size_t i = 1; i < 41; ++i)
    for (size_t j = 1; j < 41; ++j) {
      auto u_adj = values[coordinates[i][j - 1]];
      auto l_adj = values[coordinates[i - 1][j]];
      for (const auto u : u_adj) {
        if (!visited.contains(u)) {
          auto it = std::find(l_adj.cbegin(), l_adj.cend(), u);
          if (it != l_adj.cend()) {
            coordinates[i][j] = u;
            visited.insert(u);
          }
        }
      }
    }

  size_t i_1, j_1, i_2026, j_2026;
  for (size_t i = 0; i < 41; ++i)
    for (size_t j = 0; j < 41; ++j) {
      int32_t value = coordinates[i][j];
      if (value == 1 || value == 2 || value == 3 || value == 2026)
        if (value == 1) {
          i_1 = i;
          j_1 = j;
        }
      if (value == 2026) {
        i_2026 = i;
        j_2026 = j;
      }
    }
  std::cout << j_2026 + (47 - j_1) << ',' << i_2026 + (30 - i_1) << '\n';
}

int main(int argc, char *argv[]) {
  std::unordered_map<int32_t, std::vector<int32_t>> values;
  readFile("input.txt", values);

  part1(values);

  part2(values);
}
