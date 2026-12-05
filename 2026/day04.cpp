#include "util.hpp"
#include <sstream>
#include <iostream>
#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace day04 {
	auto parse_input(std::string input) -> std::vector<std::string> {
		std::string line;
		std::istringstream iss{input};
		std::vector<std::string> barcodes;
		while (iss >> line) {
			barcodes.emplace_back(std::move(line));
		}
		return barcodes;
	}

	auto parta(std::string_view input) -> long long {
		auto barcodes = parse_input(std::string(input));
		long long instructions{0};
		for (const auto &barcode : barcodes) {
			for (auto i{1uz}; i <= barcode.size(); i++) {
				auto sample = barcode.substr(0, i);
				bool fail{false};
				for (auto j{i}; j < barcode.size(); j += i) {
					auto test = barcode.substr(j, i);
					for (auto k{0uz}; k < test.size(); k++) {
						if (sample[k] == '?') {
							sample[k] = test[k];
						} else if (test[k] == '?') {
							continue;
						} else if (sample[k] != test[k]) {
							fail = true;
							break;
						}
					}
					if (fail)
						break;
				}
				if (!fail) {
					instructions += i;
					break;
				}
			}
		}
		return instructions;
	}

	auto partb(std::string_view input) -> long long {
		auto barcode = std::string(input);
		std::erase(barcode, '\n');
		long long instructions{0};
		for (auto i{1uz}; i <= barcode.size(); i++) {
			auto sample = barcode.substr(0, i);
			bool fail{false};
			for (auto j{i}; j < barcode.size(); j += i) {
				auto test = barcode.substr(j, i);
				for (auto k{0uz}; k < test.size(); k++) {
					if (sample[k] == '?') {
						sample[k] = test[k];
					} else if (test[k] == '?') {
						continue;
					} else if (sample[k] != test[k]) {
						fail = true;
						break;
					}
				}
				if (fail)
					break;
			}
			if (!fail) {
				instructions += i;
				break;
			}
		}
		return instructions;
	}

	REGISTER_DAY(4, parta, partb);
} // namespace day04
