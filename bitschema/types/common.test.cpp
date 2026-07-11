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

// Mock types using bitschema_traits nested struct
struct DummyTraitsStruct {
	struct bitschema_traits {
		static constexpr bs::TypeCategory type_category = bs::TypeCategory::eStruct;
	};
};
struct DummyTraitsEnum {
	struct bitschema_traits {
		static constexpr bs::TypeCategory type_category = bs::TypeCategory::eEnum;
	};
};
struct DummyTraitsUnion {
	struct bitschema_traits {
		static constexpr bs::TypeCategory type_category = bs::TypeCategory::eUnion;
	};
};
struct DummyTraitsInt {
	struct bitschema_traits {
		static constexpr bs::TypeCategory type_category = bs::TypeCategory::eInt;
	};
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

	// 5. Verify TypeCategory for types with nested bitschema_traits struct
	static_assert(bs::GetTypeCategory_v<DummyTraitsStruct> == bs::TypeCategory::eStruct);
	static_assert(bs::GetTypeCategory_v<DummyTraitsEnum> == bs::TypeCategory::eEnum);
	static_assert(bs::GetTypeCategory_v<DummyTraitsUnion> == bs::TypeCategory::eUnion);
	static_assert(bs::GetTypeCategory_v<DummyTraitsInt> == bs::TypeCategory::eInt);
}
