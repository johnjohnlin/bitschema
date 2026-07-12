// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/common/bs_assertion.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <algorithm>
#include <cstddef>
#include <cstdint>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

namespace detail {

// clang-format off
constexpr size_t num_bits_to_rank(size_t num_bits) noexcept
{
	if (num_bits <= 8) return 0;
	if (num_bits <= 16) return 1;
	if (num_bits <= 32) return 2;
	return 3;
}

template <size_t Rank, bool IsSigned = false> struct get_ranked_type;
template <> struct get_ranked_type<0, false> { using type = uint8_t; };
template <> struct get_ranked_type<1, false> { using type = uint16_t; };
template <> struct get_ranked_type<2, false> { using type = uint32_t; };
template <> struct get_ranked_type<3, false> { using type = uint64_t; };
template <> struct get_ranked_type<0, true> { using type = int8_t; };
template <> struct get_ranked_type<1, true> { using type = int16_t; };
template <> struct get_ranked_type<2, true> { using type = int32_t; };
template <> struct get_ranked_type<3, true> { using type = int64_t; };
// clang-format on

}  // namespace detail

template <size_t num_bits_, bool is_signed_ = false>
class Int {
	static_assert(num_bits_ != 0);

public:
	// Static constexpr members
	static constexpr size_t num_bits = num_bits_;
	static constexpr bool is_signed = is_signed_;
	static constexpr size_t num_words = (num_bits + 63) / 64;
	struct bitschema_traits {
		static constexpr TypeCategory type_category = TypeCategory::eInt;
		static constexpr size_t num_bits = num_bits_;
	};

	// Member function version
	// clang-format off
	constexpr size_t get_num_bits() const noexcept { return num_bits; }
	constexpr bool get_is_signed() const noexcept { return is_signed; }
	constexpr size_t get_num_words() const noexcept { return num_words; }
	// clang-format on

	// Typedefs
	using stype =
		typename detail::get_ranked_type<detail::num_bits_to_rank(num_bits_), false>::type;

	static constexpr stype valid_bits_in_msb =
		stype(-1) >> (num_words * 8 * sizeof(stype) - num_bits);

	static constexpr bool is_big_int = num_bits > 64;
	static constexpr bool is_bigint = is_big_int;

	// Storage (this is the only storage)
	stype v[num_words];

	// Constructors
	// clang-format off
	Int() noexcept : v{} { }
	Int(const Int&) = default;
	Int& operator=(const Int&) = default;
	explicit Int(stype val) noexcept : v{val} { clear_invalid_msb(); }
	// clang-format on

	// Copy
	template <bool other_signed>
	void Assign(const Int<num_bits, other_signed> &rhs) {
		std::copy(std::begin(rhs.v), std::end(rhs.v), std::begin(v));
	}

	void clear_invalid_msb() noexcept { v[num_words - 1] &= valid_bits_in_msb; }

	template <size_t num_bits_sliced>
	auto get_slice(size_t offset) const noexcept {
		BS_DCHECK_LE(offset + num_bits_sliced, num_bits);
		Int<num_bits_sliced, false> result;
		if constexpr (is_bigint) {
			// Not implemented
		} else {
			result.v[0] = v[0] >> offset;
			result.clear_invalid_msb();
		}
		return result;
	}

	void clear_slice(size_t num_bits_to_clear, size_t offset) noexcept {
		if (num_bits_to_clear == 0) {
			return;
		}
		BS_DCHECK_LE(offset + num_bits_to_clear, num_bits);
		if constexpr (is_bigint) {
			// TODO
		} else {
			stype mask = -1;
			mask <<= num_bits_to_clear;
			mask = ~mask;
			mask <<= offset;
			v[0] &= ~mask;
		}
	}

	template <size_t other_bits, bool other_signed>
	void set_slice_cleared(const Int<other_bits, other_signed> &src, size_t offset) noexcept {
		BS_DCHECK_LE(offset + other_bits, num_bits);
		if constexpr (is_bigint) {
			// TODO
		} else {
			v[0] |= (static_cast<stype>(src.v[0]) << offset);
		}
		clear_invalid_msb();
	}

	template <size_t other_bits, bool other_signed>
	void set_slice(const Int<other_bits, other_signed> &src, size_t offset) noexcept {
		clear_slice(other_bits, offset);
		set_slice_cleared(src, offset);
	}

	bool operator==(const Int &) const = default;
};

template <size_t num_bits>
using UInt = Int<num_bits, false>;
template <size_t num_bits>
using SInt = Int<num_bits, true>;
using Logic = Int<1, false>;

}  // namespace bitschema
