# 3. stimela::stack

`stimela::stack<T>` is a templated last-in, first-out (LIFO) stack class declared in namespace `stimela` (include guard `_stimela_stack_hpp_`, depending on `<stimela/standard.hpp>` and `<stimela/array.hpp>`). It publicly inherits from `stimela::array<T>`, exposing all inherited `array<T>` public methods alongside dedicated `push` and `pop` stack operations.

> Note: None of the methods in `stimela::stack<T>` are marked `const`, and none define default parameter values. Methods must be called on non-`const` instances.

---

## 3.1. Constructors & Destructors

### 3.1.1. stimela::stack::stack

```cpp
stimela::stack();

```

Creates an empty stack by invoking the default constructor of the base class `stimela::array<T>`.

Parameters:

* None.

```cpp
stimela::stack(const stack& other);

```

Copy constructor. Creates a new stack containing copies of all elements from `other` by delegating to `array<T>`'s copy constructor.

Parameters:

* `const stack& other`: The existing `stimela::stack<T>` instance to copy from.

```cpp
stimela::stack(stack&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s underlying storage to the new stack by delegating to `array<T>`'s move constructor, leaving `other` empty.

Parameters:

* `stack&& other`: An rvalue reference to the `stimela::stack<T>` instance whose resources will be transferred.

### 3.1.2. stimela::stack::~stack

```cpp
~stack();

```

Destructor. Performs no additional work directly; the inherited `stimela::array<T>` destructor automatically releases the underlying element buffer.

Parameters:

* None.

---

## 3.2. Public Methods

### 3.2.1. stimela::stack::push

```cpp
void push(const T& element);

```

Appends `element` to the top of the stack (the end of the underlying array). Internally creates a new array with `element` inserted at the current length using `splice` and assigns it back to the instance.

Parameters:

* `const T& element`: The element to push onto the top of the stack.

Return Value:

* `void`: This method does not return a value.

### 3.2.2. stimela::stack::pop

```cpp
T pop();

```

Removes and returns the element at the top of the stack (the last element of the underlying array). If the stack is empty, returns a default-constructed `T()` without modifying the stack.

Parameters:

* None.

Return Value:

* `T`: The removed top element, or `T()` if the stack was empty.

### 3.2.3. stimela::stack::operator=

```cpp
stack& operator=(const stack& other);

```

Copy assignment operator. Guards against self-assignment and delegates to `array<T>::operator=(const array&)` to replace the stack's contents with a copy of `other`.

Parameters:

* `const stack& other`: The `stimela::stack<T>` instance to copy from.

Return Value:

* `stack&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
stack& operator=(stack&& other) noexcept;

```

Move assignment operator. Guards against self-assignment and delegates to `array<T>::operator=(array&&)` to transfer ownership of `other`'s resources into the current stack, leaving `other` empty.

Parameters:

* `stack&& other`: An rvalue reference to the `stimela::stack<T>` instance whose resources will be moved.

Return Value:

* `stack&`: A reference to the current instance (`*this`).