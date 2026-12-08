#include "util.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace day01 {
auto NUMBER_ELEMS = 1000;

auto parse_input(std::string input) -> std::vector<int> {
  std::vector<int> id_list{};
  std::istringstream iss{input};
  int a;
  while (iss >> a)
    id_list.emplace_back(a);
  return id_list;
}

auto parta(std::string_view input) -> long long {
  auto id_list{parse_input(std::string(input))};
  std::vector<std::pair<long long, int>> f(NUMBER_ELEMS);
  for (auto i{0}; i < NUMBER_ELEMS; i++) {
    f[i].second = i;
    f[i].first = 0LL;
  }
  for (auto x : id_list)
    f[x].first++;
  sort(f.rbegin(), f.rend());
  return f[0].second * f[1].second * f[2].second;
}

auto partb(std::string_view input) -> long long {
  auto id_list{parse_input(std::string(input))};
  std::map<int, std::pair<long long, int>> f;
  for (auto x : id_list) {
    f[x].first++;
    f[x].second = x;
  }
  std::vector<std::pair<long long, int>> flat;
  for (auto [x, y] : f)
    flat.emplace_back(y);
  sort(flat.begin(), flat.end());
  return flat[0].second * flat[1].second * flat[2].second;
}

REGISTER_DAY(1, parta, partb);

} // namespace day01
