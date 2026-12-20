# JSON (`stimela::json`)

**Header:** `<stimela/json.hpp>`

The `stimela::json` namespace provides classes and functions for representing, manipulating, parsing, and serializing JSON data. It depends on `<stimela/standard.hpp>`, `<stimela/string.hpp>`, `<stimela/array.hpp>`, `<stimela/map.hpp>`, and `<stimela/error.hpp>`.

To include the module:

```cpp
#include <stimela/json.hpp>

```

### Usage Example

The following example constructs a JSON object, serializes it to a formatted string, and parses a JSON string back into a `stimela::json::value`:

```cpp
#include <stimela/json.hpp>

stimela::json::object user;
user.set("name", "Ada");
user.set("active", true);
user.set("scores", stimela::json::array{ 10, 20, 30 });

stimela::string pretty = user.stringify(2);
stimela::json::value parsed = stimela::json::parse(pretty);

if (parsed.is_object()) {
    stimela::string name = parsed.as_object().get("name").as_string();
}

```

---

## Class: `stimela::json::value`

A `<value>` object is a tagged-union wrapper capable of holding any JSON data type: `null`, `boolean`, `number`, `string`, `array`, or `object`. All specialized JSON type classes (`null`, `boolean`, `number`, `string`, `array`, `object`) extend `<value>` and are declared as friends of the class.

### Constructors & Destructor

#### `value()`

Creates a `<value>` initialized to `null` (`m_boolean = false`, `m_number = 0.0`, `m_array = nullptr`, `m_object = nullptr`).

#### `value(val)`

Overloaded value constructors for primitive and container types:

* `val` `<const bool>` Initializes a `boolean` value.
* `val` `<const int>` | `<const int64_t>` | `<const uint64_t>` | `<const double>` Initializes a `number` value (stored internally as `double`).
* `val` `<const char*>` | `<const stimela::string&>` Initializes a `string` value.
* `val` `<const stimela::array<value>&>` Initializes an `array` value by deep-copying the input array onto the heap.
* `val` `<const stimela::map<stimela::string, value>&>` Initializes an `object` value by deep-copying the input map onto the heap.



#### `value(other)`

* `other` `<const value&>` | `<value&&>` Copy or move constructor. Copy construction deep-copies `m_array` or `m_object` if non-null. Move construction transfers ownership of internal resources and resets `other` to `null`.



#### `virtual ~value()`

Frees any heap-allocated `m_array` or `m_object` and sets both pointers to `nullptr`.

### Type-Checking Methods

#### `value.is_null()`

* Returns: `<bool>`



Returns `true` if the stored JSON type is `null`.

#### `value.is_boolean()`

* Returns: `<bool>`



Returns `true` if the stored JSON type is `boolean`.

#### `value.is_number()`

* Returns: `<bool>`



Returns `true` if the stored JSON type is `number`.

#### `value.is_string()`

* Returns: `<bool>`



Returns `true` if the stored JSON type is `string`.

#### `value.is_array()`

* Returns: `<bool>`



Returns `true` if the stored JSON type is `array`.

#### `value.is_object()`

* Returns: `<bool>`



Returns `true` if the stored JSON type is `object`.

### Conversion Methods

Each conversion method checks the underlying type and throws a `stimela::error` with type `"TypeError"` if the stored value does not match.

#### `value.as_boolean()`

* Returns: `<bool>`



Returns the stored boolean value. Throws `"TypeError"` (`"JSON value is not a boolean"`) if the value is not a boolean.

#### `value.as_number()`

* Returns: `<double>`



Returns the stored numeric value. Throws `"TypeError"` (`"JSON value is not a number"`) if the value is not a number.

#### `value.as_string()`

* Returns: `<stimela::string>`



Returns a copy of the stored string value. Throws `"TypeError"` (`"JSON value is not a string"`) if the value is not a string.

#### `value.as_array()`

* Returns: `<stimela::array<value>&>`



Returns a reference to the underlying array. Allocates an empty array if `m_array` is `nullptr`. Throws `"TypeError"` (`"JSON value is not an array"`) if the value is not an array.

#### `value.as_object()`

* Returns: `<stimela::map<stimela::string, value>&>`



Returns a reference to the underlying key-value map. Allocates an empty map if `m_object` is `nullptr`. Throws `"TypeError"` (`"JSON value is not an object"`) if the value is not an object.

### Serialization

#### `virtual value.stringify(space)`

* `space` `<const size_t>` Number of spaces to use for indentation. Values greater than `10` are clamped to `10`. Passing `0` produces compact output with no newlines or indentation.
* Returns: `<stimela::string>`



Serializes the value and all nested elements into a JSON string using an explicit heap-allocated frame stack (iterative, non-recursive) to avoid call-stack overflow on deeply nested structures.

* `NaN` and `Infinity` numbers are serialized as `"null"`.
* Strings and object keys escape `"`, `\`, `\b`, `\f`, `\n`, `\r`, `\t`, and control characters below `0x20` (as `\u00xx`).
* Any exception thrown during traversal cleans up all remaining stack frames before rethrowing.



### Operators

#### `value.operator=(other)`

* `other` `<const value&>` | `<value&&>`
* Returns: `<value&>`



Copy or move assignment operator. Self-assignment is safely ignored. Copy assignment provides exception safety by allocating the new `m_array` or `m_object` before deleting the existing one.

#### `value.operator==(other)`

* `other` `<const value&>`
* Returns: `<bool>`



Returns `true` if both values have the same JSON type and equal underlying data. Empty or `nullptr` arrays and objects are treated as equal to each other.

#### `value.operator!=(other)`

* `other` `<const value&>`
* Returns: `<bool>`



Returns the negation of `operator==`.

---

## Class: `stimela::json::null`

* Extends: `<stimela::json::value>`



Represents a JSON `null` value.

### Constructors & Destructor

* `null()` — Constructs a `null` value.
* `null(const value& other)` — Constructs from a `<value>`. Throws `stimela::error("TypeError", "JSON value is not null")` if `other` is not `null`.
* `null(const null& other)` / `null(null&& other)` — Copy and move constructors (no-op).
* `~null()` — Destructor.



### Methods & Operators

#### `null.stringify(space)`

* `space` `<const size_t>` Unused.
* Returns: `<stimela::string>` Always returns `"null"`.



#### `operator=(other)` / `operator==(other)` / `operator!=(other)`

* `operator=` (copy and move) returns `*this` without modifying state.
* `operator==` always returns `true`.
* `operator!=` always returns `false`.



---

## Class: `stimela::json::boolean`

* Extends: `<stimela::json::value>`



Represents a JSON boolean (`true` or `false`).

### Constructors & Destructor

* `boolean()` — Constructs a `boolean` initialized to `false`.
* `boolean(const bool val)` — Constructs a `boolean` initialized to `val`.
* `boolean(const value& other)` — Constructs from a `<value>`. Throws `stimela::error("TypeError", "JSON value is not a boolean")` if `other` is not a boolean.
* `boolean(const boolean& other)` — Copy constructor.
* `boolean(boolean&& other)` — Move constructor; resets `other` to `false`.
* `~boolean()` — Destructor.



### Methods & Operators

#### `boolean.get()`

* Returns: `<bool>` The stored boolean value.



#### `boolean.set(val)`

* `val` `<const bool>` The new boolean value.



#### `boolean.operator bool()`

* Returns: `<bool>` Implicit conversion to `bool`.



#### `boolean.stringify(space)`

* `space` `<const size_t>` Unused.
* Returns: `<stimela::string>` Returns `"true"` or `"false"`.



#### `operator=(other)` / `operator==(other)` / `operator!=(other)`

* Copy and move assignment copy `m_boolean` (move resets `other.m_boolean` to `false`).
* Equality operators compare `m_boolean` values.



---

## Class: `stimela::json::number`

* Extends: `<stimela::json::value>`



Represents a JSON number stored internally as an IEEE 754 `double`.

### Constructors & Destructor

* `number()` — Constructs a `number` initialized to `0.0`.
* `number(const int val)` / `number(const int64_t val)` / `number(const uint64_t val)` / `number(const double val)` — Constructs a `number` from the given numeric value.
* `number(const value& other)` — Constructs from a `<value>`. Throws `stimela::error("TypeError", "JSON value is not a number")` if `other` is not a number.
* `number(const number& other)` — Copy constructor.
* `number(number&& other)` — Move constructor; resets `other` to `0.0`.
* `~number()` — Destructor.



### Methods & Operators

#### `number.get()`

* Returns: `<double>` The stored numeric value.



#### `number.set(val)`

* `val` `<const double>` The new numeric value.



#### `number.operator double()`

* Returns: `<double>` Implicit conversion to `double`.



#### `number.stringify(space)`

* `space` `<const size_t>` Unused.
* Returns: `<stimela::string>`



Formats the number as a JSON string. `NaN` and `Infinity` produce `"null"`, exact `0.0` produces `"0"`, exact integers below $2^{53}$ (`9007199254740992.0`) are printed without a fractional part, and other values use fixed-point notation for exponents in `[-6, 21)` or scientific notation otherwise.

#### `operator=(other)` / `operator==(other)` / `operator!=(other)`

* Copy and move assignment copy `m_number` (move resets `other.m_number` to `0.0`).
* Equality operators compare `m_number` values.



---

## Class: `stimela::json::string`

* Extends: `<stimela::json::value>`



Represents a JSON string backed by `stimela::string`.

### Constructors & Destructor

* `string()` — Constructs an empty JSON string.
* `string(const char* val)` / `string(const stimela::string& val)` — Constructs from a C-string or `stimela::string`.
* `string(const value& other)` — Constructs from a `<value>`. Throws `stimela::error("TypeError", "JSON value is not a string")` if `other` is not a string.
* `string(const string& other)` — Copy constructor.
* `string(string&& other)` — Move constructor; resets `other` to an empty `stimela::string`.
* `~string()` — Destructor.



### Methods & Operators

#### `string.get()`

* Returns: `<stimela::string>` A copy of the stored string.



#### `string.set(val)`

* `val` `<const stimela::string&>` The new string value.



#### `string.size()`

* Returns: `<size_t>` The length of the underlying string.



#### `string.operator stimela::string()`

* Returns: `<stimela::string>` Implicit conversion to `stimela::string`.



#### `string.stringify(space)`

* `space` `<const size_t>` Unused.
* Returns: `<stimela::string>` Returns the string wrapped in double quotes with special characters and control characters (`< 0x20`) escaped.



#### `operator=(other)` / `operator==(other)` / `operator!=(other)`

* Copy and move assignment update `m_string` (move resets `other.m_string` to empty).
* Equality operators compare `m_string` values.



---

## Class: `stimela::json::array`

* Extends: `<stimela::json::value>`



Represents an ordered JSON array backed by `stimela::array<value>`.

### Constructors & Destructor

* `array()` — Constructs an empty JSON array.
* `array(const stimela::array<value>& val)` — Constructs by copying an existing `stimela::array<value>`.
* `array(const std::initializer_list<value>& initializer_list)` — Constructs from a brace-enclosed initializer list.
* `array(const value& other)` — Constructs from a `<value>`. Throws `stimela::error("TypeError", "JSON value is not an array")` if `other` is not an array.
* `array(const array& other)` — Copy constructor (deep copy).
* `array(array&& other)` — Move constructor; transfers pointer ownership and sets `other.m_array` to `nullptr`.
* `~array()` — Destructor.



### Methods & Operators

#### `array.length()`

* Returns: `<size_t>` The number of elements in the array (`0` if `m_array` is `nullptr`).



#### `array.push(val)`

* `val` `<const value&>` The element to append.



Appends `val` to the end of the array, allocating `m_array` if needed.

#### `array.pop()`

* Returns: `<value>`



Removes and returns the last element of the array. Returns a `null` `<value>` if the array is empty or unallocated.

#### `array.at(index)`

* `index` `<const size_t>` Zero-based index of the element.
* Returns: `<value>`



Returns a copy of the element at `index`, or a `null` `<value>` if `index` is out of bounds or `m_array` is `nullptr`.

#### `array.clear()`

Sets the array length to `0` if allocated.

#### `array.get()`

* Returns: `<stimela::array<value>&>`



Returns a reference to the underlying `stimela::array<value>`, allocating an empty array if `m_array` is `nullptr`.

#### `array.operator[](index)`

* `index` `<const size_t>` Zero-based index.
* Returns: `<value&>`



Returns a mutable reference to the element at `index`. Throws `stimela::error("RangeError", "JSON array index out of bounds")` if `m_array` is `nullptr` or `index >= length()`.

#### `array.stringify(space)`

* `space` `<const size_t>` Indentation width (clamped to `10`).
* Returns: `<stimela::string>` Delegates to `value::stringify(space)`.



#### `operator=(other)` / `operator==(other)` / `operator!=(other)`

* Copy assignment allocates the copy before deleting the previous `m_array`; move assignment transfers ownership.
* Equality operators compare array lengths and elements.



---

## Class: `stimela::json::object`

* Extends: `<stimela::json::value>`



Represents a JSON object (key-value map) backed by `stimela::map<stimela::string, value>`.

### Constructors & Destructor

* `object()` — Constructs an empty JSON object.
* `object(const stimela::map<stimela::string, value>& val)` — Constructs by copying an existing map.
* `object(const std::initializer_list<stimela::pair<stimela::string, value>>& initializer_list)` — Constructs from a brace-enclosed list of key-value pairs.
* `object(const value& other)` — Constructs from a `<value>`. Throws `stimela::error("TypeError", "JSON value is not an object")` if `other` is not an object.
* `object(const object& other)` — Copy constructor (deep copy).
* `object(object&& other)` — Move constructor; transfers pointer ownership and sets `other.m_object` to `nullptr`.
* `~object()` — Destructor.



### Methods & Operators

#### `object.size()`

* Returns: `<size_t>` The number of key-value pairs (`0` if `m_object` is `nullptr`).



#### `object.has(key)`

* `key` `<const stimela::string&>`
* Returns: `<bool>` Returns `true` if `key` exists in the object.



#### `object.get(key)`

* `key` `<const stimela::string&>`
* Returns: `<value>` Returns the value associated with `key`, or a `null` `<value>` if `m_object` is `nullptr`.



#### `object.set(key, val)`

* `key` `<const stimela::string&>`
* `val` `<const value&>`



Inserts or updates `key` with `val`, allocating `m_object` if needed.

#### `object.remove(key)`

* `key` `<const stimela::string&>`
* Returns: `<bool>` Removes `key` from the object and returns the result from the underlying map (`false` if `m_object` is `nullptr`).



#### `object.clear()`

Removes all entries from the object if allocated.

#### `object.keys()`

* Returns: `<stimela::array<stimela::string>>` Returns an array of all keys in the object.



#### `object.values()`

* Returns: `<stimela::array<value>>` Returns an array of all values in the object.



#### `object.entries()`

* Returns: `<stimela::array<stimela::pair<stimela::string, value>>>` Returns an array of all key-value pairs in the object.



#### `object.operator[](key)`

* `key` `<const stimela::string&>`
* Returns: `<value>`



Returns a copy of the value associated with `key` (or a `null` `<value>` if `m_object` is `nullptr`).

#### `object.stringify(space)`

* `space` `<const size_t>` Indentation width (clamped to `10`).
* Returns: `<stimela::string>` Delegates to `value::stringify(space)`.



#### `operator=(other)` / `operator==(other)` / `operator!=(other)`

* Copy assignment allocates the copy before deleting the previous `m_object`; move assignment transfers ownership.
* Equality operators compare map sizes and contents.



---

## Functions

### `stimela::json::parse(pattern)`

* `pattern` `<const stimela::string&>` A valid JSON text string.
* Returns: `<stimela::json::value>`



Parses a JSON string iteratively using an explicit heap-allocated frame stack (`parse_frame_t`) and returns the resulting root `<value>`.

* Supports objects (`{}`), arrays (`[]`), strings (with standard escape sequences and `\uXXXX` Unicode escapes, including UTF-16 surrogate pairs encoded to UTF-8), numbers (integer, fractional, and scientific notation), booleans (`true`/`false`), and `null`.
* Skips ASCII whitespace (`' '`, `'\t'`, `'\n'`, `'\r'`).
* Rejects invalid JSON with `stimela::error("SyntaxError", ...)`, including unexpected end of input, unescaped control characters (`< 0x20`), invalid or incomplete escapes, leading zeros in numbers, malformed exponents, missing `:` / `,` / `}` / `]`, or trailing non-whitespace characters.
* On error, all allocated parser frames are freed before the exception is rethrown.



```cpp
stimela::string raw("{\"ok\": true, \"count\": 42}");
stimela::json::value doc = stimela::json::parse(raw);
double count = doc.as_object().get("count").as_number();

```

---

## Notes

### Error Types

All exceptions thrown by `stimela::json` are instances of `stimela::error`:

| Error Name | When Thrown |
| --- | --- |
| `TypeError` | Calling `as_*()` or typed subclass constructors (`null`, `boolean`, `number`, `string`, `array`, `object`) with a mismatched `<value>` type. |
| `RangeError` | Accessing an out-of-bounds index via `array::operator[]`. |
| `SyntaxError` | Invalid or malformed input passed to `stimela::json::parse()`. |

### Iterative Processing & Memory Safety

Both `value::stringify()` and `stimela::json::parse()` avoid C++ recursion by maintaining their own linked-list stacks on the heap, cleaning up all frames in a `catch (...)` block if an exception occurs.

### Numeric Precision

All JSON numbers—including `int`, `int64_t`, and `uint64_t`—are converted to `double` on construction. Integers larger than $2^{53}$ may lose precision.