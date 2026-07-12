// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/types/Int.h"
#include "bitschema/types/Struct.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
// Other libraries' .h files.
#include <boost/preprocessor.hpp>
// Your project's .h files.

namespace bitschema {
namespace detail {

std::unordered_map<uint64_t, std::string> create_enum_dict(
	const uint64_t *values, const std::string_view *names, std::size_t num_members
);

std::string lookup_enum_string(uint64_t val, const std::unordered_map<uint64_t, std::string> &dict);

}  // namespace detail
}  // namespace bitschema

// clang-format off
#define _BS_ENUM_VAL(r, data, elem) static_cast<std::uint64_t>(etype::elem),

#define BITSCHEMA_ENUM_TYPE(E, ...) \
	using itype = __VA_ARGS__; \
	itype v; \
	E() noexcept = default; \
	E(etype rhs) noexcept : v(static_cast<typename itype::stype>(rhs)) {} \
	explicit E(itype rhs) noexcept : v(rhs) {} \
	E& operator=(etype rhs) noexcept { \
		v = itype(static_cast<typename itype::stype>(rhs)); \
		return *this; \
	} \
	E& operator=(itype rhs) noexcept { \
		v = rhs; \
		return *this; \
	} \
	bool operator==(const E& rhs) const noexcept { \
		return v == rhs.v; \
	} \
	bool operator!=(const E& rhs) const noexcept { \
		return !(*this == rhs); \
	} \
	bool operator==(etype rhs) const noexcept { \
		return v.v[0] == static_cast<typename itype::stype>(rhs); \
	} \
	bool operator!=(etype rhs) const noexcept { \
		return !(*this == rhs); \
	} \
	bool operator==(itype rhs) const noexcept { \
		return v == rhs; \
	} \
	bool operator!=(itype rhs) const noexcept { \
		return !(*this == rhs); \
	}

#define BITSCHEMA_ENUM_BITS(E, N) \
	BITSCHEMA_ENUM_TYPE(E, ::bitschema::UInt<N>)

#define BITSCHEMA_ENUM_MEMBERS(...) \
	static const std::unordered_map<std::uint64_t, std::string>& bitschema_get_enum_dict() { \
		static const auto d = ::bitschema::detail::create_enum_dict( \
			bitschema_traits::enum_values, \
			bitschema_traits::names, \
			bitschema_traits::num_members \
		); \
		return d; \
	} \
	std::string to_string() const noexcept { \
		return ::bitschema::detail::lookup_enum_string(v.v[0], bitschema_get_enum_dict()); \
	} \
	struct bitschema_traits { \
		static constexpr ::bitschema::TypeCategory type_category = \
			::bitschema::TypeCategory::eEnum; \
		BITSCHEMA_INJECT_COMMON_METADATA(__VA_ARGS__) \
		static constexpr std::size_t num_bits = itype::num_bits; \
		static constexpr std::uint64_t enum_values[num_members] = { \
			BOOST_PP_SEQ_FOR_EACH(_BS_ENUM_VAL, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
		}; \
	};
// clang-format on
