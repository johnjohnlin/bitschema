// SPDX-FileCopyrightText: 2026 Yu-Sheng Lin
// SPDX-License-Identifier: BSL-1.0
#pragma once
// direct include
#include "bitschema/types/Int.h"
// C system headers
// C++ standard library headers
#include <cstddef>
// Other libraries' .h files.
// Your project's .h files.

namespace bitschema {

template <size_t... Bits, bool... Signed>
constexpr UInt<(Bits + ...)> Concat(const Int<Bits, Signed> &...args) {
	static_assert(sizeof...(args) > 0, "Concat requires at least one argument");
	UInt<(Bits + ...)> result;
	size_t offset = (Bits + ...);
	((offset -= Bits, result.set_slice(args, offset)), ...);
	return result;
}

template <size_t SrcBits, bool SrcSigned, size_t... Bits, bool... Signed>
constexpr void Unconcat(const Int<SrcBits, SrcSigned> &src, Int<Bits, Signed> &...dests) {
	static_assert(
		(Bits + ... + 0) == SrcBits, "Total bitwidth of destinations must equal source bitwidth"
	);

	size_t offset = SrcBits;
	((offset -= Bits,
	  [&]() {
		  auto slice = src.template get_slice<Bits>(offset);
		  for (size_t i = 0; i < Int<Bits, Signed>::num_words; ++i) {
			  dests.v[i] = slice.v[i];
		  }
	  }()),
	 ...);
}

}  // namespace bitschema
