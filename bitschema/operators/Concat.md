# Concat (`bitschema::operators::Concat`)

Includes helper operators for simulating Verilog brace concatenation (`{b, c, d}`).

## Public API

```cpp
template <size_t... Bits, bool... Signed>
constexpr UInt<(Bits + ...)> Concat(const Int<Bits, Signed>&... args);

template <size_t SrcBits, bool SrcSigned, size_t... Bits, bool... Signed>
constexpr void Unconcat(const Int<SrcBits, SrcSigned>& src, Int<Bits, Signed>&... dests);
```

### Constraints & Rules
- **Concat**: Packs multiple `Int` inputs from MSB (first parameter) to LSB (last parameter) into a single `UInt`.
- **Unconcat**: Unpacks `src` into destination `Int` references from MSB to LSB. The sum of the destinations' bitwidths must equal `SrcBits` (checked via `static_assert`).

---
## Example

```cpp
using namespace bitschema;
UInt<4> a(0b1010);
UInt<2> b(0b01);
UInt<3> c(0b111);

// Concat
UInt<9> res = Concat(a, b, c); // 0b101001111

// Unconcat
Unconcat(res, a, b, c);
```
