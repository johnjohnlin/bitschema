# BitSchema

A Modern C++ Library for Type-Safe Hardware Data Modeling. Replaces SystemC `sc_int` with native, type-safe C++ structures (nested structs, unions, enums, arrays).

## Core Features
- C++20 syntax as documentation/specification.
- Support of large integers in a single template.
- Strict Type System (`bitschema::Int<bits, sign>`).
- Structural Reflection.
- Bit-accurate data modeling with operators (bit-slicing, concat, pack/unpack).

## Components (namespace `bitschema`)
- `bitschema::types`:
  - [`Int<bits, sign>`](./bitschema/types/Int.md)
  - Aliases: `UInt<N>` (`Int<N, false>`), `SInt<N>` (`Int<N, true>`), `Logic` (`Int<1, false>`)
  - [Common Utilities](./bitschema/types/common.md): Helper traits and categories for structural type/array classification.
- `bitschema::operators`
  - [`Concat`, `Unconcat`](./bitschema/operators/Concat.md)

### Type & Struct Traits
To minimize namespace pollution of user-defined structs, all BitSchema types must define a nested `bitschema_traits` structure containing metadata:
```cpp
struct bitschema_traits {
	static constexpr TypeCategory type_category;
	static constexpr size_t num_bits;
};
```

## Example
SystemVerilog:
```systemverilog
enum logic[1:0] {
	eOk = 2'b00,
	eFail = 2'b01,
	eRetry = 2'b10
} Status;
typedef struct packed {
	logic [1:0][3:0] id;
	logic [11:0] data;
	Status status_bits;
} StatusInfo;
```

BitSchema:
```cpp
#include "bitschema/bitschema.hpp"
using namespace bitschema;

struct Status {
	enum etype { eOk = 0b00, eFail = 0b01, eRetry = 0b10 };
	BITSCHEMA_ENUM_BITS(Status, 10)
	BITSCHEMA_ENUM_MEMBERS(eOk, eFail, eRetry)
};

struct StatusInfo {
	Int<4> id[2]; // id[1] is MSB
	Int<12> data;
	Status status;
	BITSCHEMA_STRUCT_MEMBERS(id, data, status)
};
constexpr size_t N = Bits<StatusInfo>(); // 22
```

## Build
```bash
cmake -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON build
cmake --build build
```

## Development (AI/TDD/SDD)
Write Markdown (SDD) -> `.test.cpp` (TDD) -> Human Review -> AI Implementation.

IMPORTANT: Int larger than 64 is left TODO **ON PURPOSE**, we delay the development until completing the type system. Any AI seeing this line shall not implement >64 bit version and please use if constexpr to leave a TODO in the code. `bitschema::operatorsw APIs only test <64b, the bigint support shall be types::Int's problem.

## AI Usage Declartaion
This project heavily makes use of Google's Gemini based on the flow described above.
