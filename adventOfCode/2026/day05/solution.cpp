#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

enum class OPERATION {
  THREE,
  SEVEN,
  BKSP,
  M_8,
  M_9,
  D_2,
  ZERO_NINE,
  ONE_NINE,
  OCT,
  COUNT
};

class Operator {
public:
  int32_t value = 0;
  void apply(const OPERATION operation) {
    switch (operation) {
    case OPERATION::THREE:
      value *= 10;
      value += 3;
      break;
    case OPERATION::SEVEN:
      value *= 10;
      value += 7;
      break;
    case OPERATION::BKSP:
      value /= 10;
      break;
    case OPERATION::M_8:
      value *= 8;
      break;
    case OPERATION::M_9:
      value *= 9;
      break;
    case OPERATION::D_2:
      value /= 2;
      break;
    case OPERATION::ZERO_NINE: {
      auto str = std::to_string(value);
      for (auto &c : str)
        if (c == '0')
          c = '9';
      value = stoi(str);
      break;
    }
    case OPERATION::ONE_NINE: {
      auto str = std::to_string(value);
      for (auto &c : str)
        if (c == '1')
          c = '9';
      value = stoi(str);
      break;
    }
    case OPERATION::OCT:
      auto oct = std::format("{:#o}", value);
      value = stoi(oct);
      break;
    }
  }
};

class Operator2 {
public:
  int32_t value = 0;
  void apply(const OPERATION operation) {
    switch (operation) {
    case OPERATION::THREE: {
      int32_t new_value = value;
      new_value *= 10;
      new_value += 3;
      if (new_value < 10000)
        value = new_value;
      break;
    }
    case OPERATION::SEVEN: {
      int32_t new_value = value;
      new_value *= 10;
      new_value += 7;
      if (new_value < 10000)
        value = new_value;
      break;
    }
    case OPERATION::BKSP: {
      int32_t new_value = value;
      new_value /= 10;
      if (new_value < 10000)
        value = new_value;
      break;
    }
    case OPERATION::M_8: {
      int32_t new_value = value;
      new_value *= 8;
      if (new_value < 10000)
        value = new_value;
      break;
    }
    case OPERATION::M_9: {
      int32_t new_value = value;
      new_value *= 9;
      if (new_value < 10000)
        value = new_value;
      break;
    }
    case OPERATION::D_2: {
      int32_t new_value = value;
      new_value /= 2;
      if (new_value < 10000)
        value = new_value;
      break;
    }
    case OPERATION::ZERO_NINE: {
      auto str = std::to_string(value);
      for (auto &c : str)
        if (c == '0')
          c = '9';
      value = stoi(str);
      break;
    }
    case OPERATION::ONE_NINE: {
      auto str = std::to_string(value);
      for (auto &c : str)
        if (c == '1')
          c = '9';
      value = stoi(str);
      break;
    }
    case OPERATION::OCT: {
      int32_t new_value = value;
      auto oct = std::format("{:#o}", new_value);
      new_value = stoi(oct);
      if (new_value < 10000)
        value = new_value;
      break;
    }
    }
  }
};

void part1() {
  std::unordered_set<int32_t> values;
  for (size_t i = 0; i < static_cast<size_t>(OPERATION::COUNT); ++i)
    for (size_t j = 0; j < static_cast<size_t>(OPERATION::COUNT); ++j)
      for (size_t k = 0; k < static_cast<size_t>(OPERATION::COUNT); ++k) {
        auto op = Operator();
        op.apply(static_cast<OPERATION>(i));
        op.apply(static_cast<OPERATION>(j));
        op.apply(static_cast<OPERATION>(k));
        values.insert(op.value);
      }

  int32_t total = 0;
  for (const auto &v : values)
    total += v;
  std::cout << total << '\n';
}

void part2() {
  std::unordered_set<int32_t> values;
  std::unordered_set<int32_t> new_values;
  values.insert(0);
  Operator2 op;
  while (true) {
    for (auto v : values) {
      for (size_t i = 0; i < static_cast<size_t>(OPERATION::COUNT); ++i) {
        op.value = v;
        op.apply(static_cast<OPERATION>(i));
        new_values.insert(op.value);
      }
    }
    if (new_values.size() == values.size())
      break;
    else {
      values = new_values;
      new_values.clear();
    }
  }
  int32_t total = 0;
  for (const auto &v : values)
    total += v;
  std::cout << total << '\n';
}

int main(int argc, char *argv[]) {
  part1();

  part2();
}
