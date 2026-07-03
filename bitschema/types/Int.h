// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: MIT
#pragma once
// direct include
// C system headers
// C++ standard library headers
#include <cstddef>
#include <cstdint>
#include <type_traits>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

template <std::size_t num_bits_, bool is_signed_ = false>
class Int {
public:
	// Static constexpr Members
	static constexpr std::size_t num_bits = num_bits_;
	static constexpr bool is_signed = is_signed_;
	static constexpr std::size_t num_words = (num_bits + 63) / 64;

	// Typedefs
	using stype = std::conditional_t<
		(num_bits <= 8), uint8_t,
		std::conditional_t<
			(num_bits <= 16), uint16_t,
			std::conditional_t<
				(num_bits <= 32), uint32_t,
				uint64_t
			>
		>
	>;

	// Unstable Static constexpr Members
	static constexpr stype valid_bits_in_msb = []() {
		constexpr std::size_t word_bits = sizeof(stype) * 8;
		constexpr std::size_t rem = num_bits % word_bits;
		if (rem == 0) {
			return static_cast<stype>(~stype(0));
		} else {
			return static_cast<stype>((stype(1) << rem) - 1);
		}
	}();

	// Storage
	stype v[num_words];

	// Constructors
	constexpr Int() noexcept : v{} {}

	template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
	constexpr explicit Int(T val) noexcept : v{} {
		v[0] = static_cast<stype>(val);
		if constexpr (std::is_signed_v<T>) {
			if constexpr (num_words > 1) {
				if constexpr (is_signed) {
					if (val < 0) {
						for (std::size_t i = 1; i < num_words; ++i) {
							v[i] = ~uint64_t(0);
						}
					}
				}
			}
		}
		clear_invalid_msb();
	}

	// Getter functions
	constexpr std::size_t get_num_bits() const noexcept { return num_bits; }
	constexpr bool get_is_signed() const noexcept { return is_signed; }
	constexpr std::size_t get_num_words() const noexcept { return num_words; }

	// Member functions
	constexpr void clear_invalid_msb() noexcept {
		v[num_words - 1] &= valid_bits_in_msb;
	}

	// Bit-level member functions
	template <std::size_t MSB, std::size_t LSB>
	constexpr Int<MSB - LSB + 1, false> slice() const noexcept {
		static_assert(MSB >= LSB, "MSB must be >= LSB");
		static_assert(MSB < num_bits, "MSB out of bounds");
		
		Int<MSB - LSB + 1, false> result;
		constexpr std::size_t result_bits = MSB - LSB + 1;
		
		for (std::size_t i = 0; i < result_bits; ++i) {
			std::size_t src_bit_idx = LSB + i;
			std::size_t src_word = src_bit_idx / (sizeof(stype) * 8);
			std::size_t src_bit = src_bit_idx % (sizeof(stype) * 8);
			
			std::size_t dst_word = i / (sizeof(typename Int<result_bits, false>::stype) * 8);
			std::size_t dst_bit = i % (sizeof(typename Int<result_bits, false>::stype) * 8);
			
			if ((v[src_word] >> src_bit) & 1) {
				result.v[dst_word] |= (typename Int<result_bits, false>::stype(1) << dst_bit);
			}
		}
		return result;
	}

	template <std::size_t other_bits, bool other_signed>
	constexpr Int<num_bits + other_bits, false> concat(const Int<other_bits, other_signed>& other) const noexcept {
		Int<num_bits + other_bits, false> result;
		using RType = Int<num_bits + other_bits, false>;
		
		// Copy other to lower bits (LSB)
		for (std::size_t i = 0; i < other_bits; ++i) {
			std::size_t src_word = i / (sizeof(typename Int<other_bits, other_signed>::stype) * 8);
			std::size_t src_bit = i % (sizeof(typename Int<other_bits, other_signed>::stype) * 8);
			
			std::size_t dst_word = i / (sizeof(typename RType::stype) * 8);
			std::size_t dst_bit = i % (sizeof(typename RType::stype) * 8);
			
			if ((other.v[src_word] >> src_bit) & 1) {
				result.v[dst_word] |= (typename RType::stype(1) << dst_bit);
			}
		}
		
		// Copy this to upper bits (MSB)
		for (std::size_t i = 0; i < num_bits; ++i) {
			std::size_t src_word = i / (sizeof(stype) * 8);
			std::size_t src_bit = i % (sizeof(stype) * 8);
			
			std::size_t dst_bit_idx = other_bits + i;
			std::size_t dst_word = dst_bit_idx / (sizeof(typename RType::stype) * 8);
			std::size_t dst_bit = dst_bit_idx % (sizeof(typename RType::stype) * 8);
			
			if ((v[src_word] >> src_bit) & 1) {
				result.v[dst_word] |= (typename RType::stype(1) << dst_bit);
			}
		}
		
		return result;
	}

	template <std::size_t num_bits_sliced>
	constexpr Int<num_bits_sliced, false> get_slice(std::size_t offset) const noexcept {
		Int<num_bits_sliced, false> result;
		using RType = Int<num_bits_sliced, false>;
		
		for (std::size_t i = 0; i < num_bits_sliced; ++i) {
			std::size_t src_bit_idx = offset + i;
			if (src_bit_idx >= num_bits) break;
			
			std::size_t src_word = src_bit_idx / (sizeof(stype) * 8);
			std::size_t src_bit = src_bit_idx % (sizeof(stype) * 8);
			
			std::size_t dst_word = i / (sizeof(typename RType::stype) * 8);
			std::size_t dst_bit = i % (sizeof(typename RType::stype) * 8);
			
			if ((v[src_word] >> src_bit) & 1) {
				result.v[dst_word] |= (typename RType::stype(1) << dst_bit);
			}
		}
		return result;
	}

	template <std::size_t other_bits, bool other_signed>
	constexpr void set_slice(const Int<other_bits, other_signed>& src, std::size_t offset) noexcept {
		for (std::size_t i = 0; i < other_bits; ++i) {
			std::size_t dst_bit_idx = offset + i;
			if (dst_bit_idx >= num_bits) break;
			
			std::size_t src_word = i / (sizeof(typename Int<other_bits, other_signed>::stype) * 8);
			std::size_t src_bit = i % (sizeof(typename Int<other_bits, other_signed>::stype) * 8);
			
			std::size_t dst_word = dst_bit_idx / (sizeof(stype) * 8);
			std::size_t dst_bit = dst_bit_idx % (sizeof(stype) * 8);
			
			v[dst_word] &= ~(stype(1) << dst_bit);
			if ((src.v[src_word] >> src_bit) & 1) {
				v[dst_word] |= (stype(1) << dst_bit);
			}
		}
		clear_invalid_msb();
	}
};

template <std::size_t num_bits_>
using UInt = Int<num_bits_, false>;

template <std::size_t num_bits_>
using SInt = Int<num_bits_, true>;

using Logic = Int<1, false>;

}  // namespace bitschema
