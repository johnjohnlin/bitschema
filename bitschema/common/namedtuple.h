// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: MIT
#pragma once
// direct include
// C system headers
// C++ standard library headers
#include <string_view>
#include <type_traits>
// Other libraries' .h files.
#include <boost/preprocessor.hpp>
// Your project's .h files.

// clang-format off
//////////////////////////////////////////////
// Internal Helper Macros
//////////////////////////////////////////////
#define _NT_GETTER_IMPL(r, data, i, elem) \
	constexpr auto &nt_get(std::integral_constant<unsigned, i>) { \
		return elem; \
	} \
	constexpr const auto &nt_get(std::integral_constant<unsigned, i>) const { \
		return elem; \
	}

#define _NT_NAME_IMPL(r, data, i, elem) std::string_view(BOOST_PP_STRINGIZE(elem)),

//////////////////////////////////////////////
// Public API Macros
//////////////////////////////////////////////
#define NT_INJECT_NUM_MEMBERS(N) \
	static constexpr unsigned num_members = N; \

#define NT_INJECT_GETTERS(...) \
	BOOST_PP_SEQ_FOR_EACH_I(_NT_GETTER_IMPL, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
	template <unsigned i> \
	constexpr auto &nt_get() { \
		return nt_get(std::integral_constant<unsigned, i>{}); \
	} \
	template <unsigned i> \
	constexpr const auto &nt_get() const { \
		return nt_get(std::integral_constant<unsigned, i>{}); \
	}

#define NT_INJECT_NAMES(...) \
	static constexpr std::string_view names[num_members] = { \
		BOOST_PP_SEQ_FOR_EACH_I(_NT_NAME_IMPL, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
	};

#define NT_INJECT_NAMETUPLE(...) \
	NT_INJECT_GETTERS(__VA_ARGS__) \
	struct namedtuple_traits { \
		NT_INJECT_NUM_MEMBERS(BOOST_PP_VARIADIC_SIZE(__VA_ARGS__)) \
		NT_INJECT_NAMES(__VA_ARGS__) \
	};

// clang-format on
