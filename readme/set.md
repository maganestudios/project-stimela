# Set (`stimela::set`)

Header: `<stimela/set.hpp>` (depends on `<stimela/standard.hpp>` and `<stimela/array.hpp>`)

The `stimela::set<T>` template class provides a collection of unique values backed by `stimela::array<T>`, with set-theory operations, iteration helpers modeled on JavaScript `Set` utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/set.hpp>

stimela::set<int> numbers = {1, 2, 3, 2};
bool hasTwo = numbers.has(2); // true
size_t count = numbers.size(); // 3

```

---

## Class: `stimela::set<T>`

A `<stimela::set<T>>` object stores unique elements internally in a private `array<T> m_value` member. Duplicate values are prevented on construction, insertion, and union operations using `operator==` comparisons.

Instances are created via one of the provided constructors and rely on the underlying `array<T>` for resource management and destruction. Copy operations copy `m_value`, while move operations cast `other.m_value` to `array<T>&&` and transfer ownership.

---

### Constructors & Destructor

#### `set()`

Constructs an empty set with a default-initialized `m_value` array.

#### `set(initializer_list)`

* `initializer_list` `<const std::initializer_list<T>&>`



Constructs a set from a braced list of elements. Iterates through the initializer list in order and appends each element to `m_value` only if an equal element is not already present.

```cpp
stimela::set<int> items = {10, 20, 10, 30}; // stores {10, 20, 30}

```

#### `set(other)`

* `other` `<const set&>`



Copy constructor. Copies `other.m_value` into `m_value`.

#### `set(other)`

* `other` `<set&&>`



Move constructor. Moves `other.m_value` into `m_value` via `static_cast<array<T>&&>(other.m_value)`.

#### `~set()`

Destructor. Empty body; cleanup is handled by the destructor of `m_value`.

---

### Methods

> **Note:** None of the member functions in `stimela::set<T>` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `set.add(value)`

* `value` `<const T&>` The element to insert into the set.
* Returns: `<void>`



Checks whether `value` already exists in `m_value` using `operator==`. If found, returns without modifying the set; otherwise grows `m_value` by one and assigns `value` to the new slot.

#### `set.clear()`

* Returns: `<void>`



Removes all elements from the set by setting `m_value.length(0)`.

#### `set.difference(other)`

* `other` `<const set&>` The set whose elements should be excluded.
* Returns: `<set>` A new set containing elements present in `*this` that are not in `other`.



Does not modify either operand.

#### `set.entries()`

* Returns: `<array<T>>` A new `array<T>` copy of the elements stored in `m_value`.



#### `set.forEach(callback)`

* `callback` `<void (*)(const T& element, const size_t index)>` Function invoked once for each element in order.
* Returns: `<void>`



Does nothing if `callback == nullptr`.

#### `set.has(value)`

* `value` `<const T&>` The element to search for.
* Returns: `<bool>` `true` if `value` is present in the set (using `operator==`), otherwise `false`.



#### `set.intersection(other)`

* `other` `<const set&>` The set to intersect with `*this`.
* Returns: `<set>` A new set containing elements present in both `*this` and `other`.



Does not modify either operand.

#### `set.isDisjointFrom(other)`

* `other` `<const set&>` The set to compare against.
* Returns: `<bool>` `true` if `*this` and `other` share no common elements, otherwise `false`.



#### `set.isSubsetOf(other)`

* `other` `<const set&>` The set to compare against.
* Returns: `<bool>` `true` if every element in `*this` is also in `other`, otherwise `false`.



Returns `false` immediately if `this->size() > other.size()`.

#### `set.isSupersetOf(other)`

* `other` `<const set&>` The set to compare against.
* Returns: `<bool>` `true` if every element in `other` is also in `*this`, otherwise `false`.



Returns `false` immediately if `this->size() < other.size()`.

#### `set.keys()`

* Returns: `<array<size_t>>` A new `array<size_t>` containing zero-based indices `0` through `size() - 1`.



#### `set.remove(value)`

* `value` `<const T&>` The element to remove from the set.
* Returns: `<bool>` `true` if `value` was found and removed, otherwise `false`.



Searches `m_value` for `value` using `operator==` and removes the matching element with `m_value = m_value.splice(i, 1)`.

#### `set.size()`

* Returns: `<size_t>` The number of unique elements currently stored in the set (`m_value.length()`).



#### `set.symmetricDifference(other)`

* `other` `<const set&>` The set to compare against.
* Returns: `<set>` A new set containing elements that are in either `*this` or `other`, but not in both.



Does not modify either operand.

#### `set.union_(other)`

* `other` `<const set&>` The set whose unique elements should be added.
* Returns: `<set>` A new set containing all unique elements from `*this` and `other`.



Named `union_` to avoid colliding with the C++ `union` keyword. Does not modify either operand.

#### `set.values()`

* Returns: `<array<T>>` A new `array<T>` copy of the elements stored in `m_value`.



---

### Operators

#### `operator=(other)` (copy assignment)

* `other` `<const set&>`
* Returns: `<set&>` Reference to `*this`.



Copies `other.m_value` into `m_value`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator=(other)` (move assignment)

* `other` `<set&&>`
* Returns: `<set&>` Reference to `*this`.



Moves `other.m_value` into `m_value` via `static_cast<array<T>&&>(other.m_value)`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator==(other)`

* `other` `<const set&>`
* Returns: `<bool>` `true` if both sets have the same length and every element in `*this` exists in `other` (order-independent), otherwise `false`.



#### `operator!=(other)`

* `other` `<const set&>`
* Returns: `<bool>` `true` if the sets differ in length or contain at least one unmatched element (order-independent), otherwise `false`.