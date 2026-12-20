# String (`stimela::string`)

Header: `<stimela/string.hpp>` (depends on `<stimela/standard.hpp>`)

The `stimela::string` class provides a heap-allocated, null-terminated character string with construction helpers, search and manipulation methods modeled closely on JavaScript string utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/string.hpp>

stimela::string greeting("hello");
stimela::string shouted = greeting.to_upper_case(); // "HELLO"

```

---

## Class: `stimela::string`

A `<stimela::string>` object owns a dynamically allocated, null-terminated character buffer (`char* m_data`) and tracks its length excluding the null terminator (`size_t m_size`).

Instances are created via one of the provided constructors and automatically release their buffer upon destruction. Copy operations perform a deep copy, while move operations transfer ownership and leave the moved-from instance with `m_size = 0` and `m_data = nullptr`.

---

### Constructors & Destructor

#### `string()`

Constructs an empty string with `m_size` set to `0` and `m_data` pointing to a 1-byte null-terminated buffer (`"\0"`).

#### `string(value)`

* `value` `<const bool>`



Constructs a string containing `"true"` (size `4`) if `value` is `true`, or `"false"` (size `5`) if `value` is `false`.

#### `string(value)`

* `value` `<const int64_t>`



Converts a signed 64-bit integer to its base-10 decimal string representation. Handles negative values (including `INT64_MIN`) safely without signed overflow.

#### `string(value)`

* `value` `<const uint64_t>`



Converts an unsigned 64-bit integer to its base-10 decimal string representation.

#### `string(value)`

* `value` `<const void*>`



Formats a pointer address as a zero-padded lowercase hexadecimal string prefixed with `"0x"`, always emitting `sizeof(void*) * 2` hex digits (for example, `"0x0000000000000000"` for `nullptr` on a 64-bit platform).

#### `string(data)`

* `data` `<const char*>`



Constructs a string by copying a null-terminated C-string. If `data` is `nullptr`, constructs an empty string (`""`).

#### `string(initializer_list)`

* `initializer_list` `<const std::initializer_list<char>&>`



Constructs a string from a braced list of characters.

```cpp
stimela::string s = {'h', 'i', '!'};

```

#### `string(other)`

* `other` `<const string&>`



Copy constructor. Allocates a new buffer and deep-copies the contents of `other`.

#### `string(other)`

* `other` `<string&&>`



Move constructor. Transfers ownership of `other`'s buffer without allocating, and resets `other` to `m_size = 0` and `m_data = nullptr`.

#### `~string()`

Destructor. Frees `m_data` with `delete[]`, sets `m_data` to `nullptr`, and sets `m_size` to `0`.

---

### Methods

> **Note:** None of the member functions in `stimela::string` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `string.at(index)`

* `index` `<const size_t>` Zero-based character index.
* Returns: `<char>` The character at `index`, or `'\0'` if `index >= m_size` or `m_data == nullptr`.



Returns the character at the specified position with bounds checking.

#### `string.concat(other)`

* `other` `<const string&>` The string to append.
* Returns: `<string>` A new string containing this string followed by `other`.



Does not modify either operand.

#### `string.data()`

* Returns: `<char*>` Pointer to the internal null-terminated character buffer.



#### `string.data(data)`

* `data` `<const char*>` New null-terminated C-string to copy.
* Returns: `<void>`



Replaces the string's contents with a copy of `data`. No-op if `data == m_data`. If `data` is `nullptr`, resets the string to empty (`""`).

#### `string.ends_with(search, position)`

* `search` `<const string&>` The substring to search for.
* `position` `<const size_t>` End position to treat as the length of the string; clamped to `m_size` if greater.
* Returns: `<bool>` `true` if the substring ending at `position` matches `search`, otherwise `false`.



Returns `true` immediately if `search` is empty.

#### `string.includes(search, position)`

* `search` `<const string&>` The substring to search for.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<bool>` `true` if `search` is found at or after `position`, otherwise `false`.



Returns `true` immediately if `search` is empty.

#### `string.index_of(search, position)`

* `search` `<const string&>` The substring to locate.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<size_t>` Index of the first occurrence of `search` at or after `position`, or `static_cast<size_t>(-1)` if not found.



If `search` is empty, returns `position` clamped to `m_size`.

#### `string.last_index_of(search, position)`

* `search` `<const string&>` The substring to locate.
* `position` `<const size_t>` Maximum starting index to consider.
* Returns: `<size_t>` Index of the last occurrence of `search` starting at or before `position`, or `static_cast<size_t>(-1)` if not found.



If `search` is empty, returns `position` clamped to `m_size`.

#### `string.pad_end(length, pattern)`

* `length` `<const size_t>` Desired total length of the resulting string.
* `pattern` `<const string&>` Fill string repeated as needed to reach `length`.
* Returns: `<string>` A new string padded at the end, or a copy of `*this` if `length <= m_size` or `pattern` is empty.



#### `string.pad_start(length, pattern)`

* `length` `<const size_t>` Desired total length of the resulting string.
* `pattern` `<const string&>` Fill string repeated as needed to reach `length`.
* Returns: `<string>` A new string padded at the beginning, or a copy of `*this` if `length <= m_size` or `pattern` is empty.



#### `string.repeat(pattern, count)`

* `pattern` `<const string&>` The string to repeat.
* `count` `<const size_t>` Number of times to repeat `pattern`.
* Returns: `<string>` A new string containing `pattern` repeated `count` times, or an empty string if `count == 0` or `pattern` is empty.



Note that this method operates solely on the `pattern` argument and does not read `*this`.

#### `string.replace(search, pattern)`

* `search` `<const string&>` Substring to find.
* `pattern` `<const string&>` Replacement substring.
* Returns: `<string>` A new string with the first occurrence of `search` replaced by `pattern`.



If `search` is empty, `pattern` is prepended to the beginning of the string. If `search` is not found, returns a copy of `*this`.

#### `string.replace_all(search, pattern)`

* `search` `<const string&>` Substring to find.
* `pattern` `<const string&>` Replacement substring.
* Returns: `<string>` A new string with all non-overlapping occurrences of `search` replaced by `pattern`.



If `search` is empty, `pattern` is inserted before every character and at the end of the string. If `search` is not found, returns a copy of `*this`.

#### `string.size()`

* Returns: `<size_t>` The number of characters in the string (excluding the null terminator).



#### `string.size(size)`

* `size` `<const size_t>` New length for the string.
* Returns: `<void>`



Resizes the internal buffer. If `size == m_size`, does nothing. When shrinking, truncates excess characters; when growing, zero-fills (`'\0'`) the newly added positions.

#### `string.slice(start, end)`

* `start` `<const size_t>` Inclusive start index (clamped to `m_size`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_size`).
* Returns: `<string>` A new string containing characters in `[start, end)`, or an empty string if `start >= end`.



#### `string.starts_with(search, position)`

* `search` `<const string&>` Prefix substring to match.
* `position` `<const size_t>` Starting index in `*this`.
* Returns: `<bool>` `true` if `search` occurs starting at `position`, otherwise `false`.



Returns `true` immediately if `search` is empty.

#### `string.substring(start, end)`

* `start` `<const size_t>` Start index (clamped to `m_size`).
* `end` `<const size_t>` End index (clamped to `m_size`).
* Returns: `<string>` A new string between `start` and `end`, or an empty string if `start == end`.



Unlike `string.slice()`, if `start > end`, the two indices are swapped before extracting.

#### `string.to_lower_case()`

* Returns: `<string>` A new string with ASCII uppercase letters (`'A'`–`'Z'`) converted to lowercase (`'a'`–`'z'`).



#### `string.to_upper_case()`

* Returns: `<string>` A new string with ASCII lowercase letters (`'a'`–`'z'`) converted to uppercase (`'A'`–`'Z'`).



#### `string.trim()`

* Returns: `<string>` A new string with leading and trailing ASCII whitespace (`' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, `'\f'`) removed.



#### `string.trim_end()`

* Returns: `<string>` A new string with trailing ASCII whitespace (`' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, `'\f'`) removed.



#### `string.trim_start()`

* Returns: `<string>` A new string with leading ASCII whitespace (`' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, `'\f'`) removed.



---

### Operators

#### `operator+(other)`

* `other` `<const string&>`
* Returns: `<string>` A new string containing `*this` concatenated with `other`.



#### `operator=(other)` (copy assignment)

* `other` `<const string&>`
* Returns: `<string&>` Reference to `*this`.



Deep-copies `other` into a newly allocated buffer before replacing `m_data`. Safe for self-assignment.

#### `operator=(other)` (move assignment)

* `other` `<string&&>`
* Returns: `<string&>` Reference to `*this`.



Frees the current buffer, takes ownership of `other.m_data` and `other.m_size`, and resets `other` to `m_data = nullptr` and `m_size = 0`. Safe for self-assignment.

#### `operator+=(other)`

* `other` `<const string&>`
* Returns: `<string&>` Reference to `*this`.



Appends `other` to `*this` in place by allocating a new combined buffer and freeing the previous one.

#### `operator==(other)`

* `other` `<const string&>`
* Returns: `<bool>` `true` if both strings have the same size and identical character contents, otherwise `false`.



#### `operator!=(other)`

* `other` `<const string&>`
* Returns: `<bool>` `true` if the strings differ in size or any character, otherwise `false`.



#### `operator[](index)`

* `index` `<const size_t>`
* Returns: `<char&>` Mutable reference to the character at `m_data[index]`.



Performs **no bounds checking**. Use `string.at(index)` when bounds safety is required.