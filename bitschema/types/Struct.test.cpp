// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Struct.h"
#include "bitschema/operators/Bits.h"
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

// Mock Status enum-like type to test nesting
struct DummyStatus {
	struct bitschema_traits {
		static constexpr bs::TypeCategory type_category = bs::TypeCategory::eEnum;
		static constexpr size_t num_bits = 2;
	};
};

struct TestStruct {
	bs::UInt<4> id[2];
	bs::UInt<12> data;
	DummyStatus status;

	BITSCHEMA_STRUCT_MEMBERS(id, data, status)
};

}  // namespace

TEST(StructTest, CompileTimeTraits) {
	// Verify TypeCategory classification
	static_assert(bs::GetTypeCategory_v<TestStruct> == bs::TypeCategory::eStruct);
	static_assert(TestStruct::bitschema_traits::type_category == bs::TypeCategory::eStruct);

	// Verify member count
	static_assert(TestStruct::bitschema_traits::num_members == 3);

	// Verify member name mapping to compile-time indices
	static_assert(TestStruct::bitschema_traits::idx_of::id == 0);
	static_assert(TestStruct::bitschema_traits::idx_of::data == 1);
	static_assert(TestStruct::bitschema_traits::idx_of::status == 2);

	// Verify member names as string views
	static_assert(TestStruct::bitschema_traits::names[0] == "id");
	static_assert(TestStruct::bitschema_traits::names[1] == "data");
	static_assert(TestStruct::bitschema_traits::names[2] == "status");

	// Verify total bits calculation (id[2] is 8 bits, data is 12 bits, status is 2 bits)
	static_assert(TestStruct::bitschema_traits::num_bits == 22);
}

TEST(StructTest, MemberAccess) {
	TestStruct s{};

	// Check that get<N>() returns reference to the exact member (same pointer)
	EXPECT_EQ(&s.bitschema_get<0>(), &s.id);
	EXPECT_EQ(&s.bitschema_get<1>(), &s.data);
	EXPECT_EQ(&s.bitschema_get<2>(), &s.status);

	// Also test const version
	const auto &cs = s;
	EXPECT_EQ(&cs.bitschema_get<0>(), &cs.id);
	EXPECT_EQ(&cs.bitschema_get<1>(), &cs.data);
	EXPECT_EQ(&cs.bitschema_get<2>(), &cs.status);
}
