#include "util.hpp"
#include <algorithm>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace day05 {

// Source - https://stackoverflow.com/a/56891830
// Posted by Altinsystems, modified by community. See post 'Timeline' for change
// history Retrieved 2026-12-05, License - CC BY-SA 4.0
std::string replace(std::string str, std::string substr1, std::string substr2) {
  for (size_t index = str.find(substr1, 0);
       index != std::string::npos && substr1.length();
       index = str.find(substr1, index + substr2.length()))
    str.replace(index, substr1.length(), substr2);
  return str;
}

enum class button_t { VAL, MUL, DIV, SUB, OCT, BKS };

struct Button {
  long long value{-1};
  long long to_sub{-1};
  button_t button{button_t::VAL};
};

auto parse_input(std::string_view input) -> std::vector<Button> {
  std::vector<Button> buttons;
  auto curr{0u};
  for (auto i{1u}; i < input.size(); i++) {
    if (input[i] == ']') {
      auto word = input.substr(curr + 1, i - curr - 1);
      curr = i + 2;
      struct Button butt;
      if (word == "oct") {
        butt.button = button_t::OCT;
      } else if (word == "bksp") {
        butt.button = button_t::BKS;
      } else if (word[0] == '*') {
        butt.button = button_t::MUL;
        butt.value = std::stoll(word.data() + 1);
      } else if (word[0] == '/') {
        butt.button = button_t::DIV;
        butt.value = std::stoll(word.data() + 1);
      } else if (word.contains('-')) {
        auto first = word.find_first_of('-');
        auto a = word.substr(0, first);
        auto second = first + 2;
        auto b = word.substr(second);
        butt.to_sub = std::stoll(a.data());
        butt.value = std::stoll(b.data());
        butt.button = button_t::SUB;
      } else {
        butt.value = std::stoll(word.data());
        butt.button = button_t::VAL;
      }
      buttons.emplace_back(std::move(butt));
    }
  }
  return buttons;
}

auto apply_button(const struct Button &button, long long number) -> long long {
  switch (button.button) {
  case button_t::VAL: {
    if (number == 0)
      return button.value;
    return std::stoll(std::to_string(number) + std::to_string(button.value));
  }
  case button_t::MUL: {
    return number * button.value;
  }
  case button_t::DIV: {
    return number / button.value;
  }
  case button_t::SUB: {
    auto str = std::to_string(number);
    str = replace(str, std::to_string(button.to_sub),
                  std::to_string(button.value));
    return std::stoll(str);
  }
  case button_t::OCT: {
    std::ostringstream oss;
    oss << std::oct << number;
    return std::stoll(oss.str());
  }
  case button_t::BKS: {
    auto str = std::to_string(number);
    str.pop_back();
    if (str.empty()) {
      str = "0";
    }
    return std::stoll(str);
  }
  }
  return 0ll;
}

auto parta(std::string_view input) -> long long {
  auto buttons = parse_input(input);

  // construct graph
  std::vector<std::vector<size_t>> adj(buttons.size() * 3);
  // first row points to all elements of second row
  for (auto i{0u}; i < buttons.size(); i++) {
    for (auto j{0u}; j < buttons.size(); j++) {
      adj[i].emplace_back(buttons.size() + j);
    }
  }
  // second row poitns to all elements of third row
  for (auto i{0u}; i < buttons.size(); i++) {
    for (auto j{0u}; j < buttons.size(); j++) {
      adj[buttons.size() + i].emplace_back(2 * buttons.size() + j);
    }
  }

  std::set<long long> unique{0};
  std::queue<std::pair<size_t, long long>> q;
  for (auto i{0u}; i < buttons.size(); i++) {
    q.emplace(i, 0);
  }
  while (!q.empty()) {
    auto [u, num] = q.front();
    q.pop();

    num = apply_button(buttons[u % buttons.size()], num);
    unique.insert(num);

    for (auto v : adj[u]) {
      q.emplace(v, num);
    }
  }

  long long sum{0};
  for (auto x : unique) {
    // std::cout << x << std::endl;
    sum += x;
  }

  return sum;
}

auto partb(std::string_view input) -> long long {
  auto buttons = parse_input(input);

  // construct graph
  std::vector<std::vector<size_t>> adj(buttons.size() * 3);
  for (auto i{0u}; i < buttons.size(); i++) {
    for (auto j{0u}; j < buttons.size(); j++) {
      adj[i].emplace_back(j);
    }
  }

  std::set<long long> unique{0};
  std::queue<std::pair<size_t, long long>> q;
  for (auto i{0u}; i < buttons.size(); i++) {
    q.emplace(i, 0);
  }
  while (!q.empty()) {
    auto [u, num] = q.front();
    q.pop();

    num = apply_button(buttons[u], num);

    if (std::to_string(num).size() > 4 || unique.contains(num))
      continue;

    unique.insert(num);

    for (auto v : adj[u]) {
      q.emplace(v, num);
    }
  }

  long long sum{0};
  for (auto x : unique) {
    sum += x;
  }

  return sum;
}

REGISTER_DAY(5, parta, partb);

} // namespace day05
