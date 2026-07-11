# Common Type Utilities

Core type categories, classification traits, and helper utilities.

## Public API

The APIs in `common.h` are the foundation of BitSchema and are mainly targeted for internal use. The APIs do not guarantee robust error proofing for invalid inputs outside of the documented assumptions.

### ArrayCategory

An enum class representing the array category of a type:

```cpp
namespace bitschema {

enum class ArrayCategory {
	eBoundedArray,
	eScalar,
	eUnboundedArray,  // includes pointers and arrays with empty []
};

} // namespace bitschema
```

### TypeCategory

An enum class representing the structural category of a BitSchema-compatible type:

```cpp
namespace bitschema {

enum class TypeCategory {
	eInt,
	eStruct,
	eEnum,
	eUnion,
	eInvalid,
};

} // namespace bitschema
```

### Type Trait Helpers

```cpp
namespace bitschema {

// Retrieves the ArrayCategory for T (requirement: must call std::remove_cvref).
template <typename T>
struct GetArrayCategory;

template <typename T>
constexpr ArrayCategory GetArrayCategory_v = GetArrayCategory<T>::value;

// Retrieves the TypeCategory for T (requirement: GetArrayCategory_v<T> is eScalar).
template <typename T>
struct GetTypeCategory;

template <typename T>
constexpr TypeCategory GetTypeCategory_v = GetTypeCategory<T>::value;

} // namespace bitschema
```

### Behavior of `GetArrayCategory_v<T>`

1. If the unqualified type is a bounded C-style array (e.g., `U[100][8]`), returns `ArrayCategory::eBoundedArray`.
2. If the unqualified type is a pointer (e.g., `U*`) or an unbounded C-style array (e.g., `U[][5]`), returns `ArrayCategory::eUnboundedArray`.
3. Otherwise, returns `ArrayCategory::eScalar`.

### Behavior of `GetTypeCategory_v<T>`

1. **Precondition**: `GetArrayCategory_v<T>` must be `ArrayCategory::eScalar`. If not, the behavior is unspecified.
2. If the unqualified type has a nested class/struct `bitschema_traits` containing a `constexpr static bitschema::TypeCategory type_category;` member, returns its value.
3. Otherwise, returns `TypeCategory::eInvalid`.

### Example Usage

```cpp
template <typename T>
void DoSomething() {
	using U = std::remove_cvref_t<T>;

	constexpr bitschema::ArrayCategory array_cat = bitschema::GetArrayCategory_v<U>;

	if constexpr (array_cat == bitschema::ArrayCategory::eBoundedArray) {
		// Handle C-style bounded array
	} else if constexpr (array_cat == bitschema::ArrayCategory::eScalar) {
		constexpr bitschema::TypeCategory type_cat = bitschema::GetTypeCategory_v<U>;
		if constexpr (type_cat == bitschema::TypeCategory::eInt) {
			// Handle Int type
		} else if constexpr (type_cat == bitschema::TypeCategory::eStruct) {
			// Handle BitSchema Struct
		}
	}
}
```
