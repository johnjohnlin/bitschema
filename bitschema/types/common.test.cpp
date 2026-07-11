// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
// direct include
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <type_traits>
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

namespace bs = bitschema;

namespace {

struct DummyStruct {
	static constexpr bs::TypeCategory bitschema_type = bs::TypeCategory::eStruct;
};
struct DummyEnum {
	static constexpr bs::TypeCategory bitschema_type = bs::TypeCategory::eEnum;
};
struct DummyUnion {
	static constexpr bs::TypeCategory bitschema_type = bs::TypeCategory::eUnion;
};
struct DummyInt {
	static constexpr bs::TypeCategory bitschema_type = bs::TypeCategory::eInt;
};

}  // namespace

TEST(Common, StaticAssertion) {
	// 1. Verify ArrayCategory for scalar types
	static_assert(bs::GetArrayCategory_v<int> == bs::ArrayCategory::eScalar);
	static_assert(bs::GetArrayCategory_v<float> == bs::ArrayCategory::eScalar);

	// 2. Verify ArrayCategory for bounded arrays
	static_assert(bs::GetArrayCategory_v<int[10]> == bs::ArrayCategory::eBoundedArray);
	static_assert(bs::GetArrayCategory_v<int[10][20]> == bs::ArrayCategory::eBoundedArray);

	// 3. Verify ArrayCategory for unbounded arrays and pointers
	static_assert(bs::GetArrayCategory_v<int[]> == bs::ArrayCategory::eUnboundedArray);
	static_assert(bs::GetArrayCategory_v<int[][5]> == bs::ArrayCategory::eUnboundedArray);
	static_assert(bs::GetArrayCategory_v<int *> == bs::ArrayCategory::eUnboundedArray);

	// 4. Verify TypeCategory for non-BitSchema types (default eInvalid)
	static_assert(bs::GetTypeCategory_v<int> == bs::TypeCategory::eInvalid);

	// 5. Verify TypeCategory for types with nested bitschema_type member
	static_assert(bs::GetTypeCategory_v<DummyStruct> == bs::TypeCategory::eStruct);
	static_assert(bs::GetTypeCategory_v<DummyEnum> == bs::TypeCategory::eEnum);
	static_assert(bs::GetTypeCategory_v<DummyUnion> == bs::TypeCategory::eUnion);
	static_assert(bs::GetTypeCategory_v<DummyInt> == bs::TypeCategory::eInt);
}
