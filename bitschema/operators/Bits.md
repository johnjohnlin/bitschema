# Bits (`bitschema::operators::Bits`)

Equivalent to `$bits` in SystemVerilog. Queries the bit-width of a BitSchema-compatible type at compile time.

## Public API

```cpp
namespace bitschema {

template <typename T>
constexpr size_t Bits() noexcept;

template <typename T>
constexpr size_t Bits_v = Bits<T>();

} // namespace bitschema
```

## Behavior and Constraints

The behavior of `Bits<T>()` is determined by its `ArrayCategory` and `TypeCategory` (after stripping `cv-ref` qualifiers):

- **Scalar (`ArrayCategory::eScalar`)**: Returns `T::bitschema_traits::num_bits`. Triggers `static_assert` if `T` does not have a valid `bitschema_traits`.
- **BoundedArray (`ArrayCategory::eBoundedArray`)**: Returns the total bit-width of all elements (`num_elements * Bits<ElementType>()`).
- **UnboundedArray (`ArrayCategory::eUnboundedArray`) or Invalid Category**: Triggers a `static_assert` compile error.
