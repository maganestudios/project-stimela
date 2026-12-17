# 5. stimela::list

`stimela::list<T>` is a templated doubly linked list class declared in namespace `stimela` (include guard `_stimela_list_hpp_`, depending on `<initializer_list>` and `<stimela/standard.hpp>`). It provides bidirectional node-based storage for elements of type `T` along with a set of query, transformation, and operator methods mirroring `stimela::array<T>`.

> Note: None of the methods in `stimela::list<T>` are marked `const`, and none define default parameter values. Every argument shown below must be passed explicitly, and methods must be called on non-`const` instances.

---

## 5.1. Constructors & Destructors

### 5.1.1. stimela::list::list

```cpp
stimela::list();

```

Creates an empty doubly linked list with a length of `0`, a capacity of `0`, and no allocated nodes.

Parameters:

* None.

```cpp
stimela::list(const list& other);

```

Copy constructor. Allocates a new chain of linked nodes duplicating every element from `other` in order and sets the capacity to twice the resulting length.

Parameters:

* `const list& other`: The existing `stimela::list<T>` instance to copy from.

```cpp
stimela::list(list&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s node chain, length, and capacity to the new list without allocating. Leaves `other` empty with a length and capacity of `0`.

Parameters:

* `list&& other`: An rvalue reference to the `stimela::list<T>` instance whose resources will be transferred.

```cpp
stimela::list(const size_t length);

```

Constructs a list containing `length` default-constructed `T()` nodes and sets the capacity to `length * 2`.

Parameters:

* `const size_t length`: The initial number of elements in the list.

```cpp
stimela::list(std::initializer_list<T> i_list);

```

Constructs a list from a brace-enclosed initializer list, allocating one node per element in order and setting the capacity to twice the list's size.

Parameters:

* `std::initializer_list<T> i_list`: The initializer list of elements to populate the list with.

### 5.1.2. stimela::list::~list

```cpp
~list();

```

Destructor. Traverses and deletes every dynamically allocated node in the list and resets its length and capacity to `0`.

Parameters:

* None.

---

## 5.2. Public Methods

### 5.2.1. stimela::list::at

```cpp
T at(const size_t index);

```

Performs bounds-checked read access by traversing from the head of the list to `index`. If `index` is out of range, safely returns a default-constructed `T()` instead of throwing an exception.

Parameters:

* `const size_t index`: The zero-based position of the element to retrieve.

Return Value:

* `T`: The element at `index`, or `T()` if `index` is greater than or equal to the list's length.

### 5.2.2. stimela::list::capacity

```cpp
size_t capacity();

```

Returns the tracked capacity value of the list.

Parameters:

* None.

Return Value:

* `size_t`: The current capacity of the list.

```cpp
void capacity(const size_t capacity);

```

Updates the list's capacity to the specified value. Does nothing if it matches the current capacity. If the new capacity is smaller than the current length, trailing nodes are deleted and the length is truncated to match `capacity`.

Parameters:

* `const size_t capacity`: The desired capacity value.

Return Value:

* `void`: This method does not return a value.

### 5.2.3. stimela::list::concat

```cpp
list<T> concat(const list<T>& value);

```

Joins the current list and `value` into a newly allocated list without modifying either operand.

Parameters:

* `const list<T>& value`: The list whose elements will be appended after the current list's elements.

Return Value:

* `list<T>`: A new `stimela::list<T>` containing all elements from the current list followed by all elements from `value`.

### 5.2.4. stimela::list::copyWithin

```cpp
list<T> copyWithin(const size_t target, const size_t start, const size_t end);

```

Returns a copy of the list with the slice from `start` up to `end` copied onto the range beginning at `target`, without changing the list's length or modifying the original instance. Out-of-bounds indices are clamped to the list's length, and copying stops at the end of the list.

Parameters:

* `const size_t target`: The zero-based destination index where copied elements will be placed.
* `const size_t start`: The inclusive zero-based starting index of the source range.
* `const size_t end`: The exclusive zero-based ending index of the source range.

Return Value:

* `list<T>`: A new `stimela::list<T>` with the copied range applied, or an unchanged copy if `start >= end` or `target` is out of bounds.

### 5.2.5. stimela::list::every

```cpp
bool every(const bool (*callback)(const T& element, size_t index));

```

Tests whether all elements in the list satisfy the predicate provided by `callback`. Returns `false` if `callback` is `nullptr` or if any element fails the check.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Function pointer invoked for each element and its zero-based index.

Return Value:

* `bool`: `true` if `callback` returns `true` for every element (or if the list is empty with a non-null callback); otherwise `false`.

### 5.2.6. stimela::list::fill

```cpp
list<T> fill(const T& target, const size_t start, const size_t end);

```

Creates a copy of the list and overwrites elements in the half-open range `[start, end)` with `target`. Both boundary indices are clamped to the list's length.

Parameters:

* `const T& target`: The value to assign to each position in the specified range.
* `const size_t start`: The inclusive zero-based starting index.
* `const size_t end`: The exclusive zero-based ending index.

Return Value:

* `list<T>`: A new `stimela::list<T>` with the specified range filled with `target`.

### 5.2.7. stimela::list::filter

```cpp
list<T> filter(const bool (*callback)(const T& element, size_t index));

```

Creates a new list containing only the elements for which `callback` returns `true`, preserving their relative order. Makes two passes so the result is allocated with the exact number of matching nodes.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `list<T>`: A new `stimela::list<T>` containing all matching elements, or an empty list if `callback` is `nullptr` or no elements match.

### 5.2.8. stimela::list::find

```cpp
T find(const bool (*callback)(const T& element, size_t index));

```

Scans forward through the list and returns the first element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `T`: The first matching element, or a default-constructed `T()` if `callback` is `nullptr` or no element matches.

### 5.2.9. stimela::list::findIndex

```cpp
size_t findIndex(const bool (*callback)(const T& element, size_t index));

```

Scans forward through the list and returns the zero-based index of the first element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `size_t`: The zero-based index of the first matching element, or `static_cast<size_t>(-1)` if `callback` is `nullptr` or no element matches.

### 5.2.10. stimela::list::findLast

```cpp
T findLast(const bool (*callback)(const T& element, size_t index));

```

Traverses to the tail of the list and scans backward to return the last element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `T`: The last matching element, or a default-constructed `T()` if `callback` is `nullptr`, the list is empty, or no element matches.

### 5.2.11. stimela::list::findLastIndex

```cpp
size_t findLastIndex(const bool (*callback)(const T& element, size_t index));

```

Traverses to the tail of the list and scans backward to return the zero-based index of the last element for which `callback` returns `true`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `size_t`: The zero-based index of the last matching element, or `static_cast<size_t>(-1)` if `callback` is `nullptr`, the list is empty, or no element matches.

### 5.2.12. stimela::list::forEach

```cpp
void forEach(const void (*callback)(const T& element, size_t index));

```

Invokes `callback` once for each element in the list in ascending index order. Safely does nothing if `callback` is `nullptr`.

Parameters:

* `const void (*callback)(const T& element, size_t index)`: Function pointer executed for each element and its zero-based index.

Return Value:

* `void`: This method does not return a value.

### 5.2.13. stimela::list::includes

```cpp
bool includes(const T& search, const size_t position);

```

Checks whether `search` exists in the list at or after `position` using `operator==`.

Parameters:

* `const T& search`: The element value to search for.
* `const size_t position`: The zero-based index at which to begin searching.

Return Value:

* `bool`: `true` if `search` is found at or after `position`; otherwise `false` (including when `position` is out of bounds).

### 5.2.14. stimela::list::indexOf

```cpp
size_t indexOf(const T& search, const size_t position);

```

Searches forward starting at `position` for the first element equal to `search` (via `operator==`).

Parameters:

* `const T& search`: The element value to locate.
* `const size_t position`: The zero-based index where the forward search begins.

Return Value:

* `size_t`: The zero-based index of the first matching element, or `static_cast<size_t>(-1)` if `position` is out of bounds or no match is found.

### 5.2.15. stimela::list::lastIndexOf

```cpp
list<T> lastIndexOf(const T& search, const size_t position);

```

Searches backward starting from `min(position, length - 1)` down to `0` for the last element equal to `search`.

Parameters:

* `const T& search`: The element value to locate.
* `const size_t position`: The maximum zero-based index to search backward from.

Return Value:

* `list<T>`: A 1-element list containing the found index cast to `T`, or an empty list if the list is empty or no match is found.

### 5.2.16. stimela::list::length

```cpp
size_t length();

```

Returns the current number of elements stored in the list.

Parameters:

* None.

Return Value:

* `size_t`: The number of elements in the list.

```cpp
void length(const size_t length);

```

Resizes the list to the specified number of nodes and updates its capacity to `length * 2`. Setting `length` to `0` deletes all nodes and resets capacity to `0`. Shrinking deletes trailing nodes, and growing appends default-constructed `T()` nodes to the tail.

Parameters:

* `const size_t length`: The new number of elements for the list.

Return Value:

* `void`: This method does not return a value.

### 5.2.17. stimela::list::map

```cpp
list<T> map(const T (*callback)(const T& element, size_t index));

```

Creates a new list populated with the results of calling `callback` on every element of the current list.

Parameters:

* `const T (*callback)(const T& element, size_t index)`: Transformation function pointer invoked for each element and its index.

Return Value:

* `list<T>`: A new `stimela::list<T>` of the same length containing the transformed elements, or an empty list if `callback` is `nullptr`.

### 5.2.18. stimela::list::reduce

```cpp
template <typename U>
U reduce(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial);

```

Folds all elements of the list from left to right into a single accumulated value of type `U`, starting from `initial`. If `callback` is `nullptr`, returns `initial` unchanged.

Parameters:

* `const U (*callback)(const U& accumulator, const T& element, const size_t index)`: Reducer function pointer applied to each element in ascending index order.
* `const U& initial`: The initial accumulator value.

Return Value:

* `U`: The final accumulated result after processing all elements.

### 5.2.19. stimela::list::reduceRight

```cpp
template <typename U>
list<T> reduceRight(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial);

```

Folds all elements of the list from right to left into a single accumulated value of type `U`, starting from `initial`. If `callback` is `nullptr` or the list is empty, `initial` is kept as the accumulated result.

Parameters:

* `const U (*callback)(const U& accumulator, const T& element, const size_t index)`: Reducer function pointer applied to each element in descending index order.
* `const U& initial`: The initial accumulator value.

Return Value:

* `list<T>`: A 1-element list containing the final accumulator cast to `T`.

### 5.2.20. stimela::list::reverse

```cpp
list<T> reverse();

```

Creates a new list containing the same elements as the current list in reverse order, without mutating the original instance.

Parameters:

* None.

Return Value:

* `list<T>`: A new `stimela::list<T>` with the elements reversed.

### 5.2.21. stimela::list::slice

```cpp
list<T> slice(const size_t start, const size_t end);

```

Extracts a contiguous sub-list from `start` up to (but not including) `end`. Both boundary indices are clamped to the list's length.

Parameters:

* `const size_t start`: The inclusive zero-based starting index.
* `const size_t end`: The exclusive zero-based ending index.

Return Value:

* `list<T>`: A new `stimela::list<T>` containing the selected range, or an empty list if the clamped `start` is greater than or equal to `end`.

### 5.2.22. stimela::list::some

```cpp
bool some(const bool (*callback)(const T& element, size_t index));

```

Tests whether at least one element in the list satisfies the predicate provided by `callback`.

Parameters:

* `const bool (*callback)(const T& element, size_t index)`: Predicate function pointer invoked for each element and its index.

Return Value:

* `bool`: `true` if `callback` returns `true` for at least one element; otherwise `false` (including when `callback` is `nullptr` or the list is empty).

### 5.2.23. stimela::list::sort

```cpp
list<T> sort(const bool (*callback)(const T& a, const T& b));

```

Returns a sorted copy of the list using bubble sort by swapping element values between adjacent nodes, leaving the original instance unchanged. When `callback` is provided, elements are swapped if `callback(next, current)` returns `true`; when `callback` is `nullptr`, elements are sorted in ascending order using `operator<`.

Parameters:

* `const bool (*callback)(const T& a, const T& b)`: Optional comparator function pointer returning `true` when `a` should precede `b`, or `nullptr` for default ascending order.

Return Value:

* `list<T>`: A new `stimela::list<T>` containing the sorted elements.

### 5.2.24. stimela::list::splice

```cpp
list<T> splice(const size_t start, const size_t count, const T& element);

```

Returns a new list with up to `count` elements removed starting at `start`, and `element` inserted at that position. Both `start` and `count` are clamped to valid bounds, and the original list is not modified.

Parameters:

* `const size_t start`: The zero-based index at which deletion and insertion begin.
* `const size_t count`: The maximum number of elements to remove starting at `start`.
* `const T& element`: The single element to insert at `start`.

Return Value:

* `list<T>`: A new `stimela::list<T>` reflecting the removal and single-element insertion.

### 5.2.25. stimela::list::with

```cpp
list<T> with(const size_t index, const T& element);

```

Creates a copy of the list with the element at `index` replaced by `element`, without modifying the original instance. If `index` is out of bounds, returns an unchanged copy.

Parameters:

* `const size_t index`: The zero-based index to replace.
* `const T& element`: The new value to store at `index`.

Return Value:

* `list<T>`: A new `stimela::list<T>` with the updated element (if `index` is valid).

### 5.2.26. stimela::list::operator=

```cpp
list<T>& operator=(const list& other);

```

Copy assignment operator. Guards against self-assignment, deletes all existing nodes, duplicates the node chain from `other`, and sets capacity to twice the resulting length.

Parameters:

* `const list& other`: The `stimela::list<T>` instance to copy from.

Return Value:

* `list<T>&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
list<T>& operator=(list&& other) noexcept;

```

Move assignment operator. Guards against self-assignment, deletes all existing nodes, takes ownership of `other`'s node chain, length, and capacity, and leaves `other` empty.

Parameters:

* `list&& other`: An rvalue reference to the `stimela::list<T>` instance whose resources will be moved.

Return Value:

* `list<T>&`: A reference to the current instance (`*this`).

```cpp
list<T>& operator=(const size_t length);

```

Deletes all existing nodes and replaces the list with `length` default-constructed `T()` nodes, setting capacity to `length * 2`.

Parameters:

* `const size_t length`: The new number of elements for the list.

Return Value:

* `list<T>&`: A reference to the current instance (`*this`).

```cpp
list<T>& operator=(std::initializer_list<T> i_list);

```

Deletes all existing nodes and populates the list with the elements from a brace-enclosed initializer list, setting capacity to twice the list's size.

Parameters:

* `std::initializer_list<T> i_list`: The initializer list of elements to assign.

Return Value:

* `list<T>&`: A reference to the current instance (`*this`).

### 5.2.27. stimela::list::operator[]

```cpp
T operator[](const size_t index);

```

Returns the element at `index` by value rather than reference, providing bounds-checked, read-only indexing identical to `at()`.

Parameters:

* `const size_t index`: The zero-based element index to access.

Return Value:

* `T`: The element at `index`, or `T()` if `index` is greater than or equal to the list's length.

### 5.2.28. stimela::list::operator+

```cpp
list<T> operator+(const list<T>& other);

```

Concatenates the current list and `other` into a new `stimela::list<T>`, leaving both operands unchanged.

Parameters:

* `const list<T>& other`: The list to append to the right-hand side of the concatenation.

Return Value:

* `list<T>`: A new `stimela::list<T>` holding the elements of the current list followed by `other`.

### 5.2.29. stimela::list::operator+=

```cpp
list<T>& operator+=(const list<T>& other);

```

Appends copies of all elements from `other` onto the tail of the current list in place and updates the capacity to twice the new length.

Parameters:

* `const list<T>& other`: The list whose elements will be appended in place.

Return Value:

* `list<T>&`: A reference to the updated instance (`*this`).

### 5.2.30. stimela::list::operator==

```cpp
bool operator==(const list<T>& other);

```

Compares two `stimela::list<T>` instances for exact content equality by checking their lengths and then comparing each corresponding node element sequentially with `operator!=`.

Parameters:

* `const list<T>& other`: The `stimela::list<T>` instance to compare against.

Return Value:

* `bool`: `true` if both lists have equal length and identical elements at every position; otherwise `false`.

### 5.2.31. stimela::list::operator!=

```cpp
bool operator!=(const list<T>& other);

```

Compares two `stimela::list<T>` instances for inequality by checking whether their lengths differ or any corresponding node elements do not match.

Parameters:

* `const list<T>& other`: The `stimela::list<T>` instance to compare against.

Return Value:

* `bool`: `true` if the two lists differ in length or at any element position; otherwise `false`.