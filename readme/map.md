# Map (`stimela::map`)

Header: `<stimela/map.hpp>` (depends on `<stimela/standard.hpp>` and `<stimela/array.hpp>`)

The `stimela::map<T, U>` template class provides a key-value collection backed by parallel `stimela::array<T>` and `stimela::array<U>` containers, along with the helper `stimela::pair<T, U>` struct, JavaScript `Map`-style lookup and iteration utilities, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/map.hpp>

stimela::map<const char*, int> ages = {
    {"Alice", 30},
    {"Bob", 25}
};
bool hasAlice = ages.has("Alice"); // true
int bobAge = ages.get("Bob");      // 25
size_t count = ages.size();        // 2

```

---

## Struct: `stimela::pair<T, U>`

A simple template aggregate representing a single key-value entry in a `<stimela::map<T, U>>`.

* `key` `<T>` The entry's key.
* `value` `<U>` The entry's value.



---

## Class: `stimela::map<T, U>`

A `<stimela::map<T, U>>` object stores unique keys and their associated values internally in two private parallel members: `array<T> key` and `array<U> value`. Key uniqueness is enforced on construction, insertion, and `getOrInsert()` using `operator==` comparisons.

Instances are created via one of the provided constructors and rely on the underlying `array<T>` and `array<U>` members for resource management and destruction. Copy operations copy `key` and `value`, while move operations cast `other.key` and `other.value` to rvalue references (`array<T>&&` and `array<U>&&`) and transfer ownership.

---

### Constructors & Destructor

#### `map()`

Constructs an empty map with default-initialized `key` and `value` arrays.

#### `map(initializer_list)`

* `initializer_list` `<const std::initializer_list<struct pair<T, U>>&>`



Constructs a map from a braced list of `pair<T, U>` entries. Iterates through the list in order; if a key already exists in `this->key`, its corresponding value is overwritten, otherwise the new key-value pair is appended.

```cpp
stimela::map<int, const char*> items = {
    {1, "one"},
    {2, "two"},
    {1, "uno"}
}; // stores {{1, "uno"}, {2, "two"}}

```

#### `map(other)`

* `other` `<const map&>`



Copy constructor. Copies `other.key` and `other.value` into `this->key` and `this->value`.

#### `map(other)`

* `other` `<map&&>`



Move constructor. Moves `other.key` and `other.value` into `*this` via `static_cast<array<T>&&>(other.key)` and `static_cast<array<U>&&>(other.value)`.

#### `~map()`

Destructor. Empty body; cleanup is handled by the destructors of `key` and `value`.

---

### Methods

> **Note:** None of the member functions in `stimela::map<T, U>` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `map.clear()`

* Returns: `<void>`



Removes all entries from the map by setting both `key.length(0)` and `value.length(0)`.

#### `map.entries()`

* Returns: `<array<pair<T, U>>>` A new `array<pair<T, U>>` containing copies of all stored key-value pairs in order.



#### `map.forEach(callback)`

* `callback` `<void (*)(const pair<T, U>& element, const size_t index)>` Function invoked once for each entry in order.
* Returns: `<void>`



Constructs a `pair<T, U>` for each stored entry and passes it along with its zero-based index to `callback`. Does nothing if `callback == nullptr`.

#### `map.get(key)`

* `key` `<const T&>` The key to look up.
* Returns: `<U>` A copy of the value associated with `key`, or a default-constructed `U()` if the key is not found.



#### `map.getOrInsert(key, value)`

* `key` `<const T&>` The key to look up or insert.
* `value` `<const U&>` The value to insert if `key` does not exist.
* Returns: `<U>` The existing value if `key` is already present, otherwise the newly inserted `value`.



Searches `this->key` using `operator==`; if not found, grows both `key` and `value` by one, stores the new pair, and returns `value`.

#### `map.has(key)`

* `key` `<const T&>` The key to search for.
* Returns: `<bool>` `true` if `key` is present in the map (using `operator==`), otherwise `false`.



#### `map.keys()`

* Returns: `<array<T>>` A new `array<T>` copy of the keys stored in `this->key`.



#### `map.remove(key)`

* `key` `<const T&>` The key of the entry to remove.
* Returns: `<bool>` `true` if `key` was found and removed, otherwise `false`.



Searches `this->key` using `operator==` and removes the matching entry from both arrays via `this->key = this->key.splice(i, 1)` and `this->value = this->value.splice(i, 1)`.

#### `map.set(key, value)`

* `key` `<const T&>` The key to insert or update.
* `value` `<const U&>` The value to associate with `key`.
* Returns: `<void>`



If `key` already exists (matched with `operator==`), updates its associated value in place; otherwise grows both `key` and `value` by one and appends the new pair.

#### `map.size()`

* Returns: `<size_t>` The number of key-value entries currently stored in the map (`this->key.length()`).



#### `map.values()`

* Returns: `<array<U>>` A new `array<U>` copy of the values stored in `this->value`.



---

### Operators

#### `operator=(other)` (copy assignment)

* `other` `<const map&>`
* Returns: `<map&>` Reference to `*this`.



Copies `other.key` and `other.value` into `this->key` and `this->value`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator=(other)` (move assignment)

* `other` `<map&&>`
* Returns: `<map&>` Reference to `*this`.



Moves `other.key` and `other.value` into `*this` via `static_cast<array<T>&&>(other.key)` and `static_cast<array<U>&&>(other.value)`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator==(other)`

* `other` `<const map&>`
* Returns: `<bool>` `true` if both maps have the same length and every key-value pair in `*this` matches a pair in `other` (order-independent, compared with `operator==` on both keys and values), otherwise `false`.



#### `operator!=(other)`

* `other` `<const map&>`
* Returns: `<bool>` `true` if the maps differ in length or contain at least one unmatched key or mismatched value (order-independent), otherwise `false`.