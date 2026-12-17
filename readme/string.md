# 1. stimela::string

`stimela::string` is a custom, dynamically allocated, null-terminated C++ string class declared in namespace `stimela` (include guard `_stimela_string_hpp_`, depending on `<stimela/standard.hpp>`).

> Note: None of the methods in `stimela::string` are marked `const`, and none define default parameter values. Every argument shown below must be passed explicitly, and methods must be called on non-`const` instances.

---

## 1.1. Constructors & Destructors

### 1.1.1. stimela::string::string

```cpp
stimela::string();

```

Creates an empty string with length `0` and allocates a 1-byte buffer containing a single null-terminator byte (`'\0'`).

Parameters:

* None.

```cpp
stimela::string(const string& other);

```

Copy constructor. Allocates a new buffer of `other.m_size + 1` bytes and copies all characters and the null terminator from `other`.

Parameters:

* `const string& other`: The existing `stimela::string` instance to copy from.

```cpp
stimela::string(string&& other);

```

Move constructor. Transfers ownership of `other`'s internal buffer (`m_data`) and length (`m_size`) to the new instance without allocating. Leaves `other` with `m_size = 0` and `m_data = nullptr`.

Parameters:

* `string&& other`: An rvalue reference to the `stimela::string` instance whose resources will be transferred.

```cpp
stimela::string(const size_t size);

```

Allocates a buffer of `size + 1` bytes and initializes every byte (indices `0` through `size`) to `'\0'`.

Parameters:

* `const size_t size`: The desired length of the string, excluding the null terminator.

```cpp
stimela::string(const char* data);

```

Constructs a string by measuring and copying a null-terminated C-string. If `data` is `nullptr`, initializes an empty string (`m_size = 0`, single `'\0'` byte). Because this constructor is not marked `explicit`, C-string literals convert implicitly to `stimela::string`.

Parameters:

* `const char* data`: Pointer to a null-terminated C-string to copy.

### 1.1.2. stimela::string::~string

```cpp
~string();

```

Destructor. Releases the dynamically allocated buffer with `delete[] m_data`, resets `m_data` to `nullptr`, and sets `m_size` to `0`.

Parameters:

* None.

---

## 1.2. Public Methods

### 1.2.1. stimela::string::at

```cpp
char at(const size_t index);

```

Performs bounds-checked read access on the string. Unlike throwing an exception, out-of-range indices safely return the null terminator.

Parameters:

* `const size_t index`: The zero-based position of the character to retrieve.

Return Value:

* `char`: The character at `index`, or `'\0'` if `index` is greater than or equal to `m_size`.

### 1.2.2. stimela::string::concat

```cpp
string concat(const string& pattern);

```

Joins the current string and `pattern` into a newly allocated string without modifying either operand.

Parameters:

* `const string& pattern`: The string to append to the end of the current string.

Return Value:

* `string`: A new `stimela::string` containing the characters of the current instance followed by `pattern`.

### 1.2.3. stimela::string::data

```cpp
char* data();

```

Provides direct read/write access to the underlying buffer. Do not call `delete[]` on the returned pointer, as `stimela::string` owns it.

Parameters:

* None.

Return Value:

* `char*`: A raw pointer to the internal null-terminated character buffer (`m_data`). Returns `nullptr` if the string has been moved from.

```cpp
void data(const char* data);

```

Releases the existing buffer and replaces the string contents with a copy of `data`. If `data` is `nullptr`, resets the string to empty (`""`). Avoid passing the string's own `data()` pointer back into this overload, because `delete[] m_data` runs before `data` is read.

Parameters:

* `const char* data`: Pointer to a null-terminated C-string to store, or `nullptr` to clear the string.

Return Value:

* `void`: This method does not return a value.

### 1.2.4. stimela::string::endsWith

```cpp
bool endsWith(const string& search, const size_t position);

```

Checks whether the prefix of length `min(position, m_size)` ends with `search`. Returns `false` if `search.m_size` exceeds that effective length, and `true` if `search` is empty.

Parameters:

* `const string& search`: The substring to match at the end of the range.
* `const size_t position`: The exclusive ending index to check up to (clamped to `m_size` if larger).

Return Value:

* `bool`: `true` if the characters ending at `position` match `search`; otherwise `false`.

### 1.2.5. stimela::string::includes

```cpp
bool includes(const string& search, const size_t position);

```

Performs a case-sensitive forward search from `position` through the end of the string. If `search` is empty, returns `true` immediately regardless of `position`.

Parameters:

* `const string& search`: The substring to search for.
* `const size_t position`: The zero-based index where searching begins.

Return Value:

* `bool`: `true` if `search` occurs at or after `position`; otherwise `false`.

### 1.2.6. stimela::string::indexOf

```cpp
size_t indexOf(const string& search, const size_t position);

```

Performs a case-sensitive forward search starting at `position` for the first occurrence of `search`. If `search` is empty, returns `position` when `position` is less than `m_size`, or `m_size` otherwise. Returns `static_cast<size_t>(-1)` if `position` is out of bounds or `search` does not fit within the remaining length.

Parameters:

* `const string& search`: The substring to locate.
* `const size_t position`: The zero-based index where the forward search starts.

Return Value:

* `size_t`: The zero-based starting index of the first matching occurrence at or after `position`, or `static_cast<size_t>(-1)` if not found.

### 1.2.7. stimela::string::lastIndexOf

```cpp
size_t lastIndexOf(const string& search, const size_t position);

```

Searches backward starting from `min(position, m_size - search.m_size)` down to `0` for the last occurrence of `search`. If `search` is empty, returns `min(position, m_size)`. Returns `static_cast<size_t>(-1)` if `search` is longer than the current string or no match exists.

Parameters:

* `const string& search`: The substring to locate.
* `const size_t position`: The maximum starting index to search backward from.

Return Value:

* `size_t`: The zero-based starting index of the last matching occurrence starting at or before `position`, or `static_cast<size_t>(-1)` if not found.

### 1.2.8. stimela::string::length

```cpp
size_t length();

```

Returns the number of characters stored in the string, excluding the null terminator. Equivalent to the getter overload of `size()`.

Parameters:

* None.

Return Value:

* `size_t`: The number of characters in the string (`m_size`), excluding the null terminator.

### 1.2.9. stimela::string::padEnd

```cpp
string padEnd(const size_t length, const string& pattern);

```

Appends characters from `pattern` cyclically (`i % pattern.m_size`) to the end of a copy of the string until the result reaches `length`. The final repetition of `pattern` is truncated if needed to match `length` exactly.

Parameters:

* `const size_t length`: The target total length of the resulting string.
* `const string& pattern`: The string to repeat as trailing padding.

Return Value:

* `string`: A new `stimela::string` padded at the end to `length`, or a copy of the original string if `length` is less than or equal to `m_size` or `pattern` is empty.

### 1.2.10. stimela::string::padStart

```cpp
string padStart(const size_t length, const string& pattern);

```

Prepends characters from `pattern` cyclically (`i % pattern.m_size`) before the existing string content until the result reaches `length`. The final repetition of `pattern` is truncated if needed to match `length` exactly.

Parameters:

* `const size_t length`: The target total length of the resulting string.
* `const string& pattern`: The string to repeat as leading padding.

Return Value:

* `string`: A new `stimela::string` padded at the start to `length`, or a copy of the original string if `length` is less than or equal to `m_size` or `pattern` is empty.

### 1.2.11. stimela::string::repeat

```cpp
string repeat(const string& pattern, const size_t count);

```

Creates a new string consisting of `pattern` repeated `count` times. Unlike JavaScript's `String.prototype.repeat()`, this method repeats the `pattern` argument—not the current instance (`*this`).

Parameters:

* `const string& pattern`: The string to repeat.
* `const size_t count`: The number of times to repeat `pattern`.

Return Value:

* `string`: A new `stimela::string` consisting of `pattern` repeated `count` times, or an empty string if `count` is `0` or `pattern` is empty.

### 1.2.12. stimela::string::replace

```cpp
string replace(const string& search, const string& pattern);

```

Replaces only the first occurrence of `search` with `pattern` without modifying the original instance. If `search` is empty, `pattern` is prepended to the start of the string.

Parameters:

* `const string& search`: The substring to find.
* `const string& pattern`: The replacement substring.

Return Value:

* `string`: A new `stimela::string` with the first occurrence of `search` replaced by `pattern`, or a copy of the original string if no match is found.

### 1.2.13. stimela::string::replaceAll

```cpp
string replaceAll(const string& search, const string& pattern);

```

Counts all non-overlapping matches first to allocate the exact required buffer size in one pass, then writes the replaced output without modifying the original instance. If `search` is empty, `pattern` is inserted before every character and after the final character (`m_size + 1` insertions total).

Parameters:

* `const string& search`: The substring to match throughout the string.
* `const string& pattern`: The replacement substring.

Return Value:

* `string`: A new `stimela::string` with every non-overlapping occurrence of `search` replaced by `pattern`, or a copy of the original string if no match is found.

### 1.2.14. stimela::string::size

```cpp
size_t size();

```

Returns the number of characters stored in the string, excluding the null terminator. Equivalent to `length()`.

Parameters:

* None.

Return Value:

* `size_t`: The number of characters in the string (`m_size`), excluding the null terminator.

```cpp
void size(const size_t size);

```

Resizes the internal buffer to `size + 1` bytes. Existing characters up to `min(size, m_size)` are preserved: shrinking truncates the tail, and growing pads the new trailing bytes (including the null terminator at index `size`) with `'\0'`.

Parameters:

* `const size_t size`: The new length of the string, excluding the null terminator.

Return Value:

* `void`: This method does not return a value.

### 1.2.15. stimela::string::slice

```cpp
string slice(const size_t start, const size_t end);

```

Extracts a contiguous slice from `start` up to `end` without swapping out-of-order indices. Compare with `substring()`, which swaps `start` and `end` when `start` is greater than `end`.

Parameters:

* `const size_t start`: The inclusive zero-based starting index (clamped to `m_size`).
* `const size_t end`: The exclusive zero-based ending index (clamped to `m_size`).

Return Value:

* `string`: A new `stimela::string` containing characters from `start` up to (but not including) `end`, or an empty string if the clamped `start` is greater than or equal to `end`.

### 1.2.16. stimela::string::startsWith

```cpp
bool startsWith(const string& search, const size_t position);

```

Checks whether the string matches `search` starting directly at `position`. Returns `false` if `position` is greater than `m_size` or if `search` extends past the end of the string.

Parameters:

* `const string& search`: The substring to match.
* `const size_t position`: The zero-based index at which matching begins.

Return Value:

* `bool`: `true` if the characters starting at `position` match `search`; otherwise `false`.

### 1.2.17. stimela::string::substring

```cpp
string substring(const size_t start, const size_t end);

```

Extracts a contiguous substring between two clamped boundary indices. If the clamped `start` is greater than `end`, the two values are automatically swapped before copying characters.

Parameters:

* `const size_t start`: The first boundary index (clamped to `m_size`).
* `const size_t end`: The second boundary index (clamped to `m_size`).

Return Value:

* `string`: A new `stimela::string` covering the half-open range between the smaller and larger clamped index.

### 1.2.18. stimela::string::toLowerCase

```cpp
string toLowerCase();

```

Converts all ASCII uppercase letters (`'A'`–`'Z'`) to lowercase (`'a'`–`'z'`). Leaves all other characters untouched and does not mutate the original instance.

Parameters:

* None.

Return Value:

* `string`: A new `stimela::string` with ASCII uppercase letters converted to lowercase.

### 1.2.19. stimela::string::toUpperCase

```cpp
string toUpperCase();

```

Converts all ASCII lowercase letters (`'a'`–`'z'`) to uppercase (`'A'`–`'Z'`). Leaves all other characters untouched and does not mutate the original instance.

Parameters:

* None.

Return Value:

* `string`: A new `stimela::string` with ASCII lowercase letters converted to uppercase.

### 1.2.20. stimela::string::trim

```cpp
string trim();

```

Strips `' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, and `'\f'` from both ends of the string without modifying the original instance.

Parameters:

* None.

Return Value:

* `string`: A new `stimela::string` with both leading and trailing ASCII whitespace removed.

### 1.2.21. stimela::string::trimEnd

```cpp
string trimEnd();

```

Strips `' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, and `'\f'` from the end of the string only without modifying the original instance.

Parameters:

* None.

Return Value:

* `string`: A new `stimela::string` with trailing ASCII whitespace removed.

### 1.2.22. stimela::string::trimStart

```cpp
string trimStart();

```

Strips `' '`, `'\t'`, `'\n'`, `'\r'`, `'\v'`, and `'\f'` from the beginning of the string only without modifying the original instance.

Parameters:

* None.

Return Value:

* `string`: A new `stimela::string` with leading ASCII whitespace removed.

### 1.2.23. stimela::string::operator[]

```cpp
char operator[](const size_t index);

```

Returns the character by value rather than reference, providing bounds-checked, read-only indexing identical to `at()`.

Parameters:

* `const size_t index`: The zero-based character index to access.

Return Value:

* `char`: The character at `index`, or `'\0'` if `index` is greater than or equal to `m_size`.

### 1.2.24. stimela::string::operator=

```cpp
string& operator=(const string& other);

```

Copy assignment operator. Guards against self-assignment and allocates the new buffer before deleting the old one.

Parameters:

* `const string& other`: The `stimela::string` instance to copy from.

Return Value:

* `string&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
string& operator=(string&& other);

```

Move assignment operator. Guards against self-assignment, frees the current buffer, takes ownership of `other`'s buffer and size, and leaves `other` with `m_size = 0` and `m_data = nullptr`.

Parameters:

* `string&& other`: An rvalue reference to the `stimela::string` instance whose resources will be moved.

Return Value:

* `string&`: A reference to the current instance (`*this`).

```cpp
string& operator=(const char* data);

```

Assigns a null-terminated C-string to the instance. If `data` is `nullptr`, frees the existing buffer and allocates a 1-byte `'\0'` string. Otherwise allocates and populates the new buffer before freeing the old one, making self-aliasing (`s = s.data()`) safe here.

Parameters:

* `const char* data`: Pointer to a null-terminated C-string to assign, or `nullptr` to reset to empty.

Return Value:

* `string&`: A reference to the current instance (`*this`).

### 1.2.25. stimela::string::operator+

```cpp
string operator+(const string& other);

```

Concatenates the current string and `other` into a new `stimela::string`, leaving both operands unchanged.

Parameters:

* `const string& other`: The string to append to the right-hand side of the concatenation.

Return Value:

* `string`: A new `stimela::string` holding the contents of the current instance followed by `other`.

### 1.2.26. stimela::string::operator+=

```cpp
string& operator+=(const string& other);

```

Allocates a combined buffer, copies both strings into it, releases the previous buffer, and updates `m_size` to append `other` in place.

Parameters:

* `const string& other`: The string to append in place.

Return Value:

* `string&`: A reference to the updated instance (`*this`).

### 1.2.27. stimela::string::operator==

```cpp
bool operator==(const string& other);

```

Compares two `stimela::string` instances for exact content equality by checking their lengths (`m_size`) and then comparing each character sequentially.

Parameters:

* `const string& other`: The `stimela::string` instance to compare against.

Return Value:

* `bool`: `true` if both strings have equal length and identical characters at every position; otherwise `false`.

### 1.2.28. stimela::string::operator!=

```cpp
bool operator!=(const string& other);

```

Compares two `stimela::string` instances for inequality by checking whether their lengths differ or any corresponding characters do not match.

Parameters:

* `const string& other`: The `stimela::string` instance to compare against.

Return Value:

* `bool`: `true` if the two strings differ in length or at any character position; otherwise `false`.