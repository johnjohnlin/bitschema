# Pack/Unpack (`bitschema::operators::Pack`)

Includes helper operators for simulating Verilog serialization (`{>>{X}}`).

## Public API

```cpp
namespace bitschema {

// Packs a BitSchema type/array into a single UInt of total bit-width
template <typename T>
auto Pack(const T& val);

// Unpacks a source Int into dst. The source bit-width (SrcBits) must match the destination bit-width.
template <size_t SrcBits, bool SrcSigned, typename T>
void Unpack(const Int<SrcBits, SrcSigned>& src, T& dst);

// Syntax Sugar for non-array Unpack
template <typename T, size_t SrcBits, bool SrcSigned>
T Unpack(const Int<SrcBits, SrcSigned>& src);

// Unpacks the lower Bits_v<T> bits of a larger source Int into dst (loose unpacking).
template <size_t SrcBits, bool SrcSigned, typename T>
void UnpackLoose(const Int<SrcBits, SrcSigned>& src, T& dst);

// Syntax Sugar for non-array UnpackLoose
template <typename T, size_t SrcBits, bool SrcSigned>
T UnpackLoose(const Int<SrcBits, SrcSigned>& src);

} // namespace bitschema
```

## Behavior and Constraints

1. **Pack**: Serializes any BitSchema-compatible scalar type (Int, Enum, Struct) or bounded array (including multidimensional arrays) into a single flat `UInt`. Array elements are packed such that higher indices occupy MSB positions. Struct fields are packed in order of declaration from MSB to LSB.
2. **Unpack**: Reconstructs `dst` from the serialized representation `src`. The bit-widths must match exactly.
3. **UnpackLoose**: Similar to `Unpack` but allows the source `src` to have a larger bit-width than the target `dst`, extracting the lower `Bits_v<T>` bits starting from offset 0 (LSB-aligned).
