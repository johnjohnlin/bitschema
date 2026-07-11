// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/operators/Concat.h"
#include "bitschema/types/Int.h"
// C system headers
// C++ standard library headers
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

TEST(ConcatTest, CompileTimeTypeAndWidth) {
	bs::UInt<4> a(10);
	bs::SInt<3> b(-2);
	bs::UInt<5> c(17);

	// Test compile-time return type
	auto res = bs::Concat(a, b, c);
	static_assert(
		std::is_same_v<decltype(res), bs::UInt<12>>, "Concat return type should be UInt<12>"
	);
	static_assert(decltype(res)::num_bits == 12, "Concat return width should be 12");
}

TEST(ConcatTest, ConcatNormal) {
	// 4-bit a = 0b1010 (10)
	bs::UInt<4> a(10);
	// 2-bit b = 0b01 (1)
	bs::UInt<2> b(1);
	// 3-bit c = 0b111 (7)
	bs::UInt<3> c(7);

	// Concat(a, b, c) -> 0b1010_01_111 = 335
	auto res = bs::Concat(a, b, c);
	EXPECT_EQ(res.v[0], 335);

	// Concat(c, b, a) -> 0b111_01_1010 = 474
	auto res2 = bs::Concat(c, b, a);
	EXPECT_EQ(res2.v[0], 474);
}

TEST(ConcatTest, ConcatSignedInputs) {
	// Signed 4-bit a = -5 (binary: 0b1011 = 11)
	bs::SInt<4> a(-5);
	// Unsigned 4-bit b = 10 (binary: 0b1010 = 10)
	bs::UInt<4> b(10);

	// Concat(a, b) -> 0b1011_1010 = 186
	auto res = bs::Concat(a, b);
	EXPECT_EQ(res.v[0], 186);
}

TEST(ConcatTest, UnconcatNormal) {
	// Source value: 0b1010_01_111 = 335
	bs::UInt<9> src(335);

	bs::UInt<4> a;
	bs::UInt<2> b;
	bs::UInt<3> c;

	bs::Unconcat(src, a, b, c);

	EXPECT_EQ(a.v[0], 10);  // 0b1010
	EXPECT_EQ(b.v[0], 1);   // 0b01
	EXPECT_EQ(c.v[0], 7);   // 0b111
}

TEST(ConcatTest, UnconcatSignedDestinations) {
	// Source value: 0b1011_1010 = 186
	bs::UInt<8> src(186);

	bs::SInt<4> a;
	bs::UInt<4> b;

	bs::Unconcat(src, a, b);

	// a gets 0b1011 which is -5 as a signed 4-bit int (stored as 11)
	EXPECT_EQ(a.v[0], 11);
	// b gets 0b1010 which is 10
	EXPECT_EQ(b.v[0], 10);
}
