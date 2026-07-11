// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Int.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <cstdint>
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

TEST(IntCtor, StaticAssert) {
	// clang-format off
	static_assert(bs::GetTypeCategory_v<bs::Logic> == bs::TypeCategory::eInt);
	static_assert(bs::GetArrayCategory_v<bs::Logic> == bs::ArrayCategory::eScalar);

	// No storage waste
	static_assert(sizeof(bs::Int<7, false>) == 1);
	static_assert(sizeof(bs::Int<8, false>) == 1);
	static_assert(sizeof(bs::Int<9, false>) == 2);
	static_assert(sizeof(bs::Int<20, false>) == 4);
	static_assert(sizeof(bs::Int<32, false>) == 4);
	static_assert(sizeof(bs::Int<33, false>) == 8);
	static_assert(sizeof(bs::Int<70, false>) == 16);
	static_assert(sizeof(bs::Int<150, false>) == 24);

	// public static constexpr properties
	static_assert(bs::Int<8, false>::num_bits == 8, "bs::Int<8, false>::num_bits mismatch");
	static_assert(bs::Int<8, false>::is_signed == false, "bs::Int<8, false>::is_signed mismatch");
	static_assert(bs::Int<8, false>::num_words == 1, "bs::Int<8, false>::num_words mismatch");

	static_assert(bs::Int<128, true>::num_bits == 128, "bs::Int<128, true>::num_bits mismatch");
	static_assert(bs::Int<128, true>::is_signed == true, "bs::Int<128, true>::is_signed mismatch");
	static_assert(bs::Int<128, true>::num_words == 2, "bs::Int<128, true>::num_words mismatch");

	static_assert(bs::Int<8, false>::is_bigint == false, "bs::Int<8, false>::is_bigint mismatch");
	static_assert(bs::Int<128, true>::is_bigint == true, "bs::Int<128, true>::is_bigint mismatch");

	static_assert(std::is_same_v<typename bs::Int<8, false>::stype, uint8_t>, "bs::Int<8, false>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<8, true>::stype, uint8_t>, "bs::Int<8, true>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<12, false>::stype, uint16_t>, "bs::Int<12, false>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<12, true>::stype, uint16_t>, "bs::Int<12, true>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<24, false>::stype, uint32_t>, "bs::Int<24, false>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<24, true>::stype, uint32_t>, "bs::Int<24, true>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<48, false>::stype, uint64_t>, "bs::Int<48, false>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<48, true>::stype, uint64_t>, "bs::Int<48, true>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<128, false>::stype, uint64_t>, "bs::Int<128, false>::stype mismatch");
	static_assert(std::is_same_v<typename bs::Int<128, true>::stype, uint64_t>, "bs::Int<128, true>::stype mismatch");

	// Member function version
	bs::Int<8, false> val_u8;
	EXPECT_EQ(val_u8.get_num_bits(), 8);
	EXPECT_EQ(val_u8.get_is_signed(), false);
	EXPECT_EQ(val_u8.get_num_words(), 1);

	bs::Int<128, true> val_s128;
	EXPECT_EQ(val_s128.get_num_bits(), 128);
	EXPECT_EQ(val_s128.get_is_signed(), true);
	EXPECT_EQ(val_s128.get_num_words(), 2);

	// Type aliases check
	static_assert(std::is_same_v<bs::UInt<8>, bs::Int<8, false>>, "bs::UInt alias mismatch");
	static_assert(std::is_same_v<bs::SInt<8>, bs::Int<8, true>>, "bs::SInt alias mismatch");
	static_assert(std::is_same_v<bs::Logic, bs::Int<1, false>>, "bs::Logic alias mismatch");

	// clang-format on
}

TEST(IntCtor, DefaultConstructor) {
	// Verify default-initialized value is 0 (normal integer)
	bs::Int<8> val_normal;
	EXPECT_EQ(val_normal.v[0], 0);

	// Verify default-initialized value is 0 (big integer)
	bs::Int<128> val_big;
	EXPECT_EQ(val_big.v[0], 0);
	EXPECT_EQ(val_big.v[1], 0);
}

TEST(IntCtor, ValueConstructorNormal) {
	// Unsigned 3-bit (truncated)
	bs::Int<3, false> val_u3(0xf);
	EXPECT_EQ(val_u3.v[0], 0x7);

	// Unsigned 8-bit normal integer
	bs::Int<8, false> val_u8(42);
	EXPECT_EQ(val_u8.v[0], 42);

	// Signed 3-bit normal integer (stored as -5 % 16 = 11) -> Wait, 4 bits signed fits -8 to 7. -5
	// in 4-bit two's complement is 11 (0b1011).
	bs::Int<4, true> val_s4(-5);
	EXPECT_EQ(val_s4.v[0], 11);

	// Signed 8-bit normal integer
	bs::Int<8, true> val_s8(-5);
	EXPECT_EQ(val_s8.v[0], static_cast<uint8_t>(-5));
}

TEST(IntCtor, DISABLED_ValueConstructorBig) {}

TEST(IntCtor, clear_invalid_msb) {
	// 5-bit integer fits in a uint8_t (stype).
	// Valid bits are bits 0 to 4. Bits 5, 6, 7 are invalid and should be zeroed.
	bs::Int<5, false> val;
	val.v[0] = 0b11111111;  // taint the backing word
	val.clear_invalid_msb();
	EXPECT_EQ(val.v[0], 0b00011111);

	// 65-bit integer spans 2 words of uint64_t.
	// Word 0 (64 bits) is fully valid.
	// Word 1 has 1 valid bit (bit 64). Bits 1-63 of word 1 are invalid.
	bs::Int<65, false> val_big;
	val_big.v[0] = 0xFFFFFFFFFFFFFFFFULL;
	val_big.v[1] = 0xFFFFFFFFFFFFFFFFULL;  // taint word 1
	val_big.clear_invalid_msb();
	EXPECT_EQ(val_big.v[0], 0xFFFFFFFFFFFFFFFFULL);
	EXPECT_EQ(val_big.v[1], 0x1ULL);  // only bit 0 of word 1 (which is bit 64) is kept
}
