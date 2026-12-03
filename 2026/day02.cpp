#include "util.hpp"
#include <string_view>
#include <vector>
#include <unordered_map>

namespace day02 {
	std::unordered_map<char, long long> ORDER = {
		{'r', 1},
		{'o', 2},
		{'y', 3},
		{'g', 4},
		{'b', 5},
		{'v', 6},
	};

	auto parta(std::string_view input) -> long long {
		char curr = 'r';
		long long distance{0};
		auto view = input.substr(0, input.size() - 1);
		for (const auto c: view) {
			long long travel = ORDER[c] - ORDER[curr];
			if (travel <= 0)
				travel += 6;
			distance += travel;
			curr = c;
		}
		return distance;
	}

	auto partb(std::string_view input) -> long long {
		std::vector<long long> f(ORDER.size(), 0);
		auto view = input.substr(0, input.size() - 1);
		for (auto c: view) {
			f[ORDER[c] - 1]++;
		}
		char curr = 'r';
		long long distance{0};
		std::string remaining = "rvbgyo";

		auto dist = [](char a, char b) -> long long {
			long long travel = ORDER[b] - ORDER[a];
			if (travel <= 0LL)
				travel += 6;
			return travel;
		};

		for (const auto c: remaining) {
			if (f[ORDER[c] - 1]) {
				distance += (f[ORDER[c]-1]-1)*6 + dist(curr, c);
				curr = c;
			}
		}
		return distance;
	}

	REGISTER_DAY(2, parta, partb);

} // namespace day02
