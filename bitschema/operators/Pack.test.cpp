// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/operators/Pack.h"
#include "bitschema/types/Enum.h"
#include "bitschema/types/Int.h"
#include "bitschema/types/Struct.h"
// C system headers
// C++ standard library headers
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

namespace {

// Enum to test packing
struct TestEnum {
	enum etype { eA = 1, eB = 2, eC = 5 };
	BITSCHEMA_ENUM_BITS(TestEnum, 4)
	BITSCHEMA_ENUM_MEMBERS(eA, eB, eC)
};

// Struct to test packing
struct TestStruct {
	bs::UInt<4> a;
	bs::UInt<8> b;
	BITSCHEMA_STRUCT_MEMBERS(a, b)
};

struct TestStruct2 {
	bs::UInt<1> a;
	bs::UInt<3> b;
	BITSCHEMA_STRUCT_MEMBERS(a, b)
};

// Nested Struct to test packing
struct NestedStruct {
	TestStruct a;  // 12b
	TestEnum b;  // 4b
	TestStruct2 c[2][3];  // 24b
	BITSCHEMA_STRUCT_MEMBERS(a, b, c)
};

}  // namespace

TEST(PackTest, PackScalarInt) {
	bs::UInt<8> val(42);
	auto packed = bs::Pack(val);

	static_assert(
		std::is_same_v<decltype(packed), bs::UInt<8>>, "Pack of UInt<8> must yield UInt<8>"
	);
	EXPECT_EQ(packed.v[0], 42);

	bs::UInt<8> unpacked;
	bs::Unpack(packed, unpacked);
	EXPECT_EQ(unpacked.v[0], 42);

	auto unpacked_sugar = bs::Unpack<bs::UInt<8>>(packed);
	EXPECT_EQ(unpacked_sugar.v[0], 42);
}

TEST(PackTest, PackEnum) {
	TestEnum val(TestEnum::eC);  // value is 5
	auto packed = bs::Pack(val);

	static_assert(
		std::is_same_v<decltype(packed), bs::UInt<4>>,
		"Pack of TestEnum (4 bits) must yield UInt<4>"
	);
	EXPECT_EQ(packed.v[0], 5);

	TestEnum unpacked;
	bs::Unpack(packed, unpacked);
	EXPECT_EQ(unpacked.v.v[0], 5);

	auto unpacked_sugar = bs::Unpack<TestEnum>(packed);
	EXPECT_EQ(unpacked_sugar.v.v[0], 5);
}

TEST(PackTest, PackArray) {
	// arr[1] is MSB, arr[0] is LSB
	bs::UInt<4> arr[2];
	arr[0].v[0] = 5;
	arr[1].v[0] = 10;

	auto packed = bs::Pack(arr);

	static_assert(
		std::is_same_v<decltype(packed), bs::UInt<8>>, "Pack of UInt<4>[2] must yield UInt<8>"
	);
	// Packed representation: Concat(arr[1], arr[0]) = Concat(10, 5) = 10 * 16 + 5 = 165
	EXPECT_EQ(packed.v[0], 165);

	bs::UInt<4> unpacked[2];
	unpacked[0].v[0] = 0;
	unpacked[1].v[0] = 0;

	bs::Unpack(packed, unpacked);
	EXPECT_EQ(unpacked[0].v[0], 5);
	EXPECT_EQ(unpacked[1].v[0], 10);
}

TEST(PackTest, PackStruct) {
	TestStruct val;
	val.a.v[0] = 10;
	val.b.v[0] = 165;

	auto packed = bs::Pack(val);

	static_assert(
		std::is_same_v<decltype(packed), bs::UInt<12>>,
		"Pack of TestStruct (4 + 8 = 12 bits) must yield UInt<12>"
	);
	// Packed representation: Concat(a, b) = Concat(10, 165) = 10 * 256 + 165 = 2725
	EXPECT_EQ(packed.v[0], 2725);

	TestStruct unpacked;
	bs::Unpack(packed, unpacked);
	EXPECT_EQ(unpacked.a.v[0], 10);
	EXPECT_EQ(unpacked.b.v[0], 165);

	auto unpacked_sugar = bs::Unpack<TestStruct>(packed);
	EXPECT_EQ(unpacked_sugar.a.v[0], 10);
	EXPECT_EQ(unpacked_sugar.b.v[0], 165);
}

TEST(PackTest, PackComplicated) {
	// NestedStruct val has:
	// a: TestStruct (12b) -> {9, 170}
	// b: TestEnum (4b) -> eB (2)
	// c: TestStruct2[2][3] (24b)
	NestedStruct val;
	val.a.a.v[0] = 9;
	val.a.b.v[0] = 170;
	val.b.v.v[0] = 2;
	val.c[0][0].a.v[0] = 0;
	val.c[0][0].b.v[0] = 1;
	val.c[0][1].a.v[0] = 1;
	val.c[0][1].b.v[0] = 2;
	val.c[0][2].a.v[0] = 0;
	val.c[0][2].b.v[0] = 3;
	val.c[1][0].a.v[0] = 1;
	val.c[1][0].b.v[0] = 4;
	val.c[1][1].a.v[0] = 0;
	val.c[1][1].b.v[0] = 5;
	val.c[1][2].a.v[0] = 1;
	val.c[1][2].b.v[0] = 6;

	auto packed = bs::Pack(val);

	static_assert(
		std::is_same_v<decltype(packed), bs::UInt<40>>, "Pack of NestedStruct must yield UInt<40>"
	);

	// Pack order: Concat(val.a, val.b, val.c)
	// val.a -> Concat(9, 170) -> 9 * 256 + 170 = 2474 (12 bits)
	// val.b -> 2 (4 bits)
	// val.c -> Concat(c[1][2], c[1][1], c[1][0], c[0][2], c[0][1], c[0][0])
	//   c[1][2] -> Concat(1, 6) -> 1 * 8 + 6 = 14
	//   c[1][1] -> Concat(0, 5) -> 0 * 8 + 5 = 5
	//   c[1][0] -> Concat(1, 4) -> 1 * 8 + 4 = 12
	//   c[0][2] -> Concat(0, 3) -> 0 * 8 + 3 = 3
	//   c[0][1] -> Concat(1, 2) -> 1 * 8 + 2 = 10
	//   c[0][0] -> Concat(0, 1) -> 0 * 8 + 1 = 1
	// val.c packed value = Concat(14, 5, 12, 3, 10, 1) = 15057825 (24 bits)
	// Total packed = Concat(2474, 2, 15057825)
	// = 2474 * 2^28 + 2 * 2^24 + 15057825
	// = 664157930401ULL
	EXPECT_EQ(packed.v[0], 664157930401ULL);

	NestedStruct unpacked;
	bs::Unpack(packed, unpacked);
	EXPECT_EQ(unpacked.a.a.v[0], 9);
	EXPECT_EQ(unpacked.a.b.v[0], 170);
	EXPECT_EQ(unpacked.b.v.v[0], 2);
	EXPECT_EQ(unpacked.c[0][0].a.v[0], 0);
	EXPECT_EQ(unpacked.c[0][0].b.v[0], 1);
	EXPECT_EQ(unpacked.c[0][1].a.v[0], 1);
	EXPECT_EQ(unpacked.c[0][1].b.v[0], 2);
	EXPECT_EQ(unpacked.c[0][2].a.v[0], 0);
	EXPECT_EQ(unpacked.c[0][2].b.v[0], 3);
	EXPECT_EQ(unpacked.c[1][0].a.v[0], 1);
	EXPECT_EQ(unpacked.c[1][0].b.v[0], 4);
	EXPECT_EQ(unpacked.c[1][1].a.v[0], 0);
	EXPECT_EQ(unpacked.c[1][1].b.v[0], 5);
	EXPECT_EQ(unpacked.c[1][2].a.v[0], 1);
	EXPECT_EQ(unpacked.c[1][2].b.v[0], 6);

	auto unpacked_sugar = bs::Unpack<NestedStruct>(packed);
	EXPECT_EQ(unpacked_sugar.a.a.v[0], 9);
	EXPECT_EQ(unpacked_sugar.a.b.v[0], 170);
	EXPECT_EQ(unpacked_sugar.b.v.v[0], 2);
	EXPECT_EQ(unpacked_sugar.c[0][0].a.v[0], 0);
	EXPECT_EQ(unpacked_sugar.c[0][0].b.v[0], 1);
	EXPECT_EQ(unpacked_sugar.c[0][1].a.v[0], 1);
	EXPECT_EQ(unpacked_sugar.c[0][1].b.v[0], 2);
	EXPECT_EQ(unpacked_sugar.c[0][2].a.v[0], 0);
	EXPECT_EQ(unpacked_sugar.c[0][2].b.v[0], 3);
	EXPECT_EQ(unpacked_sugar.c[1][0].a.v[0], 1);
	EXPECT_EQ(unpacked_sugar.c[1][0].b.v[0], 4);
	EXPECT_EQ(unpacked_sugar.c[1][1].a.v[0], 0);
	EXPECT_EQ(unpacked_sugar.c[1][1].b.v[0], 5);
	EXPECT_EQ(unpacked_sugar.c[1][2].a.v[0], 1);
	EXPECT_EQ(unpacked_sugar.c[1][2].b.v[0], 6);
}

TEST(PackTest, UnpackLoose) {
	// Source value: 0b1010_1100_1100 (12 bits) = 2764
	bs::UInt<12> src(2764);

	// Test UnpackLoose to a smaller UInt<8>.
	// It should extract the lower 8 bits (0xCC = 204).
	bs::UInt<8> dest_int;
	bs::UnpackLoose(src, dest_int);
	EXPECT_EQ(dest_int.v[0], 204);

	auto dest_int_sugar = bs::UnpackLoose<bs::UInt<8>>(src);
	EXPECT_EQ(dest_int_sugar.v[0], 204);

	// Test UnpackLoose to a smaller struct (TestStruct, 12 bits -> 4 + 8)
	// Since SrcBits (12) == dest bits (12), it behaves like Unpack.
	// a gets 10 (0xA), b gets 204 (0xCC)
	TestStruct dest_struct;
	bs::UnpackLoose(src, dest_struct);
	EXPECT_EQ(dest_struct.a.v[0], 10);
	EXPECT_EQ(dest_struct.b.v[0], 204);

	auto dest_struct_sugar = bs::UnpackLoose<TestStruct>(src);
	EXPECT_EQ(dest_struct_sugar.a.v[0], 10);
	EXPECT_EQ(dest_struct_sugar.b.v[0], 204);
}
