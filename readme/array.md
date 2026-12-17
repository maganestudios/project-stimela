# 2. stimela::array

`stimela::array<T>` is a templated, dynamically allocated array class declared in namespace `stimela` (include guard `_stimela_array_hpp_`, depending on `<stimela/standard.hpp>`). It manages contiguous storage for elements of type `T` and provides a range of JavaScript-inspired query, transformation, and operator methods.

> Note: None of the methods in `stimela::array<T>` are marked `const`, and none define default parameter values. Every argument shown below must be passed explicitly, and methods must be called on non-`const` instances.

---

## 2.1. Constructors & Destructors

### 2.1.1. stimela::array::array

```cpp
stimela::array();

```

Creates an empty array with a length of `0`, a capacity of `0`, and no allocated element buffer.

Parameters:

* None.

```cpp
stimela::array(const array& other);

```

Copy constructor. Allocates a new buffer with a capacity of twice `other`'s length (or no buffer if empty) and copies all elements from `other`.

Parameters:

* `const array& other`: The existing `stimela::array<T>` instance to copy from.

```cpp
stimela::array(array&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s allocated buffer, length, and capacity to the new instance without allocating. Leaves `other` empty with a length and capacity of `0`.

Parameters:

* `array&& other`: An rvalue reference to the `stimela::array<T>` instance whose resources will be transferred.

```cpp
stimela::array(const size_t length);

```

Allocates an array with the specified length and a capacity of `length * 2` (or no buffer if `length` is `0`), value-initializing every element with `T()`.

Parameters:

* `const size_t length`: The initial number of elements in the array.

```cpp
stimela::array(std::initializer_list<T> i_list);

```

Constructs an array from a brace-enclosed initializer list, setting capacity to twice the list's size (or `0` if empty) and copying each element in order.

Parameters:

* `std::initializer_list<T> i_list`: The initializer list of elements to populate the array with.

### 2.1.2. stimela::array::~array

```cpp
~array();

```

Destructor. Releases the dynamically allocated element buffer and resets the array's length and capacity to `0`.

Parameters:

* None.

---

## 2.2. Public Methods

### 2.2.1. stimela::array::at

```cpp
T at(const size_t index);

```

Performs bounds-checked read access on the array. If `index` is out of range, safely returns a default-constructed `T()` instead of throwing an exception.

Parameters:

* `const size_t index`: The zero-based position of the element to retrieve.

Return Value:

* `T`: The element at `index`, or `T()` if `index` is greater than or equal to the array's length.

### 2.2.2. stimela::array::capacity

```cpp
size_t capacity();

```

Returns the current allocated storage capacity of the array.

Parameters:

* None.

Return Value:

* `size_t`: The total number of elements the array can hold without reallocating.

```cpp
void capacity(const size_t capacity);

```

Resizes the array's allocated capacity to the specified value. Does nothing if the requested capacity matches the current capacity. If the new capacity is smaller than the current length, the length is truncated to fit; if it is `0`, the buffer is released.

Parameters:

* `const size_t capacity`: The desired storage capacity.

Return Value:

* `void`: This method does not return a value.

### 2.2.3. stimela::array::concat

```cpp
array<T> concat(const array<T>& value);

```

Joins the current array and `value` into a newly allocated array without modifying either operand.

Parameters:

* `const array<T>& value`: The array whose elements will be appended after the current array's elements.

Return Value:

* `array<T>`: A new `stimela::array<T>` containing all elements from the current array followed by all elements from `value`.

### 2.2.4. stimela::array::copyWithin

```cpp
array<T> copyWithin(const size_t target, const size_t start, const size_t end);

```

Returns a copy of the array with the slice from `start` up to `end` copied onto the range beginning at `target`, without changing the array's length or modifying the original instance. Out-of-bounds indices are clamped to the array's length, and copying stops at the end of the array.

Parameters:

* `const size_t target`: The zero-based destination index where copied elements will be placed.
* `const size_t start`: The inclusive zero-based starting index of the source range.
* `const size_t end`: The exclusive zero-based ending index of the source range.

Return Value:

* `array<T>`: A new `stimela::array<T>` with the copied range applied, or an unchanged copy if `start >= end` or `target` is out of bounds.

### 2.2.5. stimela::array::every

```cpp
bool every(const bool (*callback)(const T& element, size_t index));

```

Tests whether all elements in the array satisfy the predicate provided by `callback`. Returns `false` if `callback` is `nullptr` or if any element fails the check.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Function pointer invoked for each element and its zero-based index.

Return Value:

* `bool`: `true` if `callback` returns `true` for every element (or if the array is empty with a non-null callback); otherwise `false`.

### 2.2.6. stimela::array::fill

```cpp
array<T> fill(const T& target, const size_t start, const size_t end);

```

Creates a copy of the array and overwrites elements in the half-open range `[start, end)` with `target`. Both boundary indices are clamped to the array's length.

Parameters:

* `const T& target`: The value to assign to each position in the specified range.
* `const size_t start`: The inclusive zero-based starting index.
* `const size_t end`: The exclusive zero-based ending index.

Return Value:

* `array<T>`: A new `stimela::array<T>` with the specified range filled with `target`.

### 2.2.7. stimela::array::filter

```cpp
array<T> filter(const bool (*callback)(const T& element, size_t index));

```

Creates a new array containing only the elements for which `callback` returns `true`, preserving their relative order. Makes two passes so the result is allocated to the exact number of matching elements.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `array<T>`: A new `stimela::array<T>` containing all matching elements, or an empty array if `callback` is `nullptr` or no elements match.

### 2.2.8. stimela::array::find

```cpp
T find(const bool (*callback)(const T& element, size_t index));

```

Scans forward through the array and returns the first element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `T`: The first matching element, or a default-constructed `T()` if `callback` is `nullptr` or no element matches.

### 2.2.9. stimela::array::findIndex

```cpp
size_t findIndex(const bool (*callback)(const T& element, size_t index));

```

Scans forward through the array and returns the zero-based index of the first element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `size_t`: The zero-based index of the first matching element, or `static_cast<size_t>(-1)` if `callback` is `nullptr` or no element matches.

### 2.2.10. stimela::array::findLast

```cpp
T findLast(const bool (*callback)(const T& element, size_t index));

```

Scans backward from the end of the array and returns the last element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `T`: The last matching element, or a default-constructed `T()` if `callback` is `nullptr` or no element matches.

### 2.2.11. stimela::array::findLastIndex

```cpp
size_t findLastIndex(const bool (*callback)(const T& element, size_t index));

```

Scans backward from the end of the array and returns the zero-based index of the last element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `size_t`: The zero-based index of the last matching element, or `static_cast<size_t>(-1)` if `callback` is `nullptr` or no element matches.

### 2.2.12. stimela::array::forEach

```cpp
void forEach(const void (*callback)(const T& element, size_t index));

```

Invokes `callback` once for each element in the array in ascending index order. Safely does nothing if `callback` is `nullptr`.

Parameters:

* `const void (*callback)(const T& element, size_t index)`: Function pointer executed for each element and its zero-based index.

Return Value:

* `void`: This method does not return a value.

### 2.2.13. stimela::array::includes

```cpp
bool includes(const T& search, const size_t position);

```

Checks whether `search` exists in the array at or after `position` using `operator==`.

Parameters:

* `const T& search`: The element value to search for.
* `const size_t position`: The zero-based index at which to begin searching.

Return Value:

* `bool`: `true` if `search` is found at or after `position`; otherwise `false` (including when `position` is out of bounds).

### 2.2.14. stimela::array::indexOf

```cpp
size_t indexOf(const T& search, const size_t position);

```

Searches forward starting at `position` for the first element equal to `search` (via `operator==`).

Parameters:

* `const T& search`: The element value to locate.
* `const size_t position`: The zero-based index where the forward search begins.

Return Value:

* `size_t`: The zero-based index of the first matching element, or `static_cast<size_t>(-1)` if `position` is out of bounds or no match is found.

### 2.2.15. stimela::array::lastIndexOf

```cpp
array<T> lastIndexOf(const T& search, const size_t position);

```

Searches backward starting from `min(position, length - 1)` down to `0` for the last element equal to `search`.

Parameters:

* `const T& search`: The element value to locate.
* `const size_t position`: The maximum zero-based index to search backward from.

Return Value:

* `array<T>`: A 1-element array containing the found index cast to `T`, or an empty array if the array is empty or no match is found.

### 2.2.16. stimela::array::length

```cpp
size_t length();

```

Returns the current number of elements stored in the array.

Parameters:

* None.

Return Value:

* `size_t`: The number of elements in the array.

```cpp
void length(const size_t length);

```

Resizes the array to the specified length with a new capacity of `length * 2`. Existing elements up to the smaller of the old and new lengths are preserved: shrinking truncates the tail, and growing fills new trailing slots with `T()`.

Parameters:

* `const size_t length`: The new number of elements for the array.

Return Value:

* `void`: This method does not return a value.

### 2.2.17. stimela::array::map

```cpp
array<T> map(const T (*callback)(const T& element, size_t index));

```

Creates a new array populated with the results of calling `callback` on every element of the current array.

Parameters:

* `const T (*callback)(const T& element, size_t index)`: Transformation function pointer invoked for each element and its index.

Return Value:

* `array<T>`: A new `stimela::array<T>` of the same length containing the transformed elements, or an empty array if `callback` is `nullptr`.

### 2.2.18. stimela::array::reduce

```cpp
template <typename U>
U reduce(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial);

```

Folds all elements of the array from left to right into a single accumulated value of type `U`, starting from `initial`. If `callback` is `nullptr`, returns `initial` unchanged.

Parameters:

* `const U (*callback)(const U& accumulator, const T& element, const size_t index)`: Reducer function pointer applied to each element in ascending index order.
* `const U& initial`: The initial accumulator value.

Return Value:

* `U`: The final accumulated result after processing all elements.

### 2.2.19. stimela::array::reduceRight

```cpp
template <typename U>
array<T> reduceRight(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial);

```

Folds all elements of the array from right to left into a single accumulated value of type `U`, starting from `initial`. If `callback` is `nullptr`, `initial` is kept as the accumulated result.

Parameters:

* `const U (*callback)(const U& accumulator, const T& element, const size_t index)`: Reducer function pointer applied to each element in descending index order.
* `const U& initial`: The initial accumulator value.

Return Value:

* `array<T>`: A 1-element array containing the final accumulator cast to `T`.

### 2.2.20. stimela::array::reverse

```cpp
array<T> reverse();

```

Creates a new array containing the same elements as the current array in reverse order, without mutating the original instance.

Parameters:

* None.

Return Value:

* `array<T>`: A new `stimela::array<T>` with the elements reversed.

### 2.2.21. stimela::array::slice

```cpp
array<T> slice(const size_t start, const size_t end);

```

Extracts a contiguous sub-array from `start` up to (but not including) `end`. Both boundary indices are clamped to the array's length.

Parameters:

* `const size_t start`: The inclusive zero-based starting index.
* `const size_t end`: The exclusive zero-based ending index.

Return Value:

* `array<T>`: A new `stimela::array<T>` containing the selected range, or an empty array if the clamped `start` is greater than or equal to `end`.

### 2.2.22. stimela::array::some

```cpp
bool some(const bool (*callback)(const T& element, size_t index));

```

Tests whether at least one element in the array satisfies the predicate provided by `callback`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `bool`: `true` if `callback` returns `true` for at least one element; otherwise `false` (including when `callback` is `nullptr` or the array is empty).

### 2.2.23. stimela::array::sort

```cpp
array<T> sort(const bool (*callback)(const T& a, const T& b));

```

Returns a sorted copy of the array using bubble sort, leaving the original instance unchanged. When `callback` is provided, elements are swapped if `callback(next, current)` returns `true`; when `callback` is `nullptr`, elements are sorted in ascending order using `operator<`.

Parameters:

* `const bool (*callback)(const T& a, const T& b)`: Optional comparator function pointer returning `true` when `a` should precede `b`, or `nullptr` for default ascending order.

Return Value:

* `array<T>`: A new `stimela::array<T>` containing the sorted elements.

### 2.2.24. stimela::array::splice

```cpp
array<T> splice(const size_t start, const size_t count, const T& element);

```

Returns a new array with up to `count` elements removed starting at `start`, and `element` inserted at that position. Both `start` and `count` are clamped to valid bounds, and the original array is not modified.

Parameters:

* `const size_t start`: The zero-based index at which deletion and insertion begin.
* `const size_t count`: The maximum number of elements to remove starting at `start`.
* `const T& element`: The single element to insert at `start`.

Return Value:

* `array<T>`: A new `stimela::array<T>` reflecting the removal and single-element insertion.

### 2.2.25. stimela::array::with

```cpp
array<T> with(const size_t index, const T& element);

```

Creates a copy of the array with the element at `index` replaced by `element`, without modifying the original instance. If `index` is out of bounds, returns an unchanged copy.

Parameters:

* `const size_t index`: The zero-based index to replace.
* `const T& element`: The new value to store at `index`.

Return Value:

* `array<T>`: A new `stimela::array<T>` with the updated element (if `index` is valid).

### 2.2.26. stimela::array::operator=

```cpp
array<T>& operator=(const array& other);

```

Copy assignment operator. Guards against self-assignment, allocates a new buffer with a capacity of twice `other`'s length, copies all elements, and releases the old buffer.

Parameters:

* `const array& other`: The `stimela::array<T>` instance to copy from.

Return Value:

* `array<T>&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
array<T>& operator=(array&& other) noexcept;

```

Move assignment operator. Guards against self-assignment, releases the current buffer, takes ownership of `other`'s resources, and leaves `other` empty with length and capacity `0`.

Parameters:

* `array&& other`: An rvalue reference to the `stimela::array<T>` instance whose resources will be moved.

Return Value:

* `array<T>&`: A reference to the current instance (`*this`).

```cpp
array<T>& operator=(const size_t length);

```

Replaces the array's contents with a newly allocated buffer of `length` default-constructed `T()` elements and a capacity of `length * 2`.

Parameters:

* `const size_t length`: The new number of elements for the array.

Return Value:

* `array<T>&`: A reference to the current instance (`*this`).

```cpp
array<T>& operator=(std::initializer_list<T> i_list);

```

Replaces the array's contents with the elements from a brace-enclosed initializer list, allocating a capacity of twice the list's size.

Parameters:

* `std::initializer_list<T> i_list`: The initializer list of elements to assign.

Return Value:

* `array<T>&`: A reference to the current instance (`*this`).

### 2.2.27. stimela::array::operator[]

```cpp
T operator[](const size_t index);

```

Returns the element at `index` by value rather than reference, providing bounds-checked, read-only indexing identical to `at()`.

Parameters:

* `const size_t index`: The zero-based element index to access.

Return Value:

* `T`: The element at `index`, or `T()` if `index` is greater than or equal to the array's length.

### 2.2.28. stimela::array::operator+

```cpp
array<T> operator+(const array<T>& other);

```

Concatenates the current array and `other` into a new `stimela::array<T>`, leaving both operands unchanged.

Parameters:

* `const array<T>& other`: The array to append to the right-hand side of the concatenation.

Return Value:

* `array<T>`: A new `stimela::array<T>` holding the elements of the current array followed by `other`.

### 2.2.29. stimela::array::operator+=

```cpp
array<T>& operator+=(const array<T>& other);

```

Appends all elements of `other` onto the current array in place, reallocating to a capacity of twice the combined length before freeing the old buffer.

Parameters:

* `const array<T>& other`: The array whose elements will be appended in place.

Return Value:

* `array<T>&`: A reference to the updated instance (`*this`).

### 2.2.30. stimela::array::operator==

```cpp
bool operator==(const array<T>& other);

```

Compares two `stimela::array<T>` instances for exact content equality by checking their lengths and then comparing each element sequentially with `operator!=`.

Parameters:

* `const array<T>& other`: The `stimela::array<T>` instance to compare against.

Return Value:

* `bool`: `true` if both arrays have equal length and identical elements at every position; otherwise `false`.

### 2.2.31. stimela::array::operator!=

```cpp
bool operator!=(const array<T>& other);

```

Compares two `stimela::array<T>` instances for inequality by checking whether their lengths differ or any corresponding elements do not match.

Parameters:

* `const array<T>& other`: The `stimela::array<T>` instance to compare against.

Return Value:

* `bool`: `true` if the two arrays differ in length or at any element position; otherwise `false`.