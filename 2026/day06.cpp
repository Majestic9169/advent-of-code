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

auto bfs_path_visited(std::unordered_map<long long, std::set<long long>> &adj,
                      std::unordered_map<long long, bool> &seen,
                      long long start, long long end)
    -> std::vector<long long> {
  std::unordered_map<long long, long long> visited, parent;
  seen[start] = true;
  parent[start] = -1;
  visited[start] = 1;
  std::queue<long long> q;
  q.push(start);
  while (!q.empty()) {
    auto u = q.front();
    q.pop();

    if (u == end)
      break;

    for (auto v : adj[u]) {
      if (seen.count(v) || visited.count(v))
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

auto partb(std::string_view input) -> long long {
  auto adj{parse_input(input)};

  std::vector<long long> corners{};
  for (auto [node, adjlist] : adj) {
    if (adjlist.size() == 2) {
      corners.emplace_back(node);
    }
  }
  assert(corners.size() == 4);

  std::vector<long long> path;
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

  path = paths[0];
  auto c1 = path.front();
  auto c2 = path.back();
  std::unordered_map<long long, bool> seen;
  std::vector<std::vector<long long>> grid{path};
  for (auto i{0uz}; i < path.size() - 1; i++) {
    seen[path[i]] = true;
    seen[path[i + 1]] = true;
    for (auto c : adj[path[i]]) {
      adj[c].erase(path[i]);
    }
    for (auto c : adj[path[i + 1]]) {
      adj[c].erase(path[i + 1]);
    }
    adj[path[i]].erase(path[i + 1]);
    adj[path[i + 1]].erase(path[i]);
    if (i == 0) {
      c1 = *adj[c1].begin();
    }
    if (i + 1 == (path.size() - 1)) {
      c2 = *adj[c2].begin();
    }
    adj.erase(path[i]);
    adj.erase(path[i + 1]);
  }
  long long rows = path.size();
  rows--;
  while (rows--) {
    path = bfs_path_visited(adj, seen, c1, c2);
    grid.push_back(path);
    for (auto i{0uz}; i < path.size() - 1; i++) {
      seen[path[i]] = true;
      seen[path[i + 1]] = true;
      for (auto c : adj[path[i]]) {
        adj[c].erase(path[i]);
      }
      for (auto c : adj[path[i + 1]]) {
        adj[c].erase(path[i + 1]);
      }
      adj[path[i]].erase(path[i + 1]);
      adj[path[i + 1]].erase(path[i]);
      if (i == 0) {
        c1 = *adj[c1].begin();
      }
      if (i + 1 == (path.size() - 1)) {
        c2 = *adj[c2].begin();
      }
      adj.erase(path[i]);
      adj.erase(path[i + 1]);
    }
  }

  /*
   * now that we have our grid
   */
  auto target = 7;
  std::pair<long long, long long> point1, point2, point3, pointTarget;
  for (auto i{0uz}; i < grid.size(); i++) {
    for (auto j{0uz}; j < grid[0].size(); j++) {
      if (grid[i][j] == 1) {
        point1 = {i, j};
      } else if (grid[i][j] == 2) {
        point2 = {i, j};
      } else if (grid[i][j] == 3) {
        point3 = {i, j};
      } else if (grid[i][j] == target) {
        pointTarget = {i, j};
      }
    }
  }

  auto print_pair = [](std::pair<long long, long long> x) {
    std::cout << "(" << x.first << "," << x.second << ")\n";
  };
  print_pair(point1);
  print_pair(point2);
  print_pair(point3);
  print_pair(pointTarget);

  return 0ll;
}

REGISTER_DAY(6, parta, partb);

} // namespace day06
