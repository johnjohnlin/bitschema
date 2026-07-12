// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Enum.h"
#include "bitschema/types/Int.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <string_view>
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

namespace {

struct TestEnum {
	enum etype { eA = 0, eB = 3, eC = 5 };
	BITSCHEMA_ENUM_TYPE(TestEnum, bs::Int<4, false>)
	BITSCHEMA_ENUM_MEMBERS(eA, eB, eC)
};

struct DupEnum {
	enum etype { eX = 2, eY = 2, eZ = 2, eW = 2, eOther = 5 };
	BITSCHEMA_ENUM_BITS(DupEnum, 4)
	BITSCHEMA_ENUM_MEMBERS(eX, eY, eZ, eW, eOther)
};

struct DupEnum2 {
	enum etype { eX = 1, eY = 1 };
	BITSCHEMA_ENUM_BITS(DupEnum2, 4)
	BITSCHEMA_ENUM_MEMBERS(eX, eY)
};

struct DupEnum3 {
	enum etype { eX = 1, eY = 1, eZ = 1 };
	BITSCHEMA_ENUM_BITS(DupEnum3, 4)
	BITSCHEMA_ENUM_MEMBERS(eX, eY, eZ)
};

}  // namespace

TEST(EnumTest, CompileTimeTraits) {
	// Verify TypeCategory classification
	static_assert(bs::GetTypeCategory_v<TestEnum> == bs::TypeCategory::eEnum);
	static_assert(TestEnum::bitschema_traits::type_category == bs::TypeCategory::eEnum);

	// Verify member count and bitwidth
	static_assert(TestEnum::bitschema_traits::num_members == 3);
	static_assert(TestEnum::bitschema_traits::num_bits == 4);

	// Verify member name mapping to compile-time indices
	static_assert(TestEnum::bitschema_traits::idx_of::eA == 0);
	static_assert(TestEnum::bitschema_traits::idx_of::eB == 1);
	static_assert(TestEnum::bitschema_traits::idx_of::eC == 2);

	// Verify member names as string views
	static_assert(TestEnum::bitschema_traits::names[0] == "eA");
	static_assert(TestEnum::bitschema_traits::names[1] == "eB");
	static_assert(TestEnum::bitschema_traits::names[2] == "eC");

	// Verify member values
	static_assert(TestEnum::bitschema_traits::enum_values[0] == 0);
	static_assert(TestEnum::bitschema_traits::enum_values[1] == 3);
	static_assert(TestEnum::bitschema_traits::enum_values[2] == 5);
}

TEST(EnumTest, ConstructorsAndAssignment) {
	// Default constructor
	TestEnum s_default{};
	EXPECT_EQ(s_default.v.v[0], 0);

	// Construct from etype
	TestEnum s_etype(TestEnum::eB);
	EXPECT_EQ(s_etype.v.v[0], 3);

	// Explicit construct from itype (UInt<4>)
	TestEnum s_itype(bs::UInt<4>(5));
	EXPECT_EQ(s_itype.v.v[0], 5);

	// Assignment from etype
	TestEnum s_assign1;
	s_assign1 = TestEnum::eC;
	EXPECT_EQ(s_assign1.v.v[0], 5);

	// Assignment from itype
	TestEnum s_assign2;
	s_assign2 = bs::UInt<4>(3);
	EXPECT_EQ(s_assign2.v.v[0], 3);
}

TEST(EnumTest, ComparisonOperators) {
	TestEnum s1(TestEnum::eA);
	TestEnum s2(TestEnum::eA);
	TestEnum s3(TestEnum::eB);

	// Wrapper vs Wrapper
	EXPECT_TRUE(s1 == s2);
	EXPECT_FALSE(s1 == s3);
	EXPECT_TRUE(s1 != s3);
	EXPECT_FALSE(s1 != s2);

	// Wrapper vs etype
	EXPECT_TRUE(s1 == TestEnum::eA);
	EXPECT_FALSE(s1 == TestEnum::eB);
	EXPECT_TRUE(s1 != TestEnum::eB);
	EXPECT_FALSE(s1 != TestEnum::eA);

	// Wrapper vs itype
	EXPECT_TRUE(s1 == bs::UInt<4>(0));
	EXPECT_FALSE(s1 == bs::UInt<4>(3));
	EXPECT_TRUE(s1 != bs::UInt<4>(3));
	EXPECT_FALSE(s1 != bs::UInt<4>(0));
}

TEST(EnumTest, StringConversion) {
	// Runtime check
	TestEnum s1(TestEnum::eB);
	EXPECT_EQ(s1.to_string(), "eB");

	// Fallback check
	TestEnum s_unknown(bs::UInt<4>(7));
	EXPECT_EQ(s_unknown.to_string(), "BITSCHEMA_INVALUE_ENUM");

	// Multiple matches test
	// 1 match: eOther
	DupEnum s_one(DupEnum::eOther);
	EXPECT_EQ(s_one.to_string(), "eOther");

	// 2 matches: manually set backing value to 2 and configure only eX, eY
	// (Actually, DupEnum has eX, eY, eZ, eW all having value 2, so value 2 has 4 matches ->
	// "eX/eY/eZ/...")
	DupEnum s_four(DupEnum::eX);
	EXPECT_EQ(s_four.to_string(), "eX/eY/eZ/...");

	EXPECT_EQ(DupEnum2(DupEnum2::eX).to_string(), "eX/eY");
	EXPECT_EQ(DupEnum3(DupEnum3::eX).to_string(), "eX/eY/eZ");
}
