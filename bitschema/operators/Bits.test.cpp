// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/operators/Bits.h"
#include "bitschema/types/Enum.h"
#include "bitschema/types/Int.h"
// C system headers
// C++ standard library headers
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

namespace {

struct TestBitsEnum {
	enum etype { eX, eY };
	BITSCHEMA_ENUM_BITS(TestBitsEnum, 3)
	BITSCHEMA_ENUM_MEMBERS(eX, eY)
};

}  // namespace

TEST(BitsTest, StaticAssertion) {
	// Test Bits_v for Int types
	static_assert(bs::Bits_v<bs::UInt<8>> == 8, "UInt<8> should have 8 bits");
	static_assert(bs::Bits_v<bs::SInt<12>> == 12, "SInt<12> should have 12 bits");
	static_assert(bs::Bits_v<bs::Logic> == 1, "Logic should have 1 bit");

	// BoundedArray -> return total elements * element bits
	static_assert(
		bs::Bits_v<bs::UInt<8>[4]> == 32, "Bounded array should return total bits (8 * 4)"
	);
	static_assert(
		bs::Bits_v<bs::UInt<4>[3][2]> == 24,
		"Multi-dimensional array should return total bits (4 * 3 * 2)"
	);

	// Test Bits_v for Enum types
	static_assert(bs::Bits_v<TestBitsEnum> == 3, "TestBitsEnum should have 3 bits");
	static_assert(
		bs::Bits_v<TestBitsEnum[5]> == 15, "Array of TestBitsEnum should return total bits (3 * 5)"
	);
}
