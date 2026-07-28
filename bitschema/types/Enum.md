# Enum (User-defined Enums)

To support modeling of hardware enums (e.g., control states, status codes, and instruction opcodes), BitSchema allows user-defined enums to be registered as first-class, type-safe components. This is achieved by declaring an unscoped enum `etype` inside a struct, followed by the BitSchema enum macros to inject storage, constructors, operators, and reflection metadata.

`Enum.h` does not provide any public classes or functions and is purely macro-based.

## Macro Interface

To define a BitSchema-compatible enum, the wrapper struct must declare **an unscoped enum named `etype`** and call the following macros:

```cpp
BITSCHEMA_ENUM_BITS(E, num_bits)
// Alternative of above for custom BitSchema integer types:
BITSCHEMA_ENUM_TYPE(E, itype)

BITSCHEMA_ENUM_MEMBERS(member1, member2, ...)
```

### Constraints
- The wrapper struct must contain an unscoped enum named `etype` (typed or untyped). Because it is unscoped, its values are nested in the wrapper struct's scope (e.g., `Status::eOk`).
- The macro `BITSCHEMA_ENUM_BITS(E, N)` defines the underlying BitSchema integer type as `UInt<N>`. If a custom underlying type is needed (e.g., signed representation `SInt<N>`), use `BITSCHEMA_ENUM_TYPE(E, T)` instead.
- The members passed to `BITSCHEMA_ENUM_MEMBERS` must match the enum values declared in `etype`.

---

## Injected Members & Traits

When `BITSCHEMA_ENUM_TYPE(E, T)` (or `BITSCHEMA_ENUM_BITS(E, N)`) and `BITSCHEMA_ENUM_MEMBERS(...)` are called inside a wrapper struct `E`, the following members and traits are injected:

### Public Member Typedefs & Storage

```cpp
using itype = T;  // Underlying BitSchema Int type
itype v;          // The backing storage variable
```

### Constructors & Assignment Operators

```cpp
E() noexcept = default;
E(etype val) noexcept;
explicit E(itype val) noexcept;
E& operator=(etype val) noexcept;
E& operator=(itype val) noexcept;
```

Note: directly assigning an integer to an enum is forbidden, but you can assign arbitrary or invalid values through assigning the underlying `v`.

```cpp
E e;
// e = 100; // compilation error
e.v = 100;
```

### Comparison Operators

Provides equality and inequality operators between the wrapper type `E`, the enum constants `etype`, and the underlying BitSchema representation `itype`:

```cpp
bool operator==(const E& rhs) = default;
bool operator!=(const E& rhs) = default;
bool operator==(etype val) const noexcept;
bool operator!=(etype val) const noexcept;
bool operator==(itype val) const noexcept;
bool operator!=(itype val) const noexcept;
```

### String Conversion Utilities

```cpp
// Returns the string view representation of the current enum value
const std::string to_string() const noexcept;
```

The conversion returns a string representing the matching enum member(s).

- **1 Match**: Returns the exact member name (e.g., `"A"`).
- **2 to 3 Matches**: Returns matching members separated by a slash (e.g., `"A/B"` or `"A/B/C"`).
- **>3 Matches**: Returns the first three matches followed by an ellipsis (e.g., `"A/B/C/..."`).
- **0 Matches**: Returns `"BITSCHEMA_INVALID_ENUM"`.

---

## Reflection Traits (`bitschema_traits`)

A nested structure containing design-time metadata about the Enum values and names.

```cpp
struct bitschema_traits {
	static constexpr TypeCategory type_category = TypeCategory::eEnum;
	static constexpr std::size_t num_members = <number of macro arguments>;
	static constexpr std::size_t num_bits = itype::num_bits;

	// Enum mapping member names to compile-time indices
	struct idx_of {
		enum : std::size_t {
			member1 = 0,
			member2 = 1,
			// ...
		};
	};

	// Compile-time names of members
	static constexpr std::string_view names[num_members] = {
		"member1", "member2", ...
	};

	// Mapping of member values as constants
	// X is uint64_t or int64_t based on the sign of wrapped etype
	static constexpr X enum_values[num_members] = {
		etype::member1, etype::member2, ...
	};
};
```

---

## Example

```cpp
struct Status {
	enum etype { eOk = 0b00, eFail = 0b01, eRetry = 0b10 };
	BITSCHEMA_ENUM_BITS(Status, 2)
	BITSCHEMA_ENUM_MEMBERS(eOk, eFail, eRetry)
};
```
