# Array (`stimela::array`)

Header: `<stimela/array.hpp>` (depends on `<stimela/standard.hpp>`)

The `stimela::array<t>` template class provides a dynamically allocated, resizable array with construction helpers, search, iteration, and transformation methods modeled closely on JavaScript array utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/array.hpp>

stimela::array<int> numbers = {1, 2, 3, 4};
stimela::array<int> subset = numbers.slice(1, 3); // {2, 3}

```

---

## Class: `stimela::array<t>`

A `<stimela::array<t>>` object owns a dynamically allocated buffer of elements (`t* m_element`), tracks the number of active elements (`size_t m_length`), and tracks the allocated buffer capacity (`size_t m_capacity`).

Instances are created via one of the provided constructors and automatically release their buffer upon destruction. Copy operations perform a deep copy, while move operations transfer ownership and leave the moved-from instance with `m_capacity = 0`, `m_length = 0`, and `m_element = nullptr`.

---

### Constructors & Destructor

#### `array()`

Constructs an empty array with `m_capacity` set to `0`, `m_length` set to `0`, and `m_element` set to `nullptr`.

#### `array(length)`

* `length` `<const size_t>`



Constructs an array of the specified `length`. If `length == 0`, initializes an empty array (`m_capacity = 0`, `m_element = nullptr`). Otherwise, allocates a value-initialized buffer with `m_capacity = length * 2`.

#### `array(initializer_list)`

* `initializer_list` `<const std::initializer_list<t>&>`



Constructs an array from a braced list of elements. If empty, initializes `m_capacity = 0` and `m_element = nullptr`; otherwise, allocates `m_capacity = m_length * 2` and copies each element in order.

```cpp
stimela::array<int> a = {10, 20, 30};

```

#### `array(other)`

* `other` `<const array&>`



Copy constructor. Allocates a new buffer of size `other.m_capacity` (if non-zero) and deep-copies the first `other.m_length` elements from `other`.

#### `array(other)`

* `other` `<array&&>`



Move constructor. Transfers ownership of `other`'s buffer without allocating, and resets `other` to `m_capacity = 0`, `m_length = 0`, and `m_element = nullptr`.

#### `~array()`

Destructor. Frees `m_element` with `delete[]`, sets `m_element` to `nullptr`, and resets `m_length` and `m_capacity` to `0`.

---

### Methods

> **Note:** None of the member functions in `stimela::array<t>` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `array.at(index)`

* `index` `<const size_t>` Zero-based element index.
* Returns: `<t>` A copy of the element at `index`, or a default-constructed `t()` if `index >= m_length` or `m_element == nullptr`.



Returns the element at the specified position with bounds checking.

#### `array.capacity()`

* Returns: `<size_t>` The number of elements the currently allocated buffer can hold without reallocating.



#### `array.capacity(capacity)`

* `capacity` `<const size_t>` New buffer capacity.
* Returns: `<void>`



Resizes the internal buffer capacity. If `capacity == m_capacity`, does nothing. If `capacity == 0`, frees the buffer and resets both `m_capacity` and `m_length` to `0`. Otherwise, allocates a new value-initialized buffer of size `capacity`, copies up to `min(m_length, capacity)` elements, and truncates `m_length` if `capacity < m_length`.

#### `array.concat(value)`

* `value` `<const array<t>&>` The array to append.
* Returns: `<array<t>>` A new array containing the elements of `*this` followed by the elements of `value`.



Does not modify either operand.

#### `array.copy_within(value, start, end)`

* `value` `<const size_t>` Target index to copy elements to (clamped to `m_length`).
* `start` `<const size_t>` Inclusive start index of the sequence to copy (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index of the sequence to copy (clamped to `m_length`).
* Returns: `<array<t>>` A copy of the modified `*this` array.



Shallow-copies a slice of the array in place to another location within the same array without modifying its length. Handles overlapping source and target ranges safely.

#### `array.every(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for all elements (or if the array is empty); `false` if any call returns `false` or if `callback == nullptr` on a non-empty array.



#### `array.fill(value, start, end)`

* `value` `<const t&>` Value to assign to each position in the range.
* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<array<t>>` A copy of the modified `*this` array.



Fills elements in the range `[start, end)` in place with `value`.

#### `array.filter(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<array<t>>` A new array containing only the elements for which `callback` returns `true`.



Returns an empty array if `callback == nullptr`.

#### `array.find(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<t>` The first element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `array.find_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<size_t>` Index of the first element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `array.find_last(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<t>` The last element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `array.find_last_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<size_t>` Index of the last element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `array.for_each(callback)`

* `callback` `<const void (*)(const t& element, size_t index)>` Function invoked once for each element in order.
* Returns: `<void>`



Does nothing if `callback == nullptr`.

#### `array.includes(search, position)`

* `search` `<const t&>` Element value to search for.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<bool>` `true` if `search` is found (using `operator==`) at or after `position`, otherwise `false`.



#### `array.index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<size_t>` Index of the first occurrence of `search` at or after `position`, or `static_cast<size_t>(-1)` if not found.



#### `array.last_index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Maximum index to inspect (clamped to `m_length - 1`).
* Returns: `<size_t>` Index of the last occurrence of `search` at or before `position`, or `static_cast<size_t>(-1)` if the array is empty or `search` is not found.



#### `array.length()`

* Returns: `<size_t>` The number of elements currently stored in the array.



#### `array.length(length)`

* `length` `<const size_t>` New length for the array.
* Returns: `<void>`



Changes the array length. If `length == m_length`, does nothing. If `length == 0`, frees the buffer and resets both `m_length` and `m_capacity` to `0`. When `length > m_capacity` or `length * 4 <= m_capacity`, reallocates with `new_cap = length * 2` and copies existing elements. Otherwise, updates `m_length` in place and value-initializes any newly added positions.

#### `array.map(callback)`

* `callback` `<const t (*)(const t& element, size_t index)>` Transformation function returning a value of type `t`.
* Returns: `<array<t>>` A new array populated with the return values of `callback` for each element.



Returns an empty array if `callback == nullptr` or the array is empty.

#### `array.reduce<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from left to right.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the array is empty).



#### `array.reduce_right<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from right to left.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the array is empty).



#### `array.reverse()`

* Returns: `<array<t>>` A copy of the reversed `*this` array.



Reverses the order of elements in place.

#### `array.slice(start, end)`

* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<array<t>>` A new array containing elements in `[start, end)`, or an empty array if `start >= end`.



#### `array.some(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for at least one element, otherwise `false` (including when `callback == nullptr`).



#### `array.sort(callback)`

* `callback` `<const bool (*)(const t& a, const t& b)>` Comparator returning `true` if `a` should appear before `b`.
* Returns: `<array<t>>` A copy of the sorted `*this` array.



Sorts the array in place using a bottom-up merge sort. If `callback == nullptr` or `m_length <= 1`, returns a copy of `*this` unchanged.

#### `array.splice(start, count, ...value)`

* Template parameter pack: `Args...` Types convertible to `t` via `static_cast<t>`.
* `start` `<const size_t>` Starting index at which to change the array (clamped to `m_length`).
* `count` `<const size_t>` Number of elements to remove (clamped to `m_length - start`).
* `value` `<const Args&...>` Optional elements to insert at `start`.
* Returns: `<array<t>>` A new array with `count` elements removed starting at `start` and the supplied `value` arguments inserted in their place, or an empty array if the resulting length is `0`.



Does not modify `*this`.

#### `array.with(index, element)`

* `index` `<const size_t>` Index of the element to replace.
* `element` `<const t&>` Replacement value.
* Returns: `<array<t>>` A new copy of `*this` with the element at `index` replaced by `element`.



Does not modify `*this`. If `index >= m_length`, returns an unmodified copy of `*this`.

---

### Operators

#### `operator+(other)`

* `other` `<const array<t>&>`
* Returns: `<array<t>>` A new array containing `*this` concatenated with `other`.



#### `operator=(other)` (copy assignment)

* `other` `<const array&>`
* Returns: `<array<t>&>` Reference to `*this`.



Deep-copies `other` into a newly allocated buffer before freeing the existing buffer. Safe for self-assignment.

#### `operator=(other)` (move assignment)

* `other` `<array&&>`
* Returns: `<array<t>&>` Reference to `*this`.



Frees the current buffer, takes ownership of `other.m_element`, `other.m_length`, and `other.m_capacity`, and resets `other` to `m_element = nullptr`, `m_length = 0`, and `m_capacity = 0`. Safe for self-assignment.

#### `operator+=(other)`

* `other` `<const array<t>&>`
* Returns: `<array<t>&>` Reference to `*this`.



Appends the elements of `other` to `*this` in place. Reallocates with `new_cap = new_len * 2` if `m_length + other.m_length > m_capacity`; otherwise writes directly into the existing buffer. No-op if `other.m_length == 0`.

#### `operator==(other)`

* `other` `<const array<t>&>`
* Returns: `<bool>` `true` if both arrays have the same length and all corresponding elements compare equal via `operator==`, otherwise `false`.



#### `operator!=(other)`

* `other` `<const array<t>&>`
* Returns: `<bool>` `true` if the arrays differ in length or any corresponding element compares unequal, otherwise `false`.



#### `operator[](index)`

* `index` `<const size_t>`
* Returns: `<t&>` Mutable reference to the element at `m_element[index]`.



Performs **no bounds checking**. Use `array.at(index)` when bounds safety is required.