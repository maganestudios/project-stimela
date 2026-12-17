# 8. stimela::error

`stimela::error` is a lightweight error representation class declared in namespace `stimela` (include guard `_stimela_error_hpp_`, depending on `<stimela/standard.hpp>` and `<stimela/string.hpp>`). It encapsulates an error name and an associated descriptive message using `stimela::string`, providing constructors, getters, setters, and assignment operators.

> Note: None of the methods in `stimela::error` are marked `const`, and none define default parameter values. Every argument shown below must be passed explicitly, and methods must be called on non-`const` instances.

---

## 8.1. Constructors & Destructors

### 8.1.1. stimela::error::error

```cpp
stimela::error();

```

Creates a default error instance with the name initialized to `"Error"` and an empty message (`""`).

Parameters:

* None.

```cpp
stimela::error(const error& other);

```

Copy constructor. Creates a new error instance containing copies of `other`'s name and message.

Parameters:

* `const error& other`: The existing `stimela::error` instance to copy from.

```cpp
stimela::error(error&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s name and message resources to the new error instance without allocating, leaving `other`'s strings in a moved-from state.

Parameters:

* `error&& other`: An rvalue reference to the `stimela::error` instance whose resources will be transferred.

```cpp
stimela::error(const string& name);

```

Constructs an error instance with the specified name and an empty message (`""`).

Parameters:

* `const string& name`: The name or type identifier for the error.

```cpp
stimela::error(const string& name, const string& message);

```

Constructs an error instance with both the specified name and descriptive message.

Parameters:

* `const string& name`: The name or type identifier for the error.
* `const string& message`: The descriptive message explaining the error.

### 8.1.2. stimela::error::~error

```cpp
~error();

```

Destructor. Performs no additional work directly; the underlying `stimela::string` objects automatically release their allocated memory when the error instance goes out of scope.

Parameters:

* None.

---

## 8.2. Public Methods

### 8.2.1. stimela::error::name

```cpp
string name();

```

Returns a copy of the error's name.

Parameters:

* None.

Return Value:

* `string`: A `stimela::string` containing the error's name.

```cpp
void name(const string& name);

```

Updates the error's name to the specified value.

Parameters:

* `const string& name`: The new name to assign to the error.

Return Value:

* `void`: This method does not return a value.

### 8.2.2. stimela::error::message

```cpp
string message();

```

Returns a copy of the error's descriptive message.

Parameters:

* None.

Return Value:

* `string`: A `stimela::string` containing the error's message.

```cpp
void message(const string& message);

```

Updates the error's descriptive message to the specified value.

Parameters:

* `const string& message`: The new descriptive message to assign to the error.

Return Value:

* `void`: This method does not return a value.

### 8.2.3. stimela::error::operator=

```cpp
error& operator=(const error& other);

```

Copy assignment operator. Guards against self-assignment and replaces the current error's name and message with copies of those from `other`.

Parameters:

* `const error& other`: The `stimela::error` instance to copy from.

Return Value:

* `error&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
error& operator=(error&& other) noexcept;

```

Move assignment operator. Guards against self-assignment and transfers ownership of `other`'s name and message resources into the current error instance.

Parameters:

* `error&& other`: An rvalue reference to the `stimela::error` instance whose resources will be moved.

Return Value:

* `error&`: A reference to the current instance (`*this`).