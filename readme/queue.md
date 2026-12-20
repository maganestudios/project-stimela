# Queue (`stimela::queue`)

Header: `<stimela/queue.hpp>` (depends on `<stimela/standard.hpp>`)

The `stimela::queue<t>` template class provides a dynamically allocated, resizable queue with LIFO `push`/`pop` operations, construction helpers, search, iteration, and transformation methods modeled closely on JavaScript array utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/queue.hpp>

stimela::queue<int> numbers = {1, 2, 3};
numbers.push(4);
int back = numbers.pop(); // 4

```

---

## Class: `stimela::queue<t>`

A `<stimela::queue<t>>` object owns a dynamically allocated buffer of elements (`t* m_element`), tracks the number of active elements (`size_t m_length`), and tracks the allocated buffer capacity (`size_t m_capacity`).

Instances are created via one of the provided constructors and automatically release their buffer upon destruction. Copy operations perform a deep copy, while move operations transfer ownership and leave the moved-from instance with `m_capacity = 0`, `m_length = 0`, and `m_element = nullptr`.

---

### Constructors & Destructor

#### `queue()`

Constructs an empty queue with `m_capacity` set to `0`, `m_length` set to `0`, and `m_element` set to `nullptr`.

#### `queue(length)`

* `length` `<const size_t>`



Constructs a queue of the specified `length`. If `length == 0`, initializes an empty queue (`m_capacity = 0`, `m_element = nullptr`). Otherwise, allocates a value-initialized buffer with `m_capacity = length * 2`.

#### `queue(initializer_list)`

* `initializer_list` `<const std::initializer_list<t>&>`



Constructs a queue from a braced list of elements. If empty, initializes `m_capacity = 0` and `m_element = nullptr`; otherwise, allocates `m_capacity = m_length * 2` and copies each element in order.

```cpp
stimela::queue<int> q = {10, 20, 30};

```

#### `queue(other)`

* `other` `<const queue&>`



Copy constructor. Allocates a new buffer of size `other.m_capacity` (if non-zero) and deep-copies the first `other.m_length` elements from `other`.

#### `queue(other)`

* `other` `<queue&&>`



Move constructor. Transfers ownership of `other`'s buffer without allocating, and resets `other` to `m_capacity = 0`, `m_length = 0`, and `m_element = nullptr`.

#### `~queue()`

Destructor. Frees `m_element` with `delete[]`, sets `m_element` to `nullptr`, and resets `m_length` and `m_capacity` to `0`.

---

### Methods

> **Note:** None of the member functions in `stimela::queue<t>` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `queue.at(index)`

* `index` `<const size_t>` Zero-based element index.
* Returns: `<t>` A copy of the element at `index`, or a default-constructed `t()` if `index >= m_length` or `m_element == nullptr`.



Returns the element at the specified position with bounds checking.

#### `queue.capacity()`

* Returns: `<size_t>` The number of elements the currently allocated buffer can hold without reallocating.



#### `queue.capacity(capacity)`

* `capacity` `<const size_t>` New buffer capacity.
* Returns: `<void>`



Resizes the internal buffer capacity. If `capacity == m_capacity`, does nothing. If `capacity == 0`, frees the buffer and resets both `m_capacity` and `m_length` to `0`. Otherwise, allocates a new value-initialized buffer of size `capacity`, copies up to `min(m_length, capacity)` elements, and truncates `m_length` if `capacity < m_length`.

#### `queue.concat(value)`

* `value` `<const queue<t>&>` The queue to append.
* Returns: `<queue<t>>` A new queue containing the elements of `*this` followed by the elements of `value`.



Does not modify either operand.

#### `queue.copy_within(value, start, end)`

* `value` `<const size_t>` Target index to copy elements to (clamped to `m_length`).
* `start` `<const size_t>` Inclusive start index of the sequence to copy (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index of the sequence to copy (clamped to `m_length`).
* Returns: `<queue<t>>` A copy of the modified `*this` queue.



Shallow-copies a slice of the queue in place to another location within the same queue without modifying its length. Handles overlapping source and target ranges safely.

#### `queue.every(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for all elements (or if the queue is empty); `false` if any call returns `false` or if `callback == nullptr` on a non-empty queue.



#### `queue.fill(value, start, end)`

* `value` `<const t&>` Value to assign to each position in the range.
* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<queue<t>>` A copy of the modified `*this` queue.



Fills elements in the range `[start, end)` in place with `value`.

#### `queue.filter(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<queue<t>>` A new queue containing only the elements for which `callback` returns `true`.



Returns an empty queue if `callback == nullptr`.

#### `queue.find(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<t>` The first element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `queue.find_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<size_t>` Index of the first element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `queue.find_last(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<t>` The last element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `queue.find_last_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<size_t>` Index of the last element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `queue.for_each(callback)`

* `callback` `<const void (*)(const t& element, size_t index)>` Function invoked once for each element in order.
* Returns: `<void>`



Does nothing if `callback == nullptr`.

#### `queue.includes(search, position)`

* `search` `<const t&>` Element value to search for.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<bool>` `true` if `search` is found (using `operator==`) at or after `position`, otherwise `false`.



#### `queue.index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<size_t>` Index of the first occurrence of `search` at or after `position`, or `static_cast<size_t>(-1)` if not found.



#### `queue.last_index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Maximum index to inspect (clamped to `m_length - 1`).
* Returns: `<size_t>` Index of the last occurrence of `search` at or before `position`, or `static_cast<size_t>(-1)` if the queue is empty or `search` is not found.



#### `queue.length()`

* Returns: `<size_t>` The number of elements currently stored in the queue.



#### `queue.length(length)`

* `length` `<const size_t>` New length for the queue.
* Returns: `<void>`



Changes the queue length. If `length == m_length`, does nothing. If `length == 0`, frees the buffer and resets both `m_length` and `m_capacity` to `0`. When `length > m_capacity` or `length * 4 <= m_capacity`, reallocates with `new_cap = length * 2` and copies existing elements. Otherwise, updates `m_length` in place and value-initializes any newly added positions.

#### `queue.map(callback)`

* `callback` `<const t (*)(const t& element, size_t index)>` Transformation function returning a value of type `t`.
* Returns: `<queue<t>>` A new queue populated with the return values of `callback` for each element.



Returns an empty queue if `callback == nullptr` or the queue is empty.

#### `queue.pop()`

* Returns: `<t>` The element removed from the back (end) of the queue, or a default-constructed `t()` if `m_length == 0` or `m_element == nullptr`.



Decrements `m_length` and removes and returns the last element (`m_element[m_length]`). If the queue becomes empty, frees the buffer and resets `m_element = nullptr` and `m_capacity = 0`. If `m_length * 4 <= m_capacity`, reallocates with `new_cap = m_length * 2` and copies the remaining elements into the new buffer.

#### `queue.push(value)`

* `value` `<const t&>` Element to add to the back (end) of the queue.
* Returns: `<void>`



Appends `value` to the end of the queue. If `m_length >= m_capacity`, allocates a new buffer with `new_cap = (m_length + 1) * 2`, copies existing elements, writes `value`, frees the old buffer, and increments `m_length`. Otherwise, writes directly into `m_element[m_length++]`.

#### `queue.reduce<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from left to right.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the queue is empty).



#### `queue.reduce_right<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from right to left.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the queue is empty).



#### `queue.reverse()`

* Returns: `<queue<t>>` A copy of the reversed `*this` queue.



Reverses the order of elements in place.

#### `queue.slice(start, end)`

* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<queue<t>>` A new queue containing elements in `[start, end)`, or an empty queue if `start >= end`.



#### `queue.some(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for at least one element, otherwise `false` (including when `callback == nullptr`).



#### `queue.sort(callback)`

* `callback` `<const bool (*)(const t& a, const t& b)>` Comparator returning `true` if `a` should appear before `b`.
* Returns: `<queue<t>>` A copy of the sorted `*this` queue.



Sorts the queue in place using a bottom-up merge sort. If `callback == nullptr` or `m_length <= 1`, returns a copy of `*this` unchanged.

#### `queue.splice(start, count, ...value)`

* Template parameter pack: `Args...` Types convertible to `t` via `static_cast<t>`.
* `start` `<const size_t>` Starting index at which to change the queue (clamped to `m_length`).
* `count` `<const size_t>` Number of elements to remove (clamped to `m_length - start`).
* `value` `<const Args&...>` Optional elements to insert at `start`.
* Returns: `<queue<t>>` A new queue with `count` elements removed starting at `start` and the supplied `value` arguments inserted in their place, or an empty queue if the resulting length is `0`.



Does not modify `*this`.

#### `queue.with(index, element)`

* `index` `<const size_t>` Index of the element to replace.
* `element` `<const t&>` Replacement value.
* Returns: `<queue<t>>` A new copy of `*this` with the element at `index` replaced by `element`.



Does not modify `*this`. If `index >= m_length`, returns an unmodified copy of `*this`.

---

### Operators

#### `operator+(other)`

* `other` `<const queue<t>&>`
* Returns: `<queue<t>>` A new queue containing `*this` concatenated with `other`.



#### `operator=(other)` (copy assignment)

* `other` `<const queue&>`
* Returns: `<queue<t>&>` Reference to `*this`.



Deep-copies `other` into a newly allocated buffer before freeing the existing buffer. Safe for self-assignment.

#### `operator=(other)` (move assignment)

* `other` `<queue&&>`
* Returns: `<queue<t>&>` Reference to `*this`.



Frees the current buffer, takes ownership of `other.m_element`, `other.m_length`, and `other.m_capacity`, and resets `other` to `m_element = nullptr`, `m_length = 0`, and `m_capacity = 0`. Safe for self-assignment.

#### `operator+=(other)`

* `other` `<const queue<t>&>`
* Returns: `<queue<t>&>` Reference to `*this`.



Appends the elements of `other` to `*this` in place. Reallocates with `new_cap = new_len * 2` if `m_length + other.m_length > m_capacity`; otherwise writes directly into the existing buffer. No-op if `other.m_length == 0`.

#### `operator==(other)`

* `other` `<const queue<t>&>`
* Returns: `<bool>` `true` if both queues have the same length and all corresponding elements compare equal via `operator==`, otherwise `false`.



#### `operator!=(other)`

* `other` `<const queue<t>&>`
* Returns: `<bool>` `true` if the queues differ in length or any corresponding element compares unequal, otherwise `false`.



#### `operator[](index)`

* `index` `<const size_t>`
* Returns: `<t&>` Mutable reference to the element at `m_element[index]`.



Performs **no bounds checking**. Use `queue.at(index)` when bounds safety is required.