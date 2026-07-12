// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Array.h"
// C system headers
// C++ standard library headers
#include <type_traits>
#include <utility>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

TEST(Array, StaticAssertion) {
	// 1D array
	using Array1D = int[5];
	using Traits1D = bs::GetArrayTraits_t<Array1D>;
	static_assert(std::is_same_v<typename Traits1D::scalar_type, int>);
	static_assert(std::is_same_v<typename Traits1D::shape, std::integer_sequence<std::size_t, 5>>);
	static_assert(Traits1D::size == 5);

	// Multi-dimensional array
	using Array3D = double[4][3][2];
	using Traits3D = bs::GetArrayTraits_t<Array3D>;
	static_assert(std::is_same_v<typename Traits3D::scalar_type, double>);
	static_assert(
		std::is_same_v<typename Traits3D::shape, std::integer_sequence<std::size_t, 4, 3, 2>>
	);
	static_assert(Traits3D::size == 24);

	// Scalar type (non-array)
	using Scalar = float;
	using TraitsScalar = bs::GetArrayTraits_t<Scalar>;
	static_assert(std::is_same_v<typename TraitsScalar::scalar_type, float>);
	static_assert(std::is_same_v<typename TraitsScalar::shape, std::integer_sequence<std::size_t>>);
	static_assert(TraitsScalar::size == 1);
}
