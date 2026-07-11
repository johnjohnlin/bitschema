// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/types/Array.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <cstddef>
#include <type_traits>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

template <typename T>
constexpr std::size_t Bits() noexcept {
	using U = std::remove_cvref_t<T>;
	constexpr bitschema::ArrayCategory array_cat = bitschema::GetArrayCategory_v<U>;
	static_assert(
		(array_cat == bitschema::ArrayCategory::eBoundedArray ||
		 array_cat == bitschema::ArrayCategory::eScalar),
		"Cannot query bits of unbounded array or pointer type."
	);

	if constexpr (array_cat == bitschema::ArrayCategory::eBoundedArray) {
		using ArrayTraits = bitschema::GetArrayTraits_t<U>;
		using ScalarType = typename ArrayTraits::scalar_type;
		return ArrayTraits::size * ScalarType::bitschema_traits::num_bits;
	} else if constexpr (array_cat == bitschema::ArrayCategory::eScalar) {
		return U::bitschema_traits::num_bits;
	}
}

template <typename T>
constexpr std::size_t Bits_v = Bits<T>();

}  // namespace bitschema
