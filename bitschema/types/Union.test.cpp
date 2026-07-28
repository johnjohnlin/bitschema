// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/Union.h"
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

// Mock Enum type for testing nesting
struct DummyEnum {
	enum etype { eOff = 0, eOn = 1 };
	struct bitschema_traits {
		static constexpr bs::TypeCategory type_category = bs::TypeCategory::eEnum;
		static constexpr size_t num_bits = 1;
	};
};

// Union with members of same size (12 bits)
struct SameSizeUnion {
	struct utype {
		bs::UInt<4> id[3];   // Member 0: 4 bits * 3 = 12 bits
		bs::UInt<12> data;   // Member 1: 12 bits
	};

	BITSCHEMA_UNION_MEMBERS(id, data)
	BITSCHEMA_UNION_SAME_SIZE
};

// Outer union containing a nested SameSizeUnion member (12 bits)
struct NestedSameSizeUnion {
	struct utype {
		SameSizeUnion inner_union;  // Member 0: 12 bits (nested SameSize union)
		bs::UInt<12> raw_bits;      // Member 1: 12 bits
	};

	BITSCHEMA_UNION_MEMBERS(inner_union, raw_bits)
	BITSCHEMA_UNION_SAME_SIZE
};

// Union with members of different sizes (8 bits vs 16 bits vs 1 bit)
struct DiffSizeUnion {
	struct utype {
		bs::UInt<8> small_val;   // Member 0: 8 bits
		bs::UInt<16> large_val;  // Member 1: 16 bits
		DummyEnum flag;          // Member 2: 1 bit
	};

	BITSCHEMA_UNION_MEMBERS(small_val, large_val, flag)
};

}  // namespace

TEST(UnionTest, CompileTimeTraits) {
	// TypeCategory classification
	static_assert(bs::GetTypeCategory_v<SameSizeUnion> == bs::TypeCategory::eUnion);
	static_assert(SameSizeUnion::bitschema_traits::type_category == bs::TypeCategory::eUnion);

	// Member counts and bitwidth traits
	static_assert(SameSizeUnion::bitschema_traits::num_members == 2);
	static_assert(SameSizeUnion::bitschema_traits::num_bits == 12);
	static_assert(SameSizeUnion::bitschema_traits::min_member_bits == 12);
	static_assert(std::is_same_v<SameSizeUnion::itype, bs::UInt<12>>);

	// Index mapping
	static_assert(SameSizeUnion::bitschema_traits::idx_of::id == 0);
	static_assert(SameSizeUnion::bitschema_traits::idx_of::data == 1);

	// Member string names
	static_assert(SameSizeUnion::bitschema_traits::names[0] == "id");
	static_assert(SameSizeUnion::bitschema_traits::names[1] == "data");

	// Different size union compile-time traits
	static_assert(DiffSizeUnion::bitschema_traits::num_members == 3);
	static_assert(DiffSizeUnion::bitschema_traits::num_bits == 16);
	static_assert(DiffSizeUnion::bitschema_traits::min_member_bits == 1);
	static_assert(std::is_same_v<DiffSizeUnion::itype, bs::UInt<16>>);

	static_assert(DiffSizeUnion::bitschema_traits::idx_of::small_val == 0);
	static_assert(DiffSizeUnion::bitschema_traits::idx_of::large_val == 1);
	static_assert(DiffSizeUnion::bitschema_traits::idx_of::flag == 2);

	static_assert(DiffSizeUnion::bitschema_traits::names[0] == "small_val");
	static_assert(DiffSizeUnion::bitschema_traits::names[1] == "large_val");
	static_assert(DiffSizeUnion::bitschema_traits::names[2] == "flag");
}

TEST(UnionTest, StorageVariable) {
	SameSizeUnion u{};
	// Public backing storage 'v' must exist and be default-initialized
	EXPECT_EQ(u.v.v[0], 0);

	// Overwriting storage directly
	u.v = bs::UInt<12>(0xABC);
	EXPECT_EQ(u.v.v[0], 0xABC);
}

TEST(UnionTest, ScalarMemberEncodeDecode) {
	SameSizeUnion u{};

	// Encode using member proxy method
	bs::UInt<12> in_val(0x5A5);
	u.data().encode(in_val);

	// Backing storage check
	EXPECT_EQ(u.v.v[0], 0x5A5);

	// Decode using member proxy method
	auto decoded_val = u.data().decode();
	EXPECT_EQ(decoded_val.v[0], 0x5A5);

	// Decode using decode reference parameter overload
	bs::UInt<12> decoded_ref;
	u.data().decode(decoded_ref);
	EXPECT_EQ(decoded_ref.v[0], 0x5A5);
}

TEST(UnionTest, ArrayMemberEncodeDecode) {
	SameSizeUnion u{};

	// Create array data to pack into union
	bs::UInt<4> in_arr[3] = {bs::UInt<4>(0x1), bs::UInt<4>(0x2), bs::UInt<4>(0x3)};
	u.id().encode(in_arr);

	// Decode into array destination
	bs::UInt<4> out_arr[3] = {};
	u.id().decode(out_arr);

	EXPECT_EQ(out_arr[0].v[0], 0x1);
	EXPECT_EQ(out_arr[1].v[0], 0x2);
	EXPECT_EQ(out_arr[2].v[0], 0x3);
}

TEST(UnionTest, SyntacticSugarAccessors) {
	SameSizeUnion u{};
	bs::UInt<12> val(0x789);

	// operator= (assignment alias for encode)
	u.data() = val;
	EXPECT_EQ(u.v.v[0], 0x789);

	// operator() (function call alias for decode)
	auto out_val = u.data()();
	EXPECT_EQ(out_val.v[0], 0x789);
}

TEST(UnionTest, MixedMemberSlicing) {
	DiffSizeUnion u{};

	// Encode 16-bit member
	u.large_val() = bs::UInt<16>(0x1234);
	EXPECT_EQ(u.v.v[0], 0x1234);

	// Decode 8-bit member (should slice lower 8 bits: 0x34)
	auto small_decoded = u.small_val().decode();
	EXPECT_EQ(small_decoded.v[0], 0x34);

	// Encode 8-bit member
	u.small_val() = bs::UInt<8>(0xEF);
	// Small member decode should now be 0xEF
	EXPECT_EQ(u.small_val().decode().v[0], 0xEF);
}

TEST(UnionTest, NestedUnionSameSize) {
	// Compile-time traits of nested same-size union
	static_assert(bs::GetTypeCategory_v<NestedSameSizeUnion> == bs::TypeCategory::eUnion);
	static_assert(NestedSameSizeUnion::bitschema_traits::num_members == 2);
	static_assert(NestedSameSizeUnion::bitschema_traits::num_bits == 12);
	static_assert(NestedSameSizeUnion::bitschema_traits::min_member_bits == 12);

	NestedSameSizeUnion outer{};

	// Create and encode inner union
	SameSizeUnion inner{};
	inner.data() = bs::UInt<12>(0xCBA);

	// Pack inner union into outer union via member proxy encode
	outer.inner_union().encode(inner);

	// Backing storage verification
	EXPECT_EQ(outer.v.v[0], 0xCBA);
	EXPECT_EQ(outer.raw_bits().decode().v[0], 0xCBA);

	// Decode outer proxy into inner union instance
	SameSizeUnion decoded_inner = outer.inner_union().decode();
	EXPECT_EQ(decoded_inner.data().decode().v[0], 0xCBA);

	// Verify inner union's array field through decoded inner union
	bs::UInt<4> in_arr[3] = {bs::UInt<4>(0x4), bs::UInt<4>(0x5), bs::UInt<4>(0x6)};
	inner.id().encode(in_arr);
	outer.inner_union() = inner;

	SameSizeUnion decoded_arr_inner = outer.inner_union()();
	bs::UInt<4> out_arr[3] = {};
	decoded_arr_inner.id().decode(out_arr);
	EXPECT_EQ(out_arr[0].v[0], 0x4);
	EXPECT_EQ(out_arr[1].v[0], 0x5);
	EXPECT_EQ(out_arr[2].v[0], 0x6);
}
