# Project: Stimela

**Project: Stimela** is a lightweight, header-only C++11 library providing custom implementations of core data structures, string utilities, and error handling under the `stimela` namespace. Each module is designed with clean zero external dependencies beyond the standard library (posix).

## Features

- **Header-Only:** Include the headers directly in your project with `-I.`—no separate library compilation required.
- **Strict C++11 Compatibility:** Compiled and tested with `-std=c++11 -Wall -Werror -pedantic`.
- **Self-Contained Modules:** Each data structure lives in its own `.hpp` header with a matching standalone test suite and documentation file.

## Project Structure

```text
.
├── makefile
├── readme/
│   ├── array.md
│   ├── error.md
│   ├── list.md
│   ├── map.md
│   ├── queue.md
│   ├── set.md
│   ├── stack.md
│   └── string.md
├── stimela/
│   ├── array.hpp
│   ├── error.hpp
│   ├── list.hpp
│   ├── map.hpp
│   ├── queue.hpp
│   ├── set.hpp
│   ├── stack.hpp
│   ├── standard.hpp
│   ├── stimela.hpp
│   └── string.hpp
└── testing/
    ├── array.cpp
    ├── error.cpp
    ├── list.cpp
    ├── map.cpp
    ├── queue.cpp
    ├── set.cpp
    ├── stack.cpp
    └── string.cpp
```

## Components & Documentation

| Component | Header | Description | Documentation |
| --- | --- | --- | --- |
| `stimela::string` | `stimela/string.hpp` | Dynamically allocated, null-terminated string class with search, slice, pad, trim, and replace utilities. | [readme/string.md](https://www.google.com/search?q=readme/string.md) |
| `stimela::array<T>` | `stimela/array.hpp` | Templated dynamic array with bounds-checked access and functional methods (`map`, `filter`, `reduce`, `sort`, etc.). | [readme/array.md](https://www.google.com/search?q=readme/array.md) |
| `stimela::stack<T>` | `stimela/stack.hpp` | LIFO stack built on `stimela::array<T>` providing `push` and `pop` operations. | [readme/stack.md](https://www.google.com/search?q=readme/stack.md) |
| `stimela::queue<T>` | `stimela/queue.hpp` | FIFO queue built on `stimela::array<T>` providing `push` and `pop` operations. | [readme/queue.md](https://www.google.com/search?q=readme/queue.md) |
| `stimela::list<T>` | `stimela/list.hpp` | Templated doubly linked list with bidirectional node storage and an API mirroring `stimela::array<T>`. | [readme/list.md](https://www.google.com/search?q=readme/list.md) |
| `stimela::set<T>` | `stimela/set.hpp` | Templated unique-element collection supporting `setUnion`, `intersection`, `difference`, `symmetricDifference`, and subset/superset checks. | [readme/set.md](https://www.google.com/search?q=readme/set.md) |
| `stimela::map<T, U>` | `stimela/map.hpp` | Templated key-value store backed by `stimela::pair<T, U>`, with `assign`, `fromEntries`, and `groupBy` static helpers. | [readme/map.md](https://www.google.com/search?q=readme/map.md) |
| `stimela::error` | `stimela/error.hpp` | Lightweight error class encapsulating an error name and descriptive message via `stimela::string`. | [readme/error.md](https://www.google.com/search?q=readme/error.md) |

> `stimela/standard.hpp` provides shared standard definitions across the library, and `stimela/stimela.hpp` serves as the library header.

## Requirements

* A C++11-compatible compiler (`g++`)
* GNU `make`

## Building & Running Tests

Build all test binaries:

```bash
make build
```

Build and run the full test suite:

```bash
make tests
```

Build a single module's test binary (available targets: `string`, `array`, `stack`, `queue`, `list`, `set`, `map`, `error`):

```bash
make string
./testing/string.elf
```

Remove all compiled test executables:

```bash
make clean
```

## Usage

Include the headers you need and compile with `-std=c++11 -I.` pointing to the repository root:

```cpp
#include <stimela/string.hpp>
#include <stimela/array.hpp>
#include <stimela/error.hpp>

int main() {
    stimela::string greeting("hello");
    stimela::string upper = greeting.toUpperCase();

    stimela::array<int> numbers{1, 2, 3};
    stimela::error err("RuntimeError", upper);

    return 0;
}
```

```bash
g++ -std=c++11 -Wall -Werror -pedantic -I. -o app main.cpp
```

> **Note:** Methods across `stimela` classes are non-`const` and do not use default parameter values. Call methods on non-`const` instances and pass all declared arguments explicitly.