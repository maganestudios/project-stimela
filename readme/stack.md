# Stack (`stimela::stack`)

Header: `<stimela/stack.hpp>` (depends on `<stimela/standard.hpp>`)

The `stimela::stack<t>` template class provides a dynamically allocated, resizable stack with LIFO `push`/`pop` operations, construction helpers, search, iteration, and transformation methods modeled closely on JavaScript array utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/stack.hpp>

stimela::stack<int> numbers = {1, 2, 3};
numbers.push(4);
int top = numbers.pop(); // 4

```

---

## Class: `stimela::stack<t>`

A `<stimela::stack<t>>` object owns a dynamically allocated buffer of elements (`t* m_element`), tracks the number of active elements (`size_t m_length`), and tracks the allocated buffer capacity (`size_t m_capacity`).

Instances are created via one of the provided constructors and automatically release their buffer upon destruction. Copy operations perform a deep copy, while move operations transfer ownership and leave the moved-from instance with `m_capacity = 0`, `m_length = 0`, and `m_element = nullptr`.

---

### Constructors & Destructor

#### `stack()`

Constructs an empty stack with `m_capacity` set to `0`, `m_length` set to `0`, and `m_element` set to `nullptr`.

#### `stack(length)`

* `length` `<const size_t>`



Constructs a stack of the specified `length`. If `length == 0`, initializes an empty stack (`m_capacity = 0`, `m_element = nullptr`). Otherwise, allocates a value-initialized buffer with `m_capacity = length * 2`.

#### `stack(initializer_list)`

* `initializer_list` `<const std::initializer_list<t>&>`



Constructs a stack from a braced list of elements. If empty, initializes `m_capacity = 0` and `m_element = nullptr`; otherwise, allocates `m_capacity = m_length * 2` and copies each element in order.

```cpp
stimela::stack<int> s = {10, 20, 30};

```

#### `stack(other)`

* `other` `<const stack&>`



Copy constructor. Allocates a new buffer of size `other.m_capacity` (if non-zero) and deep-copies the first `other.m_length` elements from `other`.

#### `stack(other)`

* `other` `<stack&&>`



Move constructor. Transfers ownership of `other`'s buffer without allocating, and resets `other` to `m_capacity = 0`, `m_length = 0`, and `m_element = nullptr`.

#### `~stack()`

Destructor. Frees `m_element` with `delete[]`, sets `m_element` to `nullptr`, and resets `m_length` and `m_capacity` to `0`.

---

### Methods

> **Note:** None of the member functions in `stimela::stack<t>` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `stack.at(index)`

* `index` `<const size_t>` Zero-based element index.
* Returns: `<t>` A copy of the element at `index`, or a default-constructed `t()` if `index >= m_length` or `m_element == nullptr`.



Returns the element at the specified position with bounds checking.

#### `stack.capacity()`

* Returns: `<size_t>` The number of elements the currently allocated buffer can hold without reallocating.



#### `stack.capacity(capacity)`

* `capacity` `<const size_t>` New buffer capacity.
* Returns: `<void>`



Resizes the internal buffer capacity. If `capacity == m_capacity`, does nothing. If `capacity == 0`, frees the buffer and resets both `m_capacity` and `m_length` to `0`. Otherwise, allocates a new value-initialized buffer of size `capacity`, copies up to `min(m_length, capacity)` elements, and truncates `m_length` if `capacity < m_length`.

#### `stack.concat(value)`

* `value` `<const stack<t>&>` The stack to append.
* Returns: `<stack<t>>` A new stack containing the elements of `*this` followed by the elements of `value`.



Does not modify either operand.

#### `stack.copy_within(value, start, end)`

* `value` `<const size_t>` Target index to copy elements to (clamped to `m_length`).
* `start` `<const size_t>` Inclusive start index of the sequence to copy (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index of the sequence to copy (clamped to `m_length`).
* Returns: `<stack<t>>` A copy of the modified `*this` stack.



Shallow-copies a slice of the stack in place to another location within the same stack without modifying its length. Handles overlapping source and target ranges safely.

#### `stack.every(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for all elements (or if the stack is empty); `false` if any call returns `false` or if `callback == nullptr` on a non-empty stack.



#### `stack.fill(value, start, end)`

* `value` `<const t&>` Value to assign to each position in the range.
* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<stack<t>>` A copy of the modified `*this` stack.



Fills elements in the range `[start, end)` in place with `value`.

#### `stack.filter(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<stack<t>>` A new stack containing only the elements for which `callback` returns `true`.



Returns an empty stack if `callback == nullptr`.

#### `stack.find(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<t>` The first element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `stack.find_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<size_t>` Index of the first element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `stack.find_last(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<t>` The last element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `stack.find_last_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<size_t>` Index of the last element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `stack.for_each(callback)`

* `callback` `<const void (*)(const t& element, size_t index)>` Function invoked once for each element in order.
* Returns: `<void>`



Does nothing if `callback == nullptr`.

#### `stack.includes(search, position)`

* `search` `<const t&>` Element value to search for.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<bool>` `true` if `search` is found (using `operator==`) at or after `position`, otherwise `false`.



#### `stack.index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<size_t>` Index of the first occurrence of `search` at or after `position`, or `static_cast<size_t>(-1)` if not found.



#### `stack.last_index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Maximum index to inspect (clamped to `m_length - 1`).
* Returns: `<size_t>` Index of the last occurrence of `search` at or before `position`, or `static_cast<size_t>(-1)` if the stack is empty or `search` is not found.



#### `stack.length()`

* Returns: `<size_t>` The number of elements currently stored in the stack.



#### `stack.length(length)`

* `length` `<const size_t>` New length for the stack.
* Returns: `<void>`



Changes the stack length. If `length == m_length`, does nothing. If `length == 0`, frees the buffer and resets both `m_length` and `m_capacity` to `0`. When `length > m_capacity` or `length * 4 <= m_capacity`, reallocates with `new_cap = length * 2` and copies existing elements. Otherwise, updates `m_length` in place and value-initializes any newly added positions.

#### `stack.map(callback)`

* `callback` `<const t (*)(const t& element, size_t index)>` Transformation function returning a value of type `t`.
* Returns: `<stack<t>>` A new stack populated with the return values of `callback` for each element.



Returns an empty stack if `callback == nullptr` or the stack is empty.

#### `stack.pop()`

* Returns: `<t>` The element removed from the top (end) of the stack, or a default-constructed `t()` if `m_length == 0` or `m_element == nullptr`.



Removes and returns the last element, decrementing `m_length`. If the stack becomes empty, frees the buffer and resets `m_element = nullptr` and `m_capacity = 0`. If `m_length * 4 <= m_capacity`, reallocates with `new_cap = m_length * 2` and copies the remaining elements.

#### `stack.push(value)`

* `value` `<const t&>` Element to add to the top (end) of the stack.
* Returns: `<void>`



Appends `value` to the end of the stack. If `m_length >= m_capacity`, allocates a new buffer with `new_cap = (m_length + 1) * 2`, copies existing elements, writes `value`, frees the old buffer, and increments `m_length`. Otherwise, writes directly into `m_element[m_length++]`.

#### `stack.reduce<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from left to right.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the stack is empty).



#### `stack.reduce_right<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from right to left.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the stack is empty).



#### `stack.reverse()`

* Returns: `<stack<t>>` A copy of the reversed `*this` stack.



Reverses the order of elements in place.

#### `stack.slice(start, end)`

* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<stack<t>>` A new stack containing elements in `[start, end)`, or an empty stack if `start >= end`.



#### `stack.some(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for at least one element, otherwise `false` (including when `callback == nullptr`).



#### `stack.sort(callback)`

* `callback` `<const bool (*)(const t& a, const t& b)>` Comparator returning `true` if `a` should appear before `b`.
* Returns: `<stack<t>>` A copy of the sorted `*this` stack.



Sorts the stack in place using a bottom-up merge sort. If `callback == nullptr` or `m_length <= 1`, returns a copy of `*this` unchanged.

#### `stack.splice(start, count, ...value)`

* Template parameter pack: `Args...` Types convertible to `t` via `static_cast<t>`.
* `start` `<const size_t>` Starting index at which to change the stack (clamped to `m_length`).
* `count` `<const size_t>` Number of elements to remove (clamped to `m_length - start`).
* `value` `<const Args&...>` Optional elements to insert at `start`.
* Returns: `<stack<t>>` A new stack with `count` elements removed starting at `start` and the supplied `value` arguments inserted in their place, or an empty stack if the resulting length is `0`.



Does not modify `*this`.

#### `stack.with(index, element)`

* `index` `<const size_t>` Index of the element to replace.
* `element` `<const t&>` Replacement value.
* Returns: `<stack<t>>` A new copy of `*this` with the element at `index` replaced by `element`.



Does not modify `*this`. If `index >= m_length`, returns an unmodified copy of `*this`.

---

### Operators

#### `operator+(other)`

* `other` `<const stack<t>&>`
* Returns: `<stack<t>>` A new stack containing `*this` concatenated with `other`.



#### `operator=(other)` (copy assignment)

* `other` `<const stack&>`
* Returns: `<stack<t>&>` Reference to `*this`.



Deep-copies `other` into a newly allocated buffer before freeing the existing buffer. Safe for self-assignment.

#### `operator=(other)` (move assignment)

* `other` `<stack&&>`
* Returns: `<stack<t>&>` Reference to `*this`.



Frees the current buffer, takes ownership of `other.m_element`, `other.m_length`, and `other.m_capacity`, and resets `other` to `m_element = nullptr`, `m_length = 0`, and `m_capacity = 0`. Safe for self-assignment.

#### `operator+=(other)`

* `other` `<const stack<t>&>`
* Returns: `<stack<t>&>` Reference to `*this`.



Appends the elements of `other` to `*this` in place. Reallocates with `new_cap = new_len * 2` if `m_length + other.m_length > m_capacity`; otherwise writes directly into the existing buffer. No-op if `other.m_length == 0`.

#### `operator==(other)`

* `other` `<const stack<t>&>`
* Returns: `<bool>` `true` if both stacks have the same length and all corresponding elements compare equal via `operator==`, otherwise `false`.



#### `operator!=(other)`

* `other` `<const stack<t>&>`
* Returns: `<bool>` `true` if the stacks differ in length or any corresponding element compares unequal, otherwise `false`.



#### `operator[](index)`

* `index` `<const size_t>`
* Returns: `<t&>` Mutable reference to the element at `m_element[index]`.



Performs **no bounds checking**. Use `stack.at(index)` when bounds safety is required.