# 7. stimela::map

`stimela::map<T, U>` is a templated key-value association class declared in namespace `stimela` (include guard `_stimela_map_hpp_`, depending on `<stimela/standard.hpp>` and `<stimela/array.hpp>`). It stores entries using the helper structure `stimela::pair<T, U>` (containing public members `T key` and `U value`) and provides lookup, mutation, and static factory/grouping methods modeled after JavaScript's `Map` and `Object` utilities.

> Note: None of the methods in `stimela::map<T, U>` are marked `const`, and none define default parameter values. Every argument shown below must be passed explicitly, and methods must be called on non-`const` instances.

---

## 7.1. Constructors & Destructors

### 7.1.1. stimela::map::map

```cpp
stimela::map();

```

Creates an empty map containing no key-value entries.

Parameters:

* None.

```cpp
stimela::map(const map<T, U>& other);

```

Copy constructor. Creates a new map containing copies of all key-value pairs from `other`.

Parameters:

* `const map<T, U>& other`: The existing `stimela::map<T, U>` instance to copy from.

```cpp
stimela::map(map<T, U>&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s underlying storage to the new map without allocating, leaving `other` empty.

Parameters:

* `map<T, U>&& other`: An rvalue reference to the `stimela::map<T, U>` instance whose resources will be transferred.

### 7.1.2. stimela::map::~map

```cpp
~map();

```

Destructor. Performs no additional work directly; the underlying storage cleans up its allocated memory automatically when the map goes out of scope.

Parameters:

* None.

---

## 7.2. Public Methods

### 7.2.1. stimela::map::assign

```cpp
static map<T, U> assign(const map<T, U>& target, const map<T, U>& source);

```

Creates a new map by copying `target` and applying every key-value pair from `source` on top of it. Existing keys in `target` that also appear in `source` are overwritten with `source`'s values. Neither input map is modified.

Parameters:

* `const map<T, U>& target`: The base map whose entries are copied first.
* `const map<T, U>& source`: The map whose entries are merged into the result, overriding duplicate keys.

Return Value:

* `map<T, U>`: A new `stimela::map<T, U>` containing the merged entries.

### 7.2.2. stimela::map::fromEntries

```cpp
static map<T, U> fromEntries(const array<struct pair<T, U>>& entries);

```

Constructs a new map from an array of `stimela::pair<T, U>` entries. Each entry is inserted via `set`, so later entries with duplicate keys overwrite earlier ones.

Parameters:

* `const array<struct pair<T, U>>& entries`: An array of key-value pairs used to populate the map.

Return Value:

* `map<T, U>`: A new `stimela::map<T, U>` containing the entries from the array.

### 7.2.3. stimela::map::groupBy

```cpp
static map<T, array<U>> groupBy(const array<U>& items, const T (*callback)(const U& element, size_t index));

```

Groups elements from `items` into a map whose keys are produced by invoking `callback` on each element and its zero-based index. Each key maps to an `array<U>` containing all matching elements in their original relative order.

Parameters:

* `const array<U>& items`: The array of elements to group.
* `const T (*callback)(const U& element, size_t index)`: Function pointer returning the group key for each element and its index.

Return Value:

* `map<T, array<U>>`: A new map associating each computed key with an array of corresponding elements, or an empty map if `callback` is `nullptr`.

### 7.2.4. stimela::map::clear

```cpp
void clear();

```

Removes all key-value entries from the map, resetting its size to `0`.

Parameters:

* None.

Return Value:

* `void`: This method does not return a value.

### 7.2.5. stimela::map::remove

```cpp
bool remove(const T& key);

```

Removes the entry matching `key` from the map if it exists. If found, the entry is excluded by slicing around its position and concatenating the remaining pairs.

Parameters:

* `const T& key`: The key of the entry to remove.

Return Value:

* `bool`: `true` if a matching key was found and removed; otherwise `false`.

### 7.2.6. stimela::map::entries

```cpp
array<struct pair<T, U>> entries();

```

Returns a copy of all key-value pairs currently stored in the map as a `stimela::array<struct pair<T, U>>`.

Parameters:

* None.

Return Value:

* `array<struct pair<T, U>>`: A new array containing every `pair<T, U>` in the map.

### 7.2.7. stimela::map::get

```cpp
U get(const T& key);

```

Searches for `key` in the map and returns its associated value. If `key` is not found, returns a default-constructed `U()`.

Parameters:

* `const T& key`: The key to look up.

Return Value:

* `U`: The value associated with `key`, or `U()` if `key` is not present.

### 7.2.8. stimela::map::getOrSet

```cpp
U getOrSet(const T& key, const U& value);

```

Returns the value associated with `key` if it already exists in the map. Otherwise, inserts a new entry with `key` and `value` and returns `value`.

Parameters:

* `const T& key`: The key to look up or insert.
* `const U& value`: The default value to store if `key` is not yet present.

Return Value:

* `U`: The existing value for `key`, or the newly inserted `value`.

### 7.2.9. stimela::map::has

```cpp
bool has(const T& key);

```

Checks whether an entry with the specified `key` exists in the map.

Parameters:

* `const T& key`: The key to search for.

Return Value:

* `bool`: `true` if `key` is present in the map; otherwise `false`.

### 7.2.10. stimela::map::keys

```cpp
array<T> keys();

```

Creates and returns a new array containing all keys currently stored in the map, preserving insertion order.

Parameters:

* None.

Return Value:

* `array<T>`: A new `stimela::array<T>` holding all keys in the map.

### 7.2.11. stimela::map::set

```cpp
void set(const T& key, const U& value);

```

Updates the value associated with `key` if `key` already exists in the map; otherwise appends a new `pair<T, U>` entry at the end.

Parameters:

* `const T& key`: The key to insert or update.
* `const U& value`: The value to associate with `key`.

Return Value:

* `void`: This method does not return a value.

### 7.2.12. stimela::map::size

```cpp
size_t size();

```

Returns the total number of key-value entries currently stored in the map.

Parameters:

* None.

Return Value:

* `size_t`: The count of entries in the map.

### 7.2.13. stimela::map::values

```cpp
array<U> values();

```

Creates and returns a new array containing all values currently stored in the map, preserving insertion order.

Parameters:

* None.

Return Value:

* `array<U>`: A new `stimela::array<U>` holding all values in the map.

### 7.2.14. stimela::map::operator=

```cpp
map<T, U>& operator=(const map<T, U>& other);

```

Copy assignment operator. Guards against self-assignment and replaces the current map's entries with copies of those in `other`.

Parameters:

* `const map<T, U>& other`: The `stimela::map<T, U>` instance to copy from.

Return Value:

* `map<T, U>&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
map<T, U>& operator=(map<T, U>&& other) noexcept;

```

Move assignment operator. Guards against self-assignment and transfers ownership of `other`'s underlying storage into the current map, leaving `other` empty.

Parameters:

* `map<T, U>&& other`: An rvalue reference to the `stimela::map<T, U>` instance whose resources will be moved.

Return Value:

* `map<T, U>&`: A reference to the current instance (`*this`).