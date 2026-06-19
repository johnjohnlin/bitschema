// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: MIT
#pragma once
// direct include
// C system headers
// C++ standard library headers
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

template <int Bits, bool Sign = false>
class Int {
public:
	Int() : value_(0) {}
	explicit Int(int v) : value_(v) {}

	int value() const { return value_; }

private:
	int value_;
};

}  // namespace bitschema