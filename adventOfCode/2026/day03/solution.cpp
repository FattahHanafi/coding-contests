#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

void readFile(const std::string filename,
              std::vector<std::vector<bool>> *values) {
  std::ifstream file(filename);
  std::string str;

  while (std::getline(file, str)) {
    values->emplace_back(std::vector<bool>());
    for (const auto c : str) {
      values->back().emplace_back(c == '#' ? 1 : 0);
    }
  }
}

void part1(const std::vector<std::vector<bool>> &values) {
  size_t total = 0;
  const size_t width = values.size();
  for (size_t i = 0; i < width - 1; ++i)
    for (size_t j = 0; j < width - 1; ++j)
      for (size_t k = 1; k < width - std::max(i, j); ++k)
        total += values[i][j] && values[i + k][j] && values[i + k][j + k] &&
                 values[i][j + k];
  std::cout << total << '\n';
}

void part2(const std::vector<std::vector<bool>> &values) {
  size_t total = 0;
  const size_t width = values.size();
  for (size_t i = 0; i < width - 1; ++i)
    for (size_t j = 0; j < width - 1; ++j) {
      if (values[i][j] == 0)
        continue;
      for (size_t u = 1; u < width; ++u) {
        for (size_t v = 0; v < width; ++v) {
          std::array<size_t, 3> x{i + u, i + u - v, i - v};
          std::array<size_t, 3> y{j + v, j + v + u, j + u};

          bool xv = std::all_of(x.cbegin(), x.cend(),
                                [&](size_t s) { return s < width; });
          bool yv = std::all_of(y.cbegin(), y.cend(),
                                [&](size_t s) { return s < width; });
          if (xv && yv) {
            total +=
                values[x[0]][y[0]] && values[x[1]][y[1]] && values[x[2]][y[2]];
          }
        }
      }
    }
  std::cout << total << '\n';
}

int main(int argc, char *argv[]) {
  std::vector<std::vector<bool>> values;
  readFile("input.txt", &values);

  part1(values);

  part2(values);
}
