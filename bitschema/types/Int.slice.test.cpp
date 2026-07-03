// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: MIT
// direct include
#include "bitschema/types/Int.h"
// C system headers
// C++ standard library headers
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

TEST(IntSlice, SliceNormal) {
	// A 8-bit integer with value 0b11010010 (210 in decimal)
	bs::Int<8, false> val(0b11010010);

	// Slice bits [5:2] (indices 5, 4, 3, 2).
	// Value of 0b11010010 at bits [5:2] is 0b0100 (4 in decimal).
	auto result = val.slice<5, 2>();

	// Verify the result type is Int<4, false>
	bool is_correct_type = std::is_same<decltype(result), bs::Int<4, false>>::value;
	EXPECT_TRUE(is_correct_type);
	EXPECT_EQ(result.v[0], 4);
}

TEST(IntSlice, SliceBigCrossingBoundary) {
	// 128-bit big integer:
	// v[0] = 0x0123456789ABCDEFULL (bits 0 to 63)
	// v[1] = 0x00000000000000FFULL (bits 64 to 127)
	bs::Int<128, false> val_big;
	val_big.v[0] = 0x0123456789ABCDEFULL;
	val_big.v[1] = 0x00000000000000FFULL;

	// Slice bits [71:60] (indices 71 down to 60).
	// Word 0 bits 63:60 are 0x0 (from the top nibble of 0x0123456789ABCDEFULL, which is 0).
	// Word 1 bits 71:64 are 0xFF (from the bottom byte of v[1], which is 0xFF).
	// Sliced value: (0xFF << 4) | 0x0 = 0xFF0 (4080 in decimal).
	auto result = val_big.slice<71, 60>();

	bool is_correct_type = std::is_same<decltype(result), bs::Int<12, false>>::value;
	EXPECT_TRUE(is_correct_type);
	EXPECT_EQ(result.v[0], 0xFF0);
}

TEST(IntSlice, ConcatNormal) {
	// A = 4-bit unsigned: 0b1010 (10)
	bs::Int<4, false> val_a(10);
	// B = 3-bit unsigned: 0b101 (5)
	bs::Int<3, false> val_b(5);

	// Concatenate: A.concat(B) -> A is MSB, B is LSB -> 0b1010101 (85 in decimal)
	auto result = val_a.concat(val_b);

	bool is_correct_type = std::is_same<decltype(result), bs::Int<7, false>>::value;
	EXPECT_TRUE(is_correct_type);
	EXPECT_EQ(result.v[0], 85);
}

TEST(IntSlice, ConcatBig) {
	// Concatenating such that the result is a big integer (width > 64)
	// A = 48-bit unsigned: 0xBA0000ADF00DULL
	bs::Int<48, false> val_a(0xBA0000ADF00DULL);
	// B = 24-bit unsigned: 0xCAFEULL
	bs::Int<24, false> val_b(0xCAFEULL);

	// Result width = 48 + 24 = 72 bits (big integer)
	// A is in MSB (bits 71:24), B is in LSB (bits 23:0)
	// Expected result:
	// Word 0 (bits 63:0) = (A << 24) | B = (0xBA0000ADF00DULL << 24) | 0xCAFEULL = 0xADF00D00CAFEULL
	// Word 1 (bits 71:64) = A >> 40 = 0xBAULL
	auto result = val_a.concat(val_b);

	bool is_correct_type = std::is_same<decltype(result), bs::Int<72, false>>::value;
	EXPECT_TRUE(is_correct_type);
	EXPECT_EQ(result.v[0], 0x00ADF00D00CAFEULL);
	EXPECT_EQ(result.v[1], 0xBAULL);
}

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

TEST(IntSlice, GetSliceBigCrossingBoundary) {
	bs::Int<128, false> val_big;
	val_big.v[0] = 0x0123456789ABCDEFULL;
	val_big.v[1] = 0x00000000000000FFULL;

	// Get 12 bits starting at offset 60 (bits 71:60)
	auto result = val_big.get_slice<12>(60);

	bool is_correct_type = std::is_same<decltype(result), bs::UInt<12>>::value;
	EXPECT_TRUE(is_correct_type);
	EXPECT_EQ(result.v[0], 0xFF0);
}

TEST(IntSlice, SetSliceBigCrossingBoundary) {
	bs::Int<128, false> val_big;
	val_big.v[0] = 0ULL;
	val_big.v[1] = 0ULL;

	// Source: 12-bit unsigned 0xFF0
	bs::UInt<12> src(0xFF0);

	// Set 12 bits starting at offset 60 (bits 71:60)
	val_big.set_slice(src, 60);

	EXPECT_EQ(val_big.v[0], 0x0000000000000000ULL);
	EXPECT_EQ(val_big.v[1], 0x00000000000000FFULL);
}
