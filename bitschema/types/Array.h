// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
// C system headers
// C++ standard library headers
#include <cstddef>
#include <utility>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

namespace detail {

// Base case: T is not a C-style array
template <typename T, std::size_t... Dims>
struct ArrayTraitsImpl {
	struct type {
		using scalar_type = T;
		using shape = std::integer_sequence<std::size_t, Dims...>;
		static constexpr std::size_t size = (Dims * ... * 1);
	};
};

// Recursive case: T is a C-style bounded array (T_elem[N])
template <typename T, size_t Dim0, std::size_t... Dims>
struct ArrayTraitsImpl<T[Dim0], Dims...> {
	using type = detail::ArrayTraitsImpl<T, Dims..., Dim0>::type;
};

}  // namespace detail

template <typename T>
struct GetArrayTraits;

template <typename T, std::size_t N>
struct GetArrayTraits<T[N]> {
	using type = detail::ArrayTraitsImpl<T[N]>::type;
};

template <typename T>
using GetArrayTraits_t = typename GetArrayTraits<T>::type;

}  // namespace bitschema
