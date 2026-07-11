// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
// C system headers
// C++ standard library headers
#include <cstddef>
#include <type_traits>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

enum class ArrayCategory {
	eBoundedArray,
	eScalar,
	eUnboundedArray,  // includes pointer and array with empty []
};

enum class TypeCategory {
	eInt,
	eStruct,
	eEnum,
	eUnion,
	eInvalid,
};

// Retrieves the ArrayCategory for T (assumes std::remove_cvref_t has been called)
template <typename T>
struct GetArrayCategory {
	static constexpr ArrayCategory value = ArrayCategory::eScalar;
};

template <typename T>
struct GetArrayCategory<T *> {
	static constexpr ArrayCategory value = ArrayCategory::eUnboundedArray;
};

template <typename T, std::size_t N>
struct GetArrayCategory<T[N]> {
	static constexpr ArrayCategory value = ArrayCategory::eBoundedArray;
};

template <typename T>
struct GetArrayCategory<T[]> {
	static constexpr ArrayCategory value = ArrayCategory::eUnboundedArray;
};

template <typename T>
constexpr ArrayCategory GetArrayCategory_v = GetArrayCategory<T>::value;

// Retrieves the TypeCategory for T (assumes std::remove_cvref_t has been called and is eScalar)
template <typename T, typename = void>
struct GetTypeCategory {
	static constexpr TypeCategory value = TypeCategory::eInvalid;
};

template <typename T>
struct GetTypeCategory<T, std::void_t<decltype(T::bitschema_traits::type_category)>> {
	static constexpr TypeCategory value = T::bitschema_traits::type_category;
};

template <typename T>
constexpr TypeCategory GetTypeCategory_v = GetTypeCategory<T>::value;

}  // namespace bitschema
