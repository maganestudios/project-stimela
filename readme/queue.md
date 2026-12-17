# 4. stimela::queue

`stimela::queue<T>` is a templated first-in, first-out (FIFO) queue class declared in namespace `stimela` (include guard `_stimela_queue_hpp_`, depending on `<stimela/standard.hpp>` and `<stimela/array.hpp>`). It publicly inherits from `stimela::array<T>`, exposing all inherited `array<T>` public methods alongside dedicated `push` and `pop` queue operations.

> Note: None of the methods in `stimela::queue<T>` are marked `const`, and none define default parameter values. Methods must be called on non-`const` instances.

---

## 4.1. Constructors & Destructors

### 4.1.1. stimela::queue::queue

```cpp
stimela::queue();

```

Creates an empty queue by invoking the default constructor of the base class `stimela::array<T>`.

Parameters:

* None.

```cpp
stimela::queue(const queue& other);

```

Copy constructor. Creates a new queue containing copies of all elements from `other` by delegating to `array<T>`'s copy constructor.

Parameters:

* `const queue& other`: The existing `stimela::queue<T>` instance to copy from.

```cpp
stimela::queue(queue&& other) noexcept;

```

Move constructor. Transfers ownership of `other`'s underlying storage to the new queue by delegating to `array<T>`'s move constructor, leaving `other` empty.

Parameters:

* `queue&& other`: An rvalue reference to the `stimela::queue<T>` instance whose resources will be transferred.

### 4.1.2. stimela::queue::~queue

```cpp
~queue();

```

Destructor. Performs no additional work directly; the inherited `stimela::array<T>` destructor automatically releases the underlying element buffer.

Parameters:

* None.

---

## 4.2. Public Methods

### 4.2.1. stimela::queue::push

```cpp
void push(const T& element);

```

Appends `element` to the back of the queue (the end of the underlying array). Internally creates a new array with `element` inserted at the current length using `splice` and assigns it back to the instance.

Parameters:

* `const T& element`: The element to enqueue at the back of the queue.

Return Value:

* `void`: This method does not return a value.

### 4.2.2. stimela::queue::pop

```cpp
T pop();

```

Removes and returns the element at the front of the queue (index `0` of the underlying array). Internally slices out the remaining elements starting at index `1` and assigns the resulting array back to the instance. If the queue is empty, returns a default-constructed `T()` without modifying the queue.

Parameters:

* None.

Return Value:

* `T`: The removed front element, or `T()` if the queue was empty.

### 4.2.3. stimela::queue::operator=

```cpp
queue& operator=(const queue& other);

```

Copy assignment operator. Guards against self-assignment and delegates to `array<T>::operator=(const array&)` to replace the queue's contents with a copy of `other`.

Parameters:

* `const queue& other`: The `stimela::queue<T>` instance to copy from.

Return Value:

* `queue&`: A reference to the current instance (`*this`), enabling chained assignments.

```cpp
queue& operator=(queue&& other) noexcept;

```

Move assignment operator. Guards against self-assignment and delegates to `array<T>::operator=(array&&)` to transfer ownership of `other`'s resources into the current queue, leaving `other` empty.

Parameters:

* `queue&& other`: An rvalue reference to the `stimela::queue<T>` instance whose resources will be moved.

Return Value:

* `queue&`: A reference to the current instance (`*this`).