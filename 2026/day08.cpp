#include "util.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <string_view>

namespace day08 {

auto split(std::string_view input, char delim)
    -> std::vector<std::string_view> {
  std::vector<std::string_view> result;
  auto curr{0uz};
  for (auto i{1uz}; i < input.size(); i++) {
    if (input[i] == delim) {
      result.emplace_back(input.substr(curr, i - curr));
      curr = i + 1;
    }
  }
  if (curr < input.size())
    result.emplace_back(input.substr(curr));
  return result;
}

struct parameters_t {
  std::string seed;
  int start{0};
  int length{0};
};

auto parse_input(std::string_view input) -> struct parameters_t {
  auto lines = split(input, '\n');
  struct parameters_t res{.seed = std::string(split(lines[0], ' ')[1]),
                          .start = std::atoi(split(lines[1], ' ')[2].data()),
                          .length = std::atoi(split(lines[2], ' ')[2].data())};
  return res;
}

auto parta(std::string_view input) -> std::string {
  auto params{parse_input(input)};
  auto target_length = params.start + params.length;
  auto str = params.seed;
  int n = 1;
  while (str.length() < static_cast<size_t>(target_length)) {
    auto tmp = str.substr(n - 1, n);
    std::reverse(tmp.begin(), tmp.end());
    str += tmp;
    n++;
  }
  auto ans = str.substr(params.start - 1, params.length);
  return ans;
}

auto partb(std::string_view input) -> std::string {
  auto params{parse_input(input)};
  long long seed_size = params.seed.size();

  auto nth_tri = [](long long n) -> long long { return (n * n + n) / 2; };
  auto nth_tri_root = [](long long a) -> long long {
    if (a <= 0)
      return 0ll;
    return (std::sqrt(1 + 8 * a) - 1) / 2;
  };
  auto get_prev = [&params, &nth_tri, &seed_size,
                   &nth_tri_root](long long idx) -> long long {
    auto nth = nth_tri_root(idx - seed_size);
    auto k = (idx - seed_size) - nth_tri(nth);
    auto j = 2 * nth - k;
    return j;
  };
  auto get_char = [&params, &get_prev, &seed_size](long long idx) -> char {
    while (idx >= seed_size) {
      idx = get_prev(idx);
    }
    return params.seed[idx];
  };

  long long start = params.start + 1'00'000'000'000'000 - 1;
  std::string ans;
  for (auto i{0ll}; i < params.length; i++) {
    auto idx = start + i;
    ans.push_back(get_char(idx));
  }

  return ans;
}

REGISTER_DAY(8, parta, partb);
} // namespace day08
