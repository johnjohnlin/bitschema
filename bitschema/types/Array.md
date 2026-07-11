# Array (`bitschema::types`)

BitSchema models array structures using native C-style arrays (e.g., `Int<8>[10]`). The array utility traits are independent of the core schema logic and provide a way to inspect the dimensions and underlying types of multi-dimensional arrays at compile time.

The APIs in `Array.h` are mainly targeted for internal use. The APIs do not guarantee robust error proofing for invalid inputs outside of the documented assumptions.

## Public API

Array only has one function returning a type.

```cpp
namespace bitschema {

template <typename T> struct GetArrayTraits;
also GetArrayTraits_t;

} // namespace bitschema
```

### Constraints & Assumptions
- **CV-Ref Qualifiers**: The template argument `T` must have all cv-qualifiers and reference qualifiers removed (e.g., via `std::remove_cvref_t<T>`).
- The API is only valid when `GetArrayTraits` is `eBoundedArray`.

---

## Member Types & Constants

For a given type `T`, `typename GetArrayTraits<T>::type` (or `GetArrayTraits<T>`) exposes the following members:

### `scalar_type`
- **Type**: `typename GetArrayTraits<T>::scalar_type`
- **Description**: The leaf element type of the C-style array (stripped of all array dimensions).

### `shape`
- **Type**: `typename GetArrayTraits<T>::shape`
- **Description**: A type alias for `std::integer_sequence<std::size_t, Dimensions...>`, where `Dimensions...` represents the size of each dimension of the C-style array from outermost to innermost. You can call its `.size()` to obtain the number of dimensions.

### `size`
- **Value**: `static constexpr std::size_t size`
- **Description**: The total number of leaf elements in the array (the product of all dimensions).
