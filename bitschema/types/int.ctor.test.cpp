// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: MIT
#pragma once
// direct include
#include "bitschema/types/int.h"
// C system headers
// C++ standard library headers
// Other libraries' .h files.
#include <gtest/gtest.h>
// Your project's .h files.

TEST(IntCtorTest, DefaultConstructor) {
	bitschema::Int<8> val;
	EXPECT_EQ(val.value(), 0);
}

TEST(IntCtorTest, ValueConstructor) {
	bitschema::Int<8> val(42);
	EXPECT_EQ(val.value(), 42);
}
