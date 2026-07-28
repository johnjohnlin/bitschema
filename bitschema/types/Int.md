# Int (`bitschema::types::Int`)

Supports integers up to 64 bits (big integers >64 bits WIP). See `.test.cpp` for details.

## Public API

```cpp
template <size_t num_bits_, bool is_signed_> class Int;
template <size_t N> using UInt = Int<N, false>;
template <size_t N> using SInt = Int<N, true>;
using Logic = Int<1, false>;
```

### Static Constexpr & Getters
- `num_bits`, `is_signed`, `num_words`, `is_bigint`
- `get_num_bits()`, `get_is_signed()`, `get_num_words()`

### Typedefs
- `stype`: Minimal standard unsigned int for storage (`uint64_t` for big ints).

### Storage
- `stype v[num_words]`: Public internal data. `v[0]` is LSW. Contains only `num_bits` valid bits.

### Member Functions
- `constexpr void clear_invalid_msb()`: Clears unused bits in MSW `v[num_words - 1]`.
- `template <size_t other_bits, bool other_signed> void set_slice(const Int<other_bits, other_signed>& src, size_t offset);`
- `template <size_t other_bits> auto get_slice(size_t offset) const;`: Extracts `other_bits` starting from `offset`. Returns a `UInt<other_bits>`.
- `void clear_slice(size_t num_bits_to_clear, size_t offset);`

### Constructors
- `Int(stype)`: Performs sign extension for big signed integers.

---
## Unstable API (Internal Use)

- `static constexpr stype valid_bits_in_msb`: Mask for MSW.
- `template <size_t OB, bool OS> void set_slice_cleared(const Int<OB, OS>& src, size_t offset)`: Like `set_slice` but assumes target bits are 0. `set_slice` calls `clear_slice` then `set_slice_cleared`.
