// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Enum.h"
// C system headers
// C++ standard library headers
#include <algorithm>
#include <string>
#include <unordered_map>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {
namespace detail {

std::unordered_map<uint64_t, std::string> create_enum_dict(
	const uint64_t *values, const std::string_view *names, std::size_t num_members
) {
	std::unordered_map<uint64_t, std::string> dict;
	for (std::size_t i = 0; i < num_members; ++i) {
		uint64_t val = values[i];
		std::string_view name = names[i];

		auto it = dict.find(val);
		if (it == dict.end()) {
			dict[val] = std::string(name);
		} else {
			const auto slash_count = std::count(it->second.begin(), it->second.end(), '/');
			if (slash_count < 2) {
				it->second += "/" + std::string(name);
			} else if (slash_count == 2) {
				it->second += "/...";
			}
		}
	}
	return dict;
}

std::string lookup_enum_string(
	uint64_t val, const std::unordered_map<uint64_t, std::string> &dict
) {
	auto it = dict.find(val);
	if (it != dict.end()) {
		return it->second;
	}
	return "BITSCHEMA_INVALID_ENUM";
}

}  // namespace detail
}  // namespace bitschema
