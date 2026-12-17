# 6. stimela::set

`stimela::set<T>` is a templated collection class for storing unique elements of type `T`, declared in namespace `stimela` (include guard `_stimela_set_hpp_`, depending on `<stimela/standard.hpp>` and `<stimela/array.hpp>`). It provides JavaScript-inspired set operations—including union, intersection, difference, and subset/superset checks—while automatically preventing duplicate entries.

> Note: None of the methods in `stimela::set<T>` are marked `const`, and none define default parameter values. Every argument shown below must be passed explicitly, and methods must be called on non-`const` instances.

---

## 6.1. Constructors & Destructors

### 6.1.1. stimela::set::set

```cpp
stimela::set();

```

Creates an empty set containing no elements.

Parameters:

* None.

```cpp
stimela::set(const set<T>& other);

```

Copy constructor. Creates a new set containing copies of all elements from `other`.

Parameters:

* `const set<T>& other`: The existing `stimela::set<T>` instance to copy from.

```cpp
stimela::set(set&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s underlying storage to the new set without allocating, leaving `other` empty.

Parameters:

* `set&& other`: An rvalue reference to the `stimela::set<T>` instance whose resources will be transferred.

```cpp
stimela::set(const array<T>& iterable);

```

Constructs a set from an existing `stimela::array<T>`, inserting each element via `add` so that only unique values are retained.

Parameters:

* `const array<T>& iterable`: The array of elements used to populate the set.

### 6.1.2. stimela::set::~set

```cpp
~set();

```

Destructor. Performs no additional work directly; the underlying storage cleans up its allocated memory automatically when the set goes out of scope.

Parameters:

* None.

---

## 6.2. Public Methods

### 6.2.1. stimela::set::add

```cpp
void add(const T& element);

```

Inserts `element` into the set if it is not already present (checked via `has`). If the element already exists, the set remains unchanged.

Parameters:

* `const T& element`: The element to add to the set.

Return Value:

* `void`: This method does not return a value.

### 6.2.2. stimela::set::clear

```cpp
void clear();

```

Removes all elements from the set, resetting its size to `0`.

Parameters:

* None.

Return Value:

* `void`: This method does not return a value.

### 6.2.3. stimela::set::remove

```cpp
bool remove(const T& element);

```

Removes the specified element from the set if it exists. If found, the element is excluded by slicing around its position and concatenating the remaining elements.

Parameters:

* `const T& element`: The element to remove from the set.

Return Value:

* `bool`: `true` if the element was found and removed; otherwise `false`.

### 6.2.4. stimela::set::difference

```cpp
set<T> difference(const set<T>& other);

```

Computes the set difference containing all elements present in the current set that do not appear in `other`, without modifying either set.

Parameters:

* `const set<T>& other`: The set whose elements will be excluded from the result.

Return Value:

* `set<T>`: A new `stimela::set<T>` containing elements unique to the current set.

### 6.2.5. stimela::set::entries

```cpp
array<T> entries();

```

Returns a copy of all elements currently stored in the set as a `stimela::array<T>`.

Parameters:

* None.

Return Value:

* `array<T>`: A new `stimela::array<T>` containing the set's elements.

### 6.2.6. stimela::set::has

```cpp
bool has(const T& element);

```

Checks whether `element` is currently a member of the set.

Parameters:

* `const T& element`: The element to search for.

Return Value:

* `bool`: `true` if `element` is present in the set; otherwise `false`.

### 6.2.7. stimela::set::intersection

```cpp
set<T> intersection(const set<T>& other);

```

Computes the intersection containing only the elements present in both the current set and `other`, without modifying either set.

Parameters:

* `const set<T>& other`: The set to intersect with.

Return Value:

* `set<T>`: A new `stimela::set<T>` containing elements shared by both sets.

### 6.2.8. stimela::set::isDisjointFrom

```cpp
bool isDisjointFrom(const set<T>& other);

```

Determines whether the current set and `other` have no elements in common.

Parameters:

* `const set<T>& other`: The set to compare against.

Return Value:

* `bool`: `true` if the two sets share no elements; otherwise `false`.

### 6.2.9. stimela::set::isSubsetOf

```cpp
bool isSubsetOf(const set<T>& other);

```

Determines whether every element in the current set is also contained in `other`.

Parameters:

* `const set<T>& other`: The set to test as a potential superset.

Return Value:

* `bool`: `true` if all elements of the current set appear in `other`; otherwise `false`.

### 6.2.10. stimela::set::isSupersetOf

```cpp
bool isSupersetOf(const set<T>& other);

```

Determines whether the current set contains every element present in `other`.

Parameters:

* `const set<T>& other`: The set to test as a potential subset.

Return Value:

* `bool`: `true` if all elements of `other` appear in the current set; otherwise `false`.

### 6.2.11. stimela::set::size

```cpp
size_t size();

```

Returns the number of unique elements currently stored in the set.

Parameters:

* None.

Return Value:

* `size_t`: The total count of elements in the set.

### 6.2.12. stimela::set::symmetricDifference

```cpp
set<T> symmetricDifference(const set<T>& other);

```

Computes the symmetric difference containing all elements that appear in either the current set or `other`, but not in both, without modifying either set.

Parameters:

* `const set<T>& other`: The set to compare against.

Return Value:

* `set<T>`: A new `stimela::set<T>` containing elements exclusive to either set.

### 6.2.13. stimela::set::setUnion

```cpp
set<T> setUnion(const set<T>& other);

```

Computes the union containing all unique elements from both the current set and `other`, without modifying either set.

Parameters:

* `const set<T>& other`: The set whose elements will be combined with the current set.

Return Value:

* `set<T>`: A new `stimela::set<T>` containing all unique elements from both sets.

### 6.2.14. stimela::set::operator=

```cpp
set<T>& operator=(const set<T>& other);

```

Copy assignment operator. Guards against self-assignment and replaces the current set's elements with copies of those in `other`.

Parameters:

* `const set<T>& other`: The `stimela::set<T>` instance to copy from.

Return Value:

* `set<T>&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
set<T>& operator=(set&& other) noexcept;

```

Move assignment operator. Guards against self-assignment and transfers ownership of `other`'s underlying storage into the current set, leaving `other` empty.

Parameters:

* `set&& other`: An rvalue reference to the `stimela::set<T>` instance whose resources will be moved.

Return Value:

* `set<T>&`: A reference to the current instance (`*this`).

### 6.2.15. stimela::set::operator==

```cpp
bool operator==(const set<T>& other);

```

Compares two sets for membership equality regardless of element order by verifying that they have the same size and that every element of the current set exists in `other`.

Parameters:

* `const set<T>& other`: The `stimela::set<T>` instance to compare against.

Return Value:

* `bool`: `true` if both sets contain the exact same elements; otherwise `false`.

### 6.2.16. stimela::set::operator!=

```cpp
bool operator!=(const set<T>& other);

```

Compares two sets for inequality regardless of element order by checking whether their sizes differ or any element of the current set is missing from `other`.

Parameters:

* `const set<T>& other`: The `stimela::set<T>` instance to compare against.

Return Value:

* `bool`: `true` if the two sets differ in size or membership; otherwise `false`.