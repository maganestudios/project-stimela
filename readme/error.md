# Error (`stimela::error`)

Header: `<stimela/error.hpp>` (depends on `<stimela/standard.hpp>` and `<stimela/string.hpp>`)

The `stimela::error` class represents an error object containing a name and a message, backed by `stimela::string` members, with constructors, getter/setter methods, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/error.hpp>

stimela::error err("TypeError", "Invalid argument type");
stimela::string name = err.name();       // "TypeError"
stimela::string msg = err.message();     // "Invalid argument type"

```

---

## Class: `stimela::error`

A `<stimela::error>` object stores its state internally in two private members: `string m_name` and `string m_message`. Instances are created via one of the provided constructors and rely on the underlying `stimela::string` members for resource management and destruction.

Copy operations copy `m_name` and `m_message`, while move operations cast `other.m_name` and `other.m_message` to rvalue references (`string&&`) and transfer ownership.

---

### Constructors & Destructor

#### `error()`

Constructs an error object with both `m_name` and `m_message` initialized to an empty `string()`.

#### `error(name)`

* `name` `<const string&>` The name of the error.



Constructs an error object with `m_name` set to `name` and `m_message` initialized to an empty `string()`.

#### `error(name, message)`

* `name` `<const string&>` The name of the error.
* `message` `<const string&>` The error message.



Constructs an error object with `m_name` set to `name` and `m_message` set to `message`.

#### `error(other)`

* `other` `<const error&>`



Copy constructor. Copies `other.m_name` and `other.m_message` into `this->m_name` and `this->m_message`.

#### `error(other)`

* `other` `<error&&>`



Move constructor. Moves `other.m_name` and `other.m_message` into `*this` via `static_cast<string&&>(other.m_name)` and `static_cast<string&&>(other.m_message)`.

#### `~error()`

Destructor. Empty body; cleanup is handled by the destructors of `m_name` and `m_message`.

---

### Methods

> **Note:** None of the member functions in `stimela::error` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `error.message()`

* Returns: `<string>` A copy of `m_message`.



#### `error.message(message)`

* `message` `<const string&>` The new error message.
* Returns: `<void>`



Updates `m_message` to the given `message`.

#### `error.name()`

* Returns: `<string>` A copy of `m_name`.



#### `error.name(name)`

* `name` `<const string&>` The new error name.
* Returns: `<void>`



Updates `m_name` to the given `name`.

---

### Operators

#### `operator=(other)` (copy assignment)

* `other` `<const error&>`
* Returns: `<error&>` Reference to `*this`.



Copies `other.m_name` and `other.m_message` into `this->m_name` and `this->m_message`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator=(other)` (move assignment)

* `other` `<error&&>`
* Returns: `<error&>` Reference to `*this`.



Moves `other.m_name` and `other.m_message` into `*this` via `static_cast<string&&>(other.m_name)` and `static_cast<string&&>(other.m_message)`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator==(other)`

* `other` `<const error&>`
* Returns: `<bool>` `true` if `m_name == other.m_name && m_message == other.m_message`, otherwise `false`.



#### `operator!=(other)`

* `other` `<const error&>`
* Returns: `<bool>` `true` if `m_name != other.m_name || m_message != other.m_message`, otherwise `false`.