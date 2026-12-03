#include "util.hpp"
#include <iostream>
#include <map>
#include <algorithm>
#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace day03 {
	auto parse_input(std::string input) -> std::vector<std::string> {
		std::string line;
		std::istringstream iss{input};
		std::vector<std::string> grid;
		while (iss >> line) {
			grid.emplace_back(std::move(line));
		}
		return grid;
	}

	auto check_square(const std::vector<std::string>& grid, uint64_t i,
			  uint64_t j, uint64_t r, uint64_t c) -> long long {
		if (grid[i][j] != '#')
			return 0ll;
		auto x_rem = r - i;
		auto y_rem = c - j;
		auto rem   = std::min(x_rem, y_rem);
		auto ans   = 0ll;
		for (auto x{1u}; x < rem; x++) {
			if (grid[i+x][j] == '#' &&
			    grid[i][j+x] == '#' &&
			    grid[i+x][j+x] == '#')
				ans++;
		}
		return ans;
	}

	auto check_square_rot(const std::vector<std::string>& grid, long long i,
			  long long j, long long r, long long c) -> long long {
		if (grid[i][j] != '#')
			return 0ll;
		auto x_rem = r - i;
		auto ans   = 0ll;
		auto check = [&i, &j, &r, &c](long long a, long long b) -> bool {
			if (i + a >= 0 && i + a < r && j + b >= 0 && j + b < c)
				return true;
			return false;
		};

		for (auto x{1ll}; x < x_rem; x++) {
			for (auto y{0ll}; y <= j; y++) {
				if (check(y, x) && grid[i + y][j + x] == '#' &&
				    check(x+y, x-y) && grid[i+x+y][j+x-y] == '#'
				    && check(x, -y) && grid[i+x][j-y] == '#')
					ans++;
			}
		}
		return ans;
	}

	auto parta(std::string_view input) -> long long {
		auto grid{parse_input(std::string(input))};
		auto rows = grid.size();
		auto cols = grid.front().size();
		auto answ = 0ll;

		for (auto i{0u}; i < rows - 1; i++) {
			for (auto j{0u}; j < cols - 1; j++) {
				answ += check_square(grid, i, j, rows, cols);
			}
		}

		return answ;
	}

	auto partb(std::string_view input) -> long long {
		auto grid{parse_input(std::string(input))};
		long long rows = grid.size();
		long long cols = grid.front().size();
		auto answ = 0ll;

		for (auto i{0u}; i < rows - 1; i++) {
			for (auto j{0u}; j < cols - 1; j++) {
				answ += check_square_rot(grid, i, j, rows, cols);
			}
		}

		return answ;
	}

	REGISTER_DAY(3, parta, partb);

} // namespace day01
