# Int

Supports normal (<=64 bits) and big (>64 bits) integers. This document is left minimal on purpose. Read `.test.cpp` for details.

## Public API

### Template Parameters & Aliases

```cpp
template <size_t num_bits_, bool is_signed_>
class Int;

// Aliases
template <size_t num_bits_>
using UInt = Int<num_bits_, false>;

template <size_t num_bits_>
using SInt = Int<num_bits_, true>;

using Logic = Int<1, false>;
```

### Static constexpr Members

```cpp
static constexpr size_t num_bits = num_bits_;
static constexpr bool is_signed = is_signed_;
static constexpr size_t num_words = (num_bits + 63) / 64;
```
They also have corresponding getter member functions (e.g., `get_num_bits()`, `get_is_signed()`, `get_num_words()`).

### Typedefs

- `stype`: The minimal standard unsigned integer type capable of holding the value. For big integers, it is `uint64_t`. (`S` stands for storage).

### Non-Static Members

The internal data storage `v` is public. A valid state shall only contain `num_bits` bits. `v[0]` is the least significant word (LSW).

```cpp
stype v[num_words];
```

#### Member Functions

- `constexpr void clear_invalid_msb()`: Clears any unused bits in the most significant word (MSW) `v[num_words - 1]`.

##### Slice and Shift

These functions are not limited to unsigned types, but `get_slice` always returns unsigned (`UInt`).

```cpp
template <size_t other_bits, bool other_signed>
void set_slice(const Int<other_bits, other_signed>& src, size_t offset);

template <size_t num_bits_sliced>
UInt<num_bits_sliced> get_slice(size_t offset) const;
```

- Shift is TODO.

#### Constructors

- `Int(stype)`: For big signed integers, sign extension is performed.

---

## Unstable API

### Static constexpr Members

```cpp
static constexpr stype valid_bits_in_msb; // Used by clear_invalid_msb() to mask the MSW
```
