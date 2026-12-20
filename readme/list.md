# List (`stimela::list`)

Header: `<stimela/list.hpp>` (depends on `<stimela/standard.hpp>`)

The `stimela::list<t>` template class provides a dynamically allocated, doubly linked list with resizable node capacity, construction helpers, search, iteration, and transformation methods modeled closely on JavaScript array utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/list.hpp>

stimela::list<int> numbers = {1, 2, 3};
int first = numbers.at(0); // 1

```

---

## Class: `stimela::list<t>`

A `<stimela::list<t>>` object manages a doubly linked chain of `node_t` structs (each storing `prev`, `element`, and `next`), tracks the head pointer (`node_t* m_head`), tracks the number of active elements (`size_t m_length`), and tracks the total number of allocated nodes (`size_t m_capacity`).

Instances are created via one of the provided constructors and automatically deallocate all nodes upon destruction. Copy operations perform a deep copy of the node chain, while move operations transfer ownership and leave the moved-from instance with `m_capacity = 0`, `m_length = 0`, and `m_head = nullptr`.

---

### Constructors & Destructor

#### `list()`

Constructs an empty list with `m_capacity` set to `0`, `m_length` set to `0`, and `m_head` set to `nullptr`.

#### `list(length)`

* `length` `<const size_t>`



Constructs a list of the specified `length`. If `length == 0`, initializes an empty list (`m_capacity = 0`, `m_head = nullptr`). Otherwise, allocates a doubly linked chain of `m_capacity = length * 2` value-initialized nodes.

#### `list(initializer_list)`

* `initializer_list` `<const std::initializer_list<t>&>`



Constructs a list from a braced list of elements. If empty, initializes `m_capacity = 0` and `m_head = nullptr`; otherwise, allocates `m_capacity = m_length * 2` nodes, copying each element in order and value-initializing the remaining spare nodes.

```cpp
stimela::list<int> items = {10, 20, 30};

```

#### `list(other)`

* `other` `<const list&>`



Copy constructor. If `other.m_capacity == 0` or `other.m_head == nullptr`, initializes an empty list. Otherwise, allocates a new chain of `other.m_capacity` nodes and deep-copies the first `other.m_length` elements from `other`, value-initializing any remaining nodes.

#### `list(other)`

* `other` `<list&&>`



Move constructor. Transfers ownership of `other`'s node chain without allocating, and resets `other` to `m_capacity = 0`, `m_length = 0`, and `m_head = nullptr`.

#### `~list()`

Destructor. Iterates through the linked list starting at `m_head`, deletes each node, and resets `m_head = nullptr`, `m_length = 0`, and `m_capacity = 0`.

---

### Methods

> **Note:** None of the member functions in `stimela::list<t>` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `list.at(index)`

* `index` `<const size_t>` Zero-based element index.
* Returns: `<t>` A copy of the element at `index`, or a default-constructed `t()` if `index >= m_length` or `m_head == nullptr`.



Traverses from `m_head` to return the element at the specified position with bounds checking.

#### `list.capacity()`

* Returns: `<size_t>` The number of nodes currently allocated in the list.



#### `list.capacity(capacity)`

* `capacity` `<const size_t>` New node capacity.
* Returns: `<void>`



Resizes the allocated node chain. If `capacity == m_capacity`, does nothing. If `capacity == 0`, deletes all nodes and resets `m_head = nullptr`, `m_capacity = 0`, and `m_length = 0`. When increasing capacity, appends new value-initialized nodes to the tail. When decreasing capacity, deletes excess trailing nodes and truncates `m_length` if `m_length > capacity`.

#### `list.concat(value)`

* `value` `<const list<t>&>` The list to append.
* Returns: `<list<t>>` A new list containing the elements of `*this` followed by the elements of `value`.



Does not modify either operand.

#### `list.copy_within(target, start, end)`

* `target` `<const size_t>` Target index to copy elements to (clamped to `m_length`).
* `start` `<const size_t>` Inclusive start index of the sequence to copy (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index of the sequence to copy (clamped to `m_length`).
* Returns: `<list<t>>` A copy of the modified `*this` list.



Shallow-copies element values from `[start, end)` to `target` within the same list without modifying its length. Handles overlapping source and target ranges safely by copying backward via `prev` pointers when `target > start && target < start + count`.

#### `list.every(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for all elements (or if the list is empty); `false` if any call returns `false` or if `callback == nullptr` on a non-empty list.



#### `list.fill(target, start, end)`

* `target` `<const t&>` Value to assign to each position in the range.
* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<list<t>>` A copy of the modified `*this` list.



Fills elements in the range `[start, end)` in place with `target`.

#### `list.filter(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<list<t>>` A new list containing only the elements for which `callback` returns `true`.



Returns an empty list if `callback == nullptr` or the list is empty. Dynamically expands the result list's node capacity with `new_cap = (result.m_length + 1) * 2` as matching elements are added.

#### `list.find(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<t>` The first element for which `callback` returns `true`, or a default-constructed `t()` if none match or `callback == nullptr`.



#### `list.find_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<size_t>` Index of the first element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match or `callback == nullptr`.



#### `list.find_last(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<t>` The last element for which `callback` returns `true`, or a default-constructed `t()` if none match, the list is empty, or `callback == nullptr`.



#### `list.find_last_index(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked from the last element backward.
* Returns: `<size_t>` Index of the last element for which `callback` returns `true`, or `static_cast<size_t>(-1)` if none match, the list is empty, or `callback == nullptr`.



#### `list.for_each(callback)`

* `callback` `<const void (*)(const t& element, size_t index)>` Function invoked once for each element in order.
* Returns: `<void>`



Does nothing if `callback == nullptr`.

#### `list.includes(search, position)`

* `search` `<const t&>` Element value to search for.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<bool>` `true` if `search` is found (using `operator==`) at or after `position`, otherwise `false`.



#### `list.index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Starting index for the search.
* Returns: `<size_t>` Index of the first occurrence of `search` at or after `position`, or `static_cast<size_t>(-1)` if `position >= m_length` or `search` is not found.



#### `list.last_index_of(search, position)`

* `search` `<const t&>` Element value to locate.
* `position` `<const size_t>` Maximum index to inspect (clamped to `m_length - 1`).
* Returns: `<size_t>` Index of the last occurrence of `search` at or before `position`, or `static_cast<size_t>(-1)` if the list is empty or `search` is not found.



#### `list.length()`

* Returns: `<size_t>` The number of active elements currently stored in the list.



#### `list.length(length)`

* `length` `<const size_t>` New length for the list.
* Returns: `<void>`



Changes the active length of the list. If `length == m_length`, does nothing. If `length == 0`, deletes all nodes and resets `m_head = nullptr`, `m_length = 0`, and `m_capacity = 0`. When `length > m_capacity`, grows capacity to `length * 2` by appending value-initialized nodes. When `length * 4 <= m_capacity`, shrinks capacity to `length * 2` by deleting trailing nodes. Otherwise, updates `m_length` in place and value-initializes any newly exposed positions.

#### `list.map(callback)`

* `callback` `<const t (*)(const t& element, size_t index)>` Transformation function returning a value of type `t`.
* Returns: `<list<t>>` A new list populated with the return values of `callback` for each element.



Returns an empty list if `callback == nullptr` or the list is empty.

#### `list.reduce<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from left to right.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the list is empty).



#### `list.reduce_right<u>(callback, initial)`

* Template parameter: `u` Accumulator and return type.
* `callback` `<const u (*)(const u& accumulator, const t& element, const size_t index)>` Reducer function invoked from right to left.
* `initial` `<const u&>` Initial value of the accumulator.
* Returns: `<u>` The final accumulated value (or `initial` if `callback == nullptr` or the list is empty).



#### `list.reverse()`

* Returns: `<list<t>>` A copy of the reversed `*this` list.



Reverses the order of element values in place by swapping from both ends inward.

#### `list.slice(start, end)`

* `start` `<const size_t>` Inclusive start index (clamped to `m_length`).
* `end` `<const size_t>` Exclusive end index (clamped to `m_length`).
* Returns: `<list<t>>` A new list containing elements in `[start, end)`, or an empty list if `start >= end`.



#### `list.some(callback)`

* `callback` `<const bool (*)(const t& element, size_t index)>` Predicate function invoked for each element.
* Returns: `<bool>` `true` if `callback` returns `true` for at least one element, otherwise `false` (including when `callback == nullptr`).



#### `list.sort(callback)`

* `callback` `<const bool (*)(const t& a, const t& b)>` Comparator returning `true` if `a` should appear before `b`.
* Returns: `<list<t>>` A copy of the sorted `*this` list.



Copies elements into a temporary array, sorts them using a bottom-up merge sort, writes the sorted values back into the existing list nodes, and frees the temporary arrays. If `callback == nullptr` or `m_length <= 1`, returns a copy of `*this` unchanged.

#### `list.splice(start, count, ...value)`

* Template parameter pack: `Args...` Types convertible to `t` via `static_cast<t>`.
* `start` `<const size_t>` Starting index at which to change the list (clamped to `m_length`).
* `count` `<const size_t>` Number of elements to remove (clamped to `m_length - start`).
* `value` `<const Args&...>` Optional elements to insert at `start`.
* Returns: `<list<t>>` A new list with `count` elements removed starting at `start` and the supplied `value` arguments inserted in their place, or an empty list if the resulting length is `0`.



Does not modify `*this`.

#### `list.with(index, element)`

* `index` `<const size_t>` Index of the element to replace.
* `element` `<const t&>` Replacement value.
* Returns: `<list<t>>` A new copy of `*this` with the element at `index` replaced by `element`.



Does not modify `*this`. If `index >= m_length`, returns an unmodified copy of `*this`.

---

### Operators

#### `operator+(other)`

* `other` `<const list<t>&>`
* Returns: `<list<t>>` A new list containing `*this` concatenated with `other`.



#### `operator=(other)` (copy assignment)

* `other` `<const list&>`
* Returns: `<list<t>&>` Reference to `*this`.



Deep-copies `other` into a newly allocated node chain before deleting the existing nodes. Safe for self-assignment.

#### `operator=(other)` (move assignment)

* `other` `<list&&>`
* Returns: `<list<t>&>` Reference to `*this`.



Deletes the current node chain, takes ownership of `other.m_head`, `other.m_length`, and `other.m_capacity`, and resets `other` to `m_head = nullptr`, `m_length = 0`, and `m_capacity = 0`. Safe for self-assignment.

#### `operator+=(other)`

* `other` `<const list<t>&>`
* Returns: `<list<t>&>` Reference to `*this`.



Appends the elements of `other` to `*this` in place. Rebuilds the node chain with `new_cap = new_len * 2` if `m_length + other.m_length > m_capacity`; otherwise writes directly into the existing spare nodes. No-op if `other.m_length == 0`.

#### `operator==(other)`

* `other` `<const list<t>&>`
* Returns: `<bool>` `true` if both lists have the same length and all corresponding elements compare equal via `operator==`, otherwise `false`.



#### `operator!=(other)`

* `other` `<const list<t>&>`
* Returns: `<bool>` `true` if the lists differ in length or any corresponding element compares unequal, otherwise `false`.



#### `operator[](index)`

* `index` `<const size_t>`
* Returns: `<t>` A copy of the element at `index`, or a default-constructed `t()` if `index >= m_length` or `m_head == nullptr`.



Unlike a raw reference subscript operator, this operator returns by value and performs bounds checking identical to `list.at(index)`.