#include "util.hpp"
#include <cassert>
#include <iostream>
#include <iterator>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <sys/types.h>
#include <utility>
#include <vector>

namespace day05 {

using Rules = std::pair<int, int>;
using Updates = std::vector<int>;
using Graph = std::vector<std::vector<int>>;

[[nodiscard]] auto parse_input(std::string_view input)
    -> std::pair<std::vector<Rules>, std ::vector<Updates>> {
  std::vector<Rules> rules{};
  std::vector<Updates> updates{};
  std::istringstream iss{std::string{input}};
  std::string line{};
  while (std::getline(iss, line) && line != "") {
    std::istringstream iss2{line};
    char c;
    int a, b;
    iss2 >> a >> c >> b;
    rules.emplace_back(a, b);
  }
  while (std::getline(iss, line)) {
    std::istringstream iss2{line};
    int a;
    char c;
    updates.push_back({});
    while (iss2 >> a >> c) {
      updates.back().push_back(a);
    }
    iss2 >> a;
    updates.back().push_back(a);
  }
  return std::make_pair(rules, updates);
}

auto toposort(Graph &adj) -> std::vector<int> {
  std::vector<int> indegree(100, 0);
  for (auto u{0u}; u < adj.size(); u++) {
    for (auto v : adj[u]) {
      indegree[v]++;
    }
  }

  std::queue<int> q;
  for (auto i{0u}; i < adj.size(); i++) {
    if (indegree[i] == 0)
      q.push(i);
  }

  std::vector<int> result;

  while (!q.empty()) {
    auto u{q.front()};
    q.pop();

    result.push_back(u);

    for (auto v : adj[u]) {
      indegree[v]--;
      if (indegree[v] == 0)
        q.push(v);
    }
  }

  return result;
}

auto update_page_index(std::vector<int> &index, const Updates &update) -> void {
  for (auto &x : index)
    x = -1;
  for (auto i{0u}; i < update.size(); i++) {
    index[update[i]] = i;
  }
}

auto parta(std::string_view input) -> long long {
  auto [rules, updates] = parse_input(input);
  long long middle_pages{0};
  std::vector<ssize_t> page_index(100, -1);

  for (const auto &update : updates) {

    bool is_safe{true};
    for (auto &x : page_index)
      x = -1;

    for (ssize_t i{0}; i < std::ssize(update); i++) {
      page_index[update[i]] = i;
    }

    for (const auto &rule : rules) {
      if (page_index[rule.first] != -1 && page_index[rule.second] != -1) {
        if (page_index[rule.first] > page_index[rule.second]) {
          is_safe = false;
        }
      }
    }

    if (is_safe) {
      middle_pages += update[update.size() / 2];
    }
  }

  return middle_pages;
}

auto partb(std::string_view input) -> long long {
  auto [rules, updates] = parse_input(input);
  long long middle_pages{0};
  std::vector<int> page_index(100, -1);

  for (auto &update : updates) {
    update_page_index(page_index, update);

    Graph adj(100);

    std::set<int> indices{};
    for (const auto &rule : rules) {
      if (page_index[rule.first] != -1 && page_index[rule.second] != -1) {
        adj[rule.first].push_back(rule.second);
        indices.insert(page_index[rule.first]);
        indices.insert(page_index[rule.second]);
      }
    }

    for (auto x : update)
      std::cout << x << " ";
    std::cout << "\n";
    auto topo_sorted{toposort(adj)};
    for (auto x : topo_sorted)
      std::cout << x << " ";
    std::cout << "\n";

    assert(topo_sorted.size() <= indices.size());

    for (auto i{0u}; i < topo_sorted.size(); i++) {
      update[*indices.begin()] = topo_sorted[i];
      indices.erase(indices.begin());
    }

    if (topo_sorted.size()) {
      middle_pages += update[update.size() / 2];
    }
  }

  return middle_pages;
}

REGISTER_DAY(5, parta, partb);

} // namespace day05
