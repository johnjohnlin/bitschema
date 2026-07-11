// SPDX-FileCopyrightText: 2025 Yu-Sheng Lin <johnjohnlys@gmail.com>
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
// C system headers
// C++ standard library headers
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema::detail {

[[noreturn]] inline void fail_string(const char *s) {
	std::cerr << s << std::endl;
	std::abort();
}

[[noreturn]] inline void fail_string(const std::string &s) {
	std::cerr << s << std::endl;
	std::abort();
}

template <typename T1, typename T2>
[[noreturn]] inline void fail_compare(
	const char *name,
	const char *op,
	const char *expr_a,
	const char *expr_b,
	const T1 &a,
	const T2 &b
) {
	std::ostringstream oss;
	oss << name << " failed: " << expr_a << " " << op << " " << expr_b;
	oss << " (" << a << " vs. " << b << ")";
	fail_string(oss.str());
}

}  // namespace bitschema::detail

// clang-format off
#define BS_CHECK(a) \
	if (!(a)) [[unlikely]] { \
		::bitschema::detail::fail_string("BS_CHECK failed: " #a); \
	}

#define BS_CHECK_EQ(a, b) \
	do { \
		auto&& bs_val_a_ = (a); \
		auto&& bs_val_b_ = (b); \
		if (bs_val_a_ != bs_val_b_) [[unlikely]] { \
			::bitschema::detail::fail_compare("BS_CHECK_EQ", "!=", #a, #b, bs_val_a_, bs_val_b_); \
		} \
	} while (0)

#define BS_CHECK_NE(a, b) \
	do { \
		auto&& bs_val_a_ = (a); \
		auto&& bs_val_b_ = (b); \
		if (bs_val_a_ == bs_val_b_) [[unlikely]] { \
			::bitschema::detail::fail_compare("BS_CHECK_NE", "==", #a, #b, bs_val_a_, bs_val_b_); \
		} \
	} while (0)

#define BS_CHECK_GT(a, b) \
	do { \
		auto&& bs_val_a_ = (a); \
		auto&& bs_val_b_ = (b); \
		if (bs_val_a_ <= bs_val_b_) [[unlikely]] { \
			::bitschema::detail::fail_compare("BS_CHECK_GT", "<=", #a, #b, bs_val_a_, bs_val_b_); \
		} \
	} while (0)

#define BS_CHECK_GE(a, b) \
	do { \
		auto&& bs_val_a_ = (a); \
		auto&& bs_val_b_ = (b); \
		if (bs_val_a_ < bs_val_b_) [[unlikely]] { \
			::bitschema::detail::fail_compare("BS_CHECK_GE", "<", #a, #b, bs_val_a_, bs_val_b_); \
		} \
	} while (0)

#define BS_CHECK_LT(a, b) \
	do { \
		auto&& bs_val_a_ = (a); \
		auto&& bs_val_b_ = (b); \
		if (bs_val_a_ >= bs_val_b_) [[unlikely]] { \
			::bitschema::detail::fail_compare("BS_CHECK_LT", ">=", #a, #b, bs_val_a_, bs_val_b_); \
		} \
	} while (0)

#define BS_CHECK_LE(a, b) \
	do { \
		auto&& bs_val_a_ = (a); \
		auto&& bs_val_b_ = (b); \
		if (bs_val_a_ > bs_val_b_) [[unlikely]] { \
			::bitschema::detail::fail_compare("BS_CHECK_LE", ">", #a, #b, bs_val_a_, bs_val_b_); \
		} \
	} while (0)

#define BS_FAIL_STRING(s) ::bitschema::detail::fail_string(s)

// We turn on all DCHECKs to CHECKs temporarily for better safety.
#if 1
#	define BS_DCHECK(a) BS_CHECK(a)
#	define BS_DCHECK_EQ(a, b) BS_CHECK_EQ(a, b)
#	define BS_DCHECK_NE(a, b) BS_CHECK_NE(a, b)
#	define BS_DCHECK_GT(a, b) BS_CHECK_GT(a, b)
#	define BS_DCHECK_GE(a, b) BS_CHECK_GE(a, b)
#	define BS_DCHECK_LT(a, b) BS_CHECK_LT(a, b)
#	define BS_DCHECK_LE(a, b) BS_CHECK_LE(a, b)
#else
#	define BS_DCHECK(a)
#	define BS_DCHECK_EQ(a, b)
#	define BS_DCHECK_NE(a, b)
#	define BS_DCHECK_GT(a, b)
#	define BS_DCHECK_GE(a, b)
#	define BS_DCHECK_LT(a, b)
#	define BS_DCHECK_LE(a, b)
#endif

// Compatibility layer for unreachable code hint
#if defined(__cplusplus) && __cplusplus >= 202302L
#	include <utility>
#	define BS_UNREACHABLE std::unreachable()
#elif USE_GCC_INTRINSIC
#	define BS_UNREACHABLE __builtin_unreachable()
// TODO: implement MSVC version
// #elif USE_MSVC_INTRINSIC
#else
#	define BS_UNREACHABLE std::abort()
#endif
// clang-format on
