# Struct (User-defined Structures)

To support modeling of complex hardware structures with nesting, BitSchema allows user-defined structs to be registered as first-class type-safe components. This is achieved by declaring the struct members and appending the `BITSCHEMA_STRUCT_MEMBERS` macro.

`Struct.h` does not provide any public classes or functions and is purely macro.

## Macro Interface

```cpp
#define BITSCHEMA_STRUCT_MEMBERS(...)
```

Declaring this macro at the end of a struct body automatically injects necessary traits, reflection metadata, and tuple-like member accessors.

### Constraints
- Every member passed to `BITSCHEMA_STRUCT_MEMBERS` must be a valid BitSchema type (e.g., `Int<N>`, another registered struct/enum/union, or a bounded C-style array of such types).
- Members must be listed in the exact order they are declared in the struct.

---

## Injected Members & Traits

When `BITSCHEMA_STRUCT_MEMBERS(member1, member2, ...)` is called inside a struct `S`, it generates the following public API:

### Member Accessors

Allows tuple-like compile-time index-based access to members.

```cpp
template <size_t I>
constexpr decltype(auto) bitschema_get() noexcept;

template <size_t I>
constexpr decltype(auto) bitschema_get() const noexcept;
```

### Reflection Traits (`bitschema_traits`)

A nested struct containing design-time metadata about the structure layout.

```cpp
struct bitschema_traits {
	static constexpr TypeCategory type_category = TypeCategory::eStruct;
	static constexpr size_t num_members = <number of macro arguments>;
	static constexpr size_t num_bits = <sum of bitwidths of all members>;

	// Enum mapping member names to compile-time indices
	struct idx_of {
		enum : size_t {
			member1 = 0,
			member2 = 1,
			// ...
		};
	};

	// Compile-time names of members
	static constexpr std::string_view names[num_members] = {
		"member1", "member2", ...
	};
};
```

---

## Example

```cpp
#include "bitschema/bitschema.hpp"

struct StatusInfo {
	Int<4> id[2];
	Int<12> data;
	Status status;

	BITSCHEMA_STRUCT_MEMBERS(id, data, status)
};

// Compile-time reflection queries:
static_assert(StatusInfo::bitschema_traits::num_members == 3);
static_assert(StatusInfo::bitschema_traits::idx_of::data == 1);
static_assert(StatusInfo::bitschema_traits::member_bits[1] == 12);
static_assert(StatusInfo::bitschema_traits::member_offsets[1] == 2); // status is at offset 0 (2 bits)
```
