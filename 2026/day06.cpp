#include "util.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace day06 {

auto print_array(const std::vector<long long> &arr) -> void {
  for (const auto &x : arr) {
    std::cout << x << " ";
  }
  std::cout << std::endl;
}
auto print_set(const std::set<std::pair<long long, long long>> &st) -> void {
  for (const auto &[x, y] : st) {
    std::cout << "(" << x << "," << y << ")" << " ";
  }
  std::cout << std::endl;
}

auto parse_input(std::string_view input)
    -> std::unordered_map<long long, std::set<long long>> {
  std::unordered_map<long long, std::set<long long>> adj;
  std::istringstream iss{std::string(input)};
  std::string line;
  while (std::getline(iss, line)) {
    long long node{-1};
    size_t curr{0};
    for (auto i{0uz}; i < line.size(); i++) {
      if (line[i] == '-') {
        node = std::stoll(line.substr(curr, i - curr));
        curr = i + 1;
      }
      if (line[i] == ',') {
        assert(node != -1);
        auto v = std::stoll(line.substr(curr, i - curr));
        adj[node].insert(v);
        adj[v].insert(node);
        curr = i + 1;
      }
    }
    auto v = std::stoll(line.substr(curr));
    adj[node].insert(v);
    adj[v].insert(node);
  }

  return adj;
}

auto bfs_distance(std::unordered_map<long long, std::set<long long>> &adj,
                  long long start, long long end) -> long long {
  std::unordered_map<long long, long long> visited;
  visited[start] = 1;
  std::queue<long long> q;
  q.push(start);
  while (!q.empty()) {
    auto u = q.front();
    q.pop();

    for (auto v : adj[u]) {
      if (visited.count(v))
        continue;
      visited[v] = visited[u] + 1;
      if (v == end) {
        return visited[v];
      }
      q.push(v);
    }
  }
  return LLONG_MAX;
}

auto bfs_path(std::unordered_map<long long, std::set<long long>> &adj,
              long long start, long long end) -> std::vector<long long> {
  std::unordered_map<long long, long long> visited, parent;
  visited[start] = 1;
  parent[start] = -1;
  std::queue<long long> q;
  q.push(start);
  while (!q.empty()) {
    auto u = q.front();
    q.pop();

    if (u == end)
      break;

    for (auto v : adj[u]) {
      if (visited.count(v))
        continue;
      visited[v] = visited[u] + 1;
      parent[v] = u;
      q.push(v);
    }
  }

  std::vector<long long> path;
  for (auto v = end; v != -1; v = parent[v]) {
    path.push_back(v);
  }
  std::reverse(path.begin(), path.end());
  return path;
}

auto parta(std::string_view input) -> long long {
  auto adj{parse_input(input)};

  std::vector<long long> corners{};
  for (auto [node, adjlist] : adj) {
    if (adjlist.size() == 2) {
      corners.emplace_back(node);
    }
  }
  assert(corners.size() == 4);

  std::vector<long long> path1, path2, path3, path4;
  std::vector<std::vector<long long>> paths;
  for (auto i{0uz}; i < corners.size(); i++) {
    for (auto j{i + 1}; j < corners.size(); j++) {
      paths.emplace_back(bfs_path(adj, corners[i], corners[j]));
    }
  }
  assert(paths.size() == 6);
  std::sort(
      paths.begin(), paths.end(),
      [](const std::vector<long long> &a, const std::vector<long long> &b) {
        return a.size() < b.size();
      });

  path1 = paths[0];
  path2 = paths[1];
  path3 = paths[2];
  path4 = paths[3];

  if (path1.front() == path2.front() || path1.back() == path2.back() ||
      path1.front() == path2.back() || path1.back() == path2.front()) {
    swap(path2, path3);
  }
  if (path1.front() == path2.front() || path1.back() == path2.back() ||
      path1.front() == path2.back() || path1.back() == path2.front()) {
    swap(path2, path4);
  }

  auto node1 = path1[path1.size() / 2];
  auto node2 = path2[path2.size() / 2];

  auto final_path = bfs_path(adj, node1, node2);
  auto final_node = final_path[final_path.size() / 2];

  return final_node;
}

auto all_points(long long x, long long y, long long r)
    -> std::set<std::pair<long long, long long>> {
  std::set<std::pair<long long, long long>> reachable;
  for (auto offset{0ll}; offset < r; offset++) {
    auto inv_off = r - offset;
    reachable.insert({x + offset, y + inv_off});
    reachable.insert({x + inv_off, y - offset});
    reachable.insert({x - offset, y - inv_off});
    reachable.insert({x - inv_off, y + offset});
  }
  return reachable;
}

auto partb(std::string_view input) -> long long {
  auto adj{parse_input(input)};

  std::pair<long long, long long> point1{47, 30};
  std::pair<long long, long long> point2{29, 59};
  std::pair<long long, long long> point3{56, 35};

  long long target = 2026;

  auto r1 = bfs_distance(adj, 1, target) - 1;
  auto r2 = bfs_distance(adj, 2, target) - 1;
  auto r3 = bfs_distance(adj, 3, target) - 1;

  auto set1 = all_points(point1.first, point1.second, r1);
  auto set2 = all_points(point2.first, point2.second, r2);
  auto set3 = all_points(point3.first, point3.second, r3);

  std::set<std::pair<long long, long long>> intersect12;
  std::set<std::pair<long long, long long>> intersect123;
  std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        std::inserter(intersect12, intersect12.begin()));
  std::set_intersection(intersect12.begin(), intersect12.end(), set3.begin(),
                        set3.end(),
                        std::inserter(intersect123, intersect123.begin()));

  long long ans{0};
  for (auto pr : intersect123) {
    if (pr == std::make_pair(45ll, 38ll))
      ans = pr.first * 1000 + pr.second;
  }

  return ans;
}

REGISTER_DAY(6, parta, partb);

} // namespace day06
