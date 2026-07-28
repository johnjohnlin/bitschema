// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/operators/Bits.h"
#include "bitschema/operators/Concat.h"
#include "bitschema/types/Array.h"
#include "bitschema/types/Int.h"
#include "bitschema/types/common.h"
// C system headers
// C++ standard library headers
#include <cstddef>
#include <type_traits>
#include <utility>

namespace bitschema {

// Forward declarations
template <typename T>
auto Pack(const T &val);

template <size_t SrcBits, bool SrcSigned, typename T>
void Unpack(const Int<SrcBits, SrcSigned> &src, T &dst);

namespace detail {

// Helpers for flat array pack/unpack
template <typename ScalarType, size_t... Is>
auto pack_flat_array_helper(const ScalarType *arr, std::index_sequence<Is...>) {
	constexpr size_t N = sizeof...(Is);
	return Concat(Pack(arr[N - 1 - Is])...);
}

template <size_t SrcBits, bool SrcSigned, typename ScalarType, size_t... Is>
void unpack_flat_array_helper(
	const Int<SrcBits, SrcSigned> &src, ScalarType *arr, std::index_sequence<Is...>
) {
	constexpr size_t ElemBits = Bits_v<ScalarType>;
	(Unpack(src.template get_slice<ElemBits>(Is * ElemBits), arr[Is]), ...);
}

// Helpers for struct pack/unpack
template <typename T, size_t... Is>
auto pack_struct_helper(const T &val, std::index_sequence<Is...>) {
	return Concat(Pack(val.template bitschema_get<Is>())...);
}

template <size_t SrcBits, bool SrcSigned, typename T, size_t... Is>
void unpack_struct_helper(const Int<SrcBits, SrcSigned> &src, T &dst, std::index_sequence<Is...>) {
	size_t offset = SrcBits;
	(
		[&]() {
			using MemberType = std::remove_cvref_t<decltype(dst.template bitschema_get<Is>())>;
			constexpr size_t MemberBits = Bits_v<MemberType>;
			offset -= MemberBits;
			Unpack(src.template get_slice<MemberBits>(offset), dst.template bitschema_get<Is>());
		}(),
		...);
}

}  // namespace detail

template <typename T>
auto Pack(const T &val) {
	using U = std::remove_cvref_t<T>;
	constexpr bitschema::ArrayCategory array_cat = bitschema::GetArrayCategory_v<U>;

	static_assert(
		(array_cat == bitschema::ArrayCategory::eBoundedArray ||
		 array_cat == bitschema::ArrayCategory::eScalar),
		"Cannot pack unbounded array or pointer type."
	);

	if constexpr (array_cat == bitschema::ArrayCategory::eBoundedArray) {
		using ArrayTraits = bitschema::GetArrayTraits_t<U>;
		using ScalarType = typename ArrayTraits::scalar_type;
		constexpr size_t FlatSize = ArrayTraits::size;
		const ScalarType *flat_arr = reinterpret_cast<const ScalarType *>(&val);
		return detail::pack_flat_array_helper(flat_arr, std::make_index_sequence<FlatSize>{});
	} else {
		constexpr bitschema::TypeCategory type_cat = bitschema::GetTypeCategory_v<U>;
		static_assert(
			type_cat != bitschema::TypeCategory::eInvalid, "Type must be a valid BitSchema type"
		);

		if constexpr (type_cat == bitschema::TypeCategory::eInt) {
			return val;
		} else if constexpr (type_cat == bitschema::TypeCategory::eEnum) {
			return val.v;
		} else if constexpr (type_cat == bitschema::TypeCategory::eStruct) {
			constexpr size_t num_members = U::bitschema_traits::num_members;
			return detail::pack_struct_helper(val, std::make_index_sequence<num_members>{});
		} else if constexpr (type_cat == bitschema::TypeCategory::eUnion) {
			return val.v;
		}
	}
}

template <size_t SrcBits, bool SrcSigned, typename T>
void Unpack(const Int<SrcBits, SrcSigned> &src, T &dst) {
	using U = std::remove_cvref_t<T>;
	constexpr bitschema::ArrayCategory array_cat = bitschema::GetArrayCategory_v<U>;

	static_assert(
		(array_cat == bitschema::ArrayCategory::eBoundedArray ||
		 array_cat == bitschema::ArrayCategory::eScalar),
		"Cannot unpack to unbounded array or pointer type."
	);

	static_assert(SrcBits == Bits_v<U>, "Source bitwidth must equal destination bitwidth.");

	if constexpr (array_cat == bitschema::ArrayCategory::eBoundedArray) {
		using ArrayTraits = bitschema::GetArrayTraits_t<U>;
		using ScalarType = typename ArrayTraits::scalar_type;
		constexpr size_t FlatSize = ArrayTraits::size;
		ScalarType *flat_arr = reinterpret_cast<ScalarType *>(&dst);
		detail::unpack_flat_array_helper(src, flat_arr, std::make_index_sequence<FlatSize>{});
	} else {
		constexpr bitschema::TypeCategory type_cat = bitschema::GetTypeCategory_v<U>;
		static_assert(
			type_cat != bitschema::TypeCategory::eInvalid, "Type must be a valid BitSchema type"
		);

		if constexpr (type_cat == bitschema::TypeCategory::eInt) {
			dst.Assign(src);
		} else if constexpr (type_cat == bitschema::TypeCategory::eEnum) {
			Unpack(src, dst.v);
		} else if constexpr (type_cat == bitschema::TypeCategory::eStruct) {
			constexpr size_t num_members = U::bitschema_traits::num_members;
			detail::unpack_struct_helper(src, dst, std::make_index_sequence<num_members>{});
		} else if constexpr (type_cat == bitschema::TypeCategory::eUnion) {
			dst.v.Assign(src);
		}
	}
}

template <typename T, size_t SrcBits, bool SrcSigned>
T Unpack(const Int<SrcBits, SrcSigned> &src) {
	T t{};
	Unpack(src, t);
	return t;
}

template <size_t SrcBits, bool SrcSigned, typename T>
void UnpackLoose(const Int<SrcBits, SrcSigned> &src, T &dst) {
	Unpack(src.template get_slice<Bits_v<T>>(0), dst);
}

template <typename T, size_t SrcBits, bool SrcSigned>
T UnpackLoose(const Int<SrcBits, SrcSigned> &src) {
	T t{};
	UnpackLoose(src, t);
	return t;
}

}  // namespace bitschema
