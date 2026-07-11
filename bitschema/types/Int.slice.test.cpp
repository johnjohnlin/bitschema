// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Int.h"
// C system headers
// C++ standard library headers
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

TEST(IntSlice, SetSliceNormal) {
	// Start with all 0s: 0b00000000
	bs::Int<8, false> val(0);
	// Source: 0b1011 (11)
	bs::Int<4, false> src(11);

	// Set slice at offset 2: bits [5:2] set to src
	val.set_slice(src, 2);
	// Expected: 0b00101100 (44 in decimal)
	EXPECT_EQ(val.v[0], 44);
}

TEST(IntSlice, GetSliceNormal) {
	// Value: 0b11010010 (210 in decimal)
	bs::Int<8, false> val(0b11010010);

	// Get 4 bits starting at offset 2 (bits [5:2])
	auto result = val.get_slice<4>(2);

	// Verify the type is UInt<4> (which is Int<4, false>)
	bool is_correct_type = std::is_same<decltype(result), bs::UInt<4>>::value;
	EXPECT_TRUE(is_correct_type);
	EXPECT_EQ(result.v[0], 4);
}
