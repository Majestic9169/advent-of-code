#include "util.hpp"
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <vector>
#include <z3++.h>
#include <z3_api.h>

namespace day07 {
enum class instruction_t { AT, FROM, BETWEEN };
struct PointData {
  std::string_view name;
  int x{0};
  int y{0};
  instruction_t ins{instruction_t::AT};
  std::pair<std::string, std::string> between{};
  std::string from{};
};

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

auto print(const std::vector<std::string_view> &x) {
  for (auto t : x) {
    std::cout << t << "<>";
  }
  std::cout << std::endl;
}

auto get_coordinates(std::string_view pair) -> std::pair<int, int> {
  auto numbers = split(pair, ',');
  return {std::atoi(numbers[0].data()), std::atoi(numbers[1].data())};
}

auto parse_input(std::string_view input)
    -> std::map<std::string_view, PointData> {
  std::map<std::string_view, PointData> points;
  auto lines = split(input, '\n');
  for (auto line : lines) {
    auto tokens = split(line, ' ');
    PointData pd{
        .name = tokens.front(),
    };
    if (tokens[2] == "at") {
      auto [x, y] = get_coordinates(tokens[3]);
      pd.x = x;
      pd.y = y;
      pd.ins = instruction_t::AT;
    }
    if (tokens[2] == "between") {
      pd.between = {std::string(tokens[3]), std::string(tokens[5])};
      pd.ins = instruction_t::BETWEEN;
    }
    if (tokens[3] == "from") {
      auto [x, y] = get_coordinates(tokens[2]);
      pd.x = x;
      pd.y = y;
      pd.from = std::string(tokens[4]);
      pd.ins = instruction_t::FROM;
    }
    points.try_emplace(tokens[0], pd);
  }
  return points;
}

auto parse_input_vector(std::string_view input) -> std::vector<PointData> {
  std::vector<PointData> instructions;
  auto lines = split(input, '\n');
  for (auto line : lines) {
    auto tokens = split(line, ' ');
    PointData pd{
        .name = tokens.front(),
    };
    if (tokens[2] == "at") {
      auto [x, y] = get_coordinates(tokens[3]);
      pd.x = x;
      pd.y = y;
      pd.ins = instruction_t::AT;
    }
    if (tokens[2] == "between") {
      pd.between = {std::string(tokens[3]), std::string(tokens[5])};
      pd.ins = instruction_t::BETWEEN;
    }
    if (tokens[3] == "from") {
      auto [x, y] = get_coordinates(tokens[2]);
      pd.x = x;
      pd.y = y;
      pd.from = std::string(tokens[4]);
      pd.ins = instruction_t::FROM;
    }
    instructions.emplace_back(std::move(pd));
  }
  return instructions;
}

auto get_point(std::map<std::string_view, PointData> &points,
               const std::string_view name) -> PointData {
  auto it = points.find(name);
  if (it == points.end()) {
    return PointData{.name = "ERROR"};
  }
  auto &pd = it->second;

  if (pd.ins == instruction_t::AT) {
    return pd;
  }

  if (pd.ins == instruction_t::FROM) {
    auto from_pd = get_point(points, pd.from);
    pd.x = pd.x + from_pd.x;
    pd.y = pd.y + from_pd.y;
    pd.ins = instruction_t::AT;
    points.insert_or_assign(name, pd);
    return pd;
  }

  if (pd.ins == instruction_t::BETWEEN) {
    auto pd1 = get_point(points, pd.between.first);
    auto pd2 = get_point(points, pd.between.second);
    pd.x = (pd1.x + pd2.x) / 2;
    pd.y = (pd1.y + pd2.y) / 2;
    pd.ins = instruction_t::AT;
    points.insert_or_assign(name, pd);
    return pd;
  }

  return PointData{.name = "ERROR"};
}

auto get_name(std::string_view name, bool x = true) -> std::string {
  if (x) {
    return std::string(name) + "_x";
  }
  return std::string(name) + "_y";
}

auto parta(std::string_view input) -> std::pair<long long, long long> {
  auto points{parse_input(input)};
  auto shovel_pd = get_point(points, "SHOVEL");
  return {shovel_pd.x, shovel_pd.y};
}

auto partb(std::string_view input) -> std::pair<long long, long long> {
  auto points{parse_input_vector(input)};

  z3::context ctx;
  z3::solver solve(ctx);

  // register terms
  std::map<std::string, z3::expr> exprs;
  auto register_point = [&ctx, &exprs](const std::string_view name) {
    auto x_name = get_name(name, true);
    auto y_name = get_name(name, false);
    exprs.emplace(x_name, ctx.real_const(x_name.c_str()));
    exprs.emplace(y_name, ctx.real_const(y_name.c_str()));
  };

  for (auto &pd : points) {
    register_point(pd.name);

    if (pd.ins == instruction_t::FROM) {
      register_point(pd.from);
    }

    if (pd.ins == instruction_t::BETWEEN) {
      register_point(pd.between.first);
      register_point(pd.between.second);
    }
  }

  // add constraints
  for (auto &pd : points) {
    auto x_name = get_name(pd.name, true);
    auto y_name = get_name(pd.name, false);
    if (pd.ins == instruction_t::AT) {
      solve.add(exprs.at(y_name) == ctx.real_val(pd.y));
      solve.add(exprs.at(x_name) == ctx.real_val(pd.x));
    }

    if (pd.ins == instruction_t::FROM) {
      auto from_x = get_name(pd.from, true);
      auto from_y = get_name(pd.from, false);
      solve.add(exprs.at(x_name) == pd.x + exprs.at(from_x));
      solve.add(exprs.at(y_name) == pd.y + exprs.at(from_y));
    }

    if (pd.ins == instruction_t::BETWEEN) {
      auto a_x = get_name(pd.between.first, true);
      auto a_y = get_name(pd.between.first, false);
      auto b_x = get_name(pd.between.second, true);
      auto b_y = get_name(pd.between.second, false);
      solve.add(exprs.at(x_name) * 2 == (exprs.at(a_x) + exprs.at(b_x)));
      solve.add(exprs.at(y_name) * 2 == (exprs.at(a_y) + exprs.at(b_y)));
    }
  }

  solve.check();
  auto m = solve.get_model();

  int64_t xx;
  int64_t xy;
  Z3_get_numeral_int64(ctx, m.eval(exprs.at("X_x")), &xx);
  Z3_get_numeral_int64(ctx, m.eval(exprs.at("X_y")), &xy);

  return {xx, xy};
}

REGISTER_DAY(7, parta, partb);
} // namespace day07
