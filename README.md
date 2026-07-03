# BitSchema

A Modern C++ Library for Type-Safe Hardware Data Modeling

BitSchema is a self-contained C++ library that redefines hardware interface data definition. Moving beyond the limitations of SystemC `sc_int`, BitSchema provides a native, type-safe framework for modeling bit-accurate data structures—including nested structs, unions, enums, and arrays—directly within C++.

## Core Features

- **Self-Explanatory Layouts**: Define your hardware registers and data frames using C++17 syntax that serves as its own documentation.
- **Single Source of Truth**: Eliminate the overhead of external DSLs (YAML, CSV) and custom generators. Define your hardware layouts directly in C++ using a familiar, expressive syntax that serves as the definitive specification.
- **Beyond Integers**: While `sc_int` limits you to integers, BitSchema brings the full power of hardware-aware data structures to your C++ codebase.
- **Strict Type System**: `bitschema::Int<bits, sign>` with no implicit conversion, ensuring your hardware specifications are enforced at compile-time.
- **Structural Reflection**: Native support for nested structures, unions, and multi-dimensional arrays, enabling you to model complex RTL interfaces with natural syntax.
- **Full Operator Suite**: Built-in, hardware-centric operations including bit-slicing, concatenation, and seamless pack/unpack transformations.

## Components

All components are under the namespace `bitschema`.

### Types

- [**`Int<bits, sign>`**](file:///home/johnjohnlin/workspace/bitschema/bitschema/types/Int.md): A bit-accurate integer type supporting configurable width and signedness (normal integers $\le$ 64 bits, big integers $>$ 64 bits).
- **Aliases**:
  - `UInt<N>` is defined as `Int<N, false>` (Unsigned integer).
  - `SInt<N>` is defined as `Int<N, true>` (Signed integer).
  - `Logic` is defined as `Int<1, false>` (Single-bit flag).

## Example

To express a SystemVerilog packed struct:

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

In BitSchema, it is expressed as:

```cpp
#include "bitschema/bitschema.hpp"

using namespace bitschema;

BITSCHEMA_ENUM(Status, 2) {
   enum etype {
      eOk = 0b00,
      eFail = 0b01,
      eRetry = 0b10
   };
   BITSCHEMA_ENUM_CTOR(Status)
   BITSCHEMA_ENUM_MEMBERS(eOk, eFail, eRetry)
};

BITSCHEMA_STRUCT(StatusInfo) {
   Int<4> id[2]; // id[1] is MSB, matching SystemVerilog layout
   Int<12> data;
   Status status;

   BITSCHEMA_STRUCT_CTOR(StatusInfo)
   BITSCHEMA_STRUCT_MEMBERS(id, data, status)
};

constexpr unsigned N = Bits<StatusInfo>(); // N = 4*2 + 12 + 2 = 22
```

## Build & Integration

### Developer Build

BitSchema uses standard CMake. To configure and compile:

```bash
cmake -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON build
cmake --build build
```
