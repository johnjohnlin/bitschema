# Union (User-defined Unions)

To support modeling of hardware union overlays and multi-format data structures (such as instruction payloads, register overlays, and multiplexed data formats), BitSchema allows user-defined unions to be registered as first-class, type-safe components. This is achieved by declaring candidate member fields inside a nested struct named `utype`, followed by the `BITSCHEMA_UNION_MEMBERS` macro to inject storage, member access proxies, and reflection metadata.

`Union.h` does not provide any public standalone classes or functions and is purely macro-based.

The BitSchema Union facilities are designed to tightly integrate with the `Pack.h` facilities for serialization and deserialization.

## Macro Interface

To define a BitSchema-compatible union, the wrapper struct must declare a nested struct named `utype` containing candidate member declarations, and call the following macros:

```cpp
BITSCHEMA_UNION_MEMBERS(member1, member2, ...)

// Optional helper macro for compile-time validation:
BITSCHEMA_UNION_SAME_SIZE
```

### Constraints
- The wrapper struct must declare a nested struct named `utype` containing member fields (e.g., `Int<N>`, registered structs, enums, unions, or C-style arrays of such types).
- Every member passed to `BITSCHEMA_UNION_MEMBERS(...)` must match a field declared in `utype`.
- Members must be listed in the exact order they are declared in `utype`.
- Storage `v` for the union is sized according to `num_bits`, which is the maximum bitwidth among all declared members in `utype`. `v` is the only storage member.
- `min_member_bits` represents the minimum bitwidth among all declared members in `utype`.

---

## Injected Members & Storage

When `BITSCHEMA_UNION_MEMBERS(member1, member2, ...)` is called inside a wrapper struct `U`, the following public storage, member proxies, and reflection traits are injected:

### Public Member Typedefs & Storage

```cpp
using itype = bitschema::UInt<num_bits, false>;  // Backing BitSchema unsigned Int type
itype v;                                        // Backing storage variable holding union bits
```

### Member Accessors & Proxies

Calling `u.member_name()` returns an accessor proxy bound to `v` with `member_name`'s bitwidth:

```cpp
MyUnion my_union;
auto proxy = my_union.member_name();
```

The member proxy provides `encode` and `decode` operations to pack and unpack structured data to and from the backing storage `v`:

```cpp
// Unpack/decode backing union bits into a value of the member's type
auto t = proxy.decode();  // Valid for scalar (non-array) types
SomeType t;
proxy.decode(t);         // Valid for all types (including arrays)

// Pack/encode a value of the member's type into backing union bits
t.xxx = 100;
proxy.encode(t);
```

Syntactic sugar is provided for concise access:

```cpp
// Function call operator () is an alias for decode()
auto t = proxy();

// Assignment operator = is an alias for encode()
proxy = t;
```

---

## Reflection Traits (`bitschema_traits`)

A nested struct containing design-time metadata about the Union layout and member bitwidths:

```cpp
struct bitschema_traits {
	static constexpr TypeCategory type_category = TypeCategory::eUnion;
	static constexpr size_t num_members = <number of macro arguments>;
	static constexpr size_t min_member_bits = <minimum bitwidth of all members>;
	static constexpr size_t num_bits = <maximum bitwidth of all members>;
	using itype = bitschema::UInt<num_bits, false>;  // Backing BitSchema Int type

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

## Unstable API (Internal Use)

- `static constexpr size_t min_member_bits`: the minimum bitwidth among all members.

---

## Example

```cpp
#include "bitschema/bitschema.hpp"

using namespace bitschema;

struct StatusInfo {
	struct utype {
		Int<4> id[3];   // Member 0: 12 bits total (4 bits x 3)
		Int<12> data;   // Member 1: 12 bits
	};

	BITSCHEMA_UNION_MEMBERS(id, data)

	// Optional checks:

	// Verify all members share identical bitwidth
	BITSCHEMA_UNION_SAME_SIZE // Equivalent to static_assert(num_bits == min_member_bits);

	// If you want to check the union fits into some width, e.g., your packet size, just use static_assert:
	static_assert(num_bits <= MY_PACKET_SIZE);
};

// Compile-time reflection queries:
static_assert(StatusInfo::bitschema_traits::type_category == TypeCategory::eUnion);
static_assert(StatusInfo::bitschema_traits::num_members == 2);
static_assert(StatusInfo::bitschema_traits::num_bits == 12);
static_assert(StatusInfo::bitschema_traits::min_member_bits == 12);

// Usage example:
void demo() {
	StatusInfo u;
	Int<12> val = 0xABC;

	// Pack value into union using member proxy encode
	u.data().encode(val);

	// Unpack value from union using member proxy decode
	Int<4> id_arr[3];
	u.id().decode(id_arr);
}
```