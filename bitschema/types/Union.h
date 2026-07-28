// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/operators/Bits.h"
#include "bitschema/operators/Pack.h"
#include "bitschema/types/Int.h"
#include "bitschema/types/Struct.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <cstddef>
#include <string_view>
#include <type_traits>
// Other libraries' .h files.
#include <boost/preprocessor.hpp>
// Your project's .h files.

namespace bitschema {
namespace detail {

template <typename MemberType, typename StorageType>
class UnionProxy {
public:
	using member_type = std::remove_cvref_t<MemberType>;
	static constexpr std::size_t member_bits = ::bitschema::Bits_v<member_type>;

	constexpr explicit UnionProxy(StorageType &storage) noexcept : storage_(storage) {}

	template <typename T>
	void encode(const T &val) const {
		storage_.template set_slice<member_bits>(::bitschema::Pack(val), 0);
	}

	template <typename T>
	void decode(T &dst) const {
		::bitschema::Unpack(storage_.template get_slice<member_bits>(0), dst);
	}

	template <typename T = member_type>
	auto decode() const -> std::enable_if_t<!std::is_array_v<T>, T> {
		T dst{};
		decode(dst);
		return dst;
	}

	template <typename T = member_type>
	auto operator()() const -> std::enable_if_t<!std::is_array_v<T>, T> {
		return decode();
	}

	template <typename T>
	const UnionProxy &operator=(const T &val) const {
		encode(val);
		return *this;
	}

private:
	StorageType &storage_;
};

template <typename... Args>
constexpr std::size_t max_val(Args... args) noexcept {
	std::size_t m = 0;
	((m = args > m ? args : m), ...);
	return m;
}

template <typename... Args>
constexpr std::size_t min_val(Args... args) noexcept {
	std::size_t m = ~std::size_t(0);
	((m = args < m ? args : m), ...);
	return m;
}

}  // namespace detail
}  // namespace bitschema

// clang-format off
#define _BS_UNION_MEMBER_BITS_ARG(r, data, i, elem) \
	BOOST_PP_COMMA_IF(i) ::bitschema::Bits_v<decltype(utype::elem)>

#define _BS_UNION_ACCESSOR(r, data, elem) \
	constexpr auto elem() noexcept { \
		using MemberType = decltype(utype::elem); \
		return ::bitschema::detail::UnionProxy<MemberType, itype>(v); \
	} \
	constexpr auto elem() const noexcept { \
		using MemberType = decltype(utype::elem); \
		return ::bitschema::detail::UnionProxy<const MemberType, const itype>(v); \
	}

#define BITSCHEMA_UNION_MEMBERS(...) \
	struct bitschema_traits { \
		static constexpr ::bitschema::TypeCategory type_category = \
			::bitschema::TypeCategory::eUnion; \
		BITSCHEMA_INJECT_COMMON_METADATA(__VA_ARGS__) \
		static constexpr std::size_t num_bits = ::bitschema::detail::max_val( \
			BOOST_PP_SEQ_FOR_EACH_I(_BS_UNION_MEMBER_BITS_ARG, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
		); \
		static constexpr std::size_t min_member_bits = ::bitschema::detail::min_val( \
			BOOST_PP_SEQ_FOR_EACH_I(_BS_UNION_MEMBER_BITS_ARG, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__)) \
		); \
		using itype = ::bitschema::UInt<num_bits>; \
	}; \
	using itype = typename bitschema_traits::itype; \
	itype v; \
	BOOST_PP_SEQ_FOR_EACH(_BS_UNION_ACCESSOR, _, BOOST_PP_VARIADIC_TO_SEQ(__VA_ARGS__))

#define BITSCHEMA_UNION_SAME_SIZE \
	static_assert( \
		bitschema_traits::num_bits == bitschema_traits::min_member_bits, \
		"All union members must have the same bitwidth when BITSCHEMA_UNION_SAME_SIZE is specified." \
	);
// clang-format on
