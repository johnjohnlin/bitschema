// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/operators/Bits.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <cstddef>
#include <string_view>
#include <type_traits>
// Other libraries' .h files.
#include <boost/preprocessor.hpp>
// Your project's .h files.

// clang-format off
// Helper macro implementations using Boost PP
#define _BS_MEMBER_IDX(r, data, i, elem) elem = i,
#define _BS_MEMBER_NAME(r, data, i, elem) std::string_view(BOOST_PP_STRINGIZE(elem)),
#define _BS_MEMBER_BITS(r, data, elem) +::bitschema::Bits_v<decltype(elem)>

// Shared metadata helper macro that will be used for Struct, Enum, and Union later
#define BITSCHEMA_INJECT_COMMON_METADATA(...) \
	static constexpr std::size_t num_members = BOOST_PP_VARIADIC_SIZE(__VA_ARGS__); \
	struct idx_of { \
		enum : std::size_t { \
			BOOST_PP_SEQ_FOR_EACH_I(_BS_MEMBER_IDX, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
		}; \
	}; \
	static constexpr std::string_view names[num_members] = { \
		BOOST_PP_SEQ_FOR_EACH_I(_BS_MEMBER_NAME, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
	};

// Struct getter helper macros
#define _bitschema_getTER_IMPL(r, data, i, elem) \
	constexpr auto &bitschema_get(std::integral_constant<std::size_t, i>) noexcept { \
		return elem; \
	} \
	constexpr const auto &bitschema_get(std::integral_constant<std::size_t, i>) const noexcept { \
		return elem; \
	}

#define BITSCHEMA_STRUCT_MEMBERS(...) \
	BOOST_PP_SEQ_FOR_EACH_I(_bitschema_getTER_IMPL, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
	template <std::size_t I> \
	constexpr decltype(auto) bitschema_get() noexcept { \
		return bitschema_get(std::integral_constant<std::size_t, I>{}); \
	} \
	template <std::size_t I> \
	constexpr decltype(auto) bitschema_get() const noexcept { \
		return bitschema_get(std::integral_constant<std::size_t, I>{}); \
	} \
	struct bitschema_traits { \
		static constexpr ::bitschema::TypeCategory type_category = \
			::bitschema::TypeCategory::eStruct; \
		BITSCHEMA_INJECT_COMMON_METADATA(__VA_ARGS__) \
		static constexpr std::size_t num_bits = \
			0 BOOST_PP_SEQ_FOR_EACH(_BS_MEMBER_BITS, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)); \
	};
// clang-format on
