# stimela

A lightweight, header-only **C++11** standard library providing core data structures, utilities, JSON handling, error types, and a regular expression engine under the `stimela` namespace.

---

## Features & Modules

Each module is self-contained in `stimela/` and accompanied by dedicated documentation in `readme/` and unit tests in `testing/`.

| Module | Header | Documentation | Description |
| :--- | :--- | :--- | :--- |
| **Array** | `stimela/array.hpp` | [readme/array.md](readme/array.md) | Dynamic/contiguous array container |
| **Date** | `stimela/date.hpp` | [readme/date.md](readme/date.md) | Date and time utilities |
| **Error** | `stimela/error.hpp` | [readme/error.md](readme/error.md) | Error/exception types |
| **JSON** | `stimela/json.hpp` | [readme/json.md](readme/json.md) | JSON parsing and serialization |
| **List** | `stimela/list.hpp` | [readme/list.md](readme/list.md) | Linked list container |
| **Map** | `stimela/map.hpp` | [readme/map.md](readme/map.md) | Key-value associative container |
| **Math** | `stimela/math.hpp` | [readme/math.md](readme/math.md) | Mathematical functions and utilities |
| **Queue** | `stimela/queue.hpp` | [readme/queue.md](readme/queue.md) | FIFO queue container |
| **RegExp** | `stimela/regexp.hpp` | [readme/regexp.md](readme/regexp.md) | Bytecode-based regular expression engine |
| **Set** | `stimela/set.hpp` | [readme/set.md](readme/set.md) | Unique element container |
| **Stack** | `stimela/stack.hpp` | [readme/stack.md](readme/stack.md) | LIFO stack container |
| **String** | `stimela/string.hpp` | [readme/string.md](readme/string.md) | String manipulation and storage |

Additional headers:
* `stimela/standard.hpp` — Shared standard definitions and includes.
* `stimela/stimela.hpp` — Umbrella header for including the library.

---

## Project Structure

```text
stimela/
├── LICENSE          # MIT License
├── makefile         # Build and test automation
├── ReadMe.md        # Project overview
├── readme/          # Per-module Markdown documentation
├── stimela/         # Header-only library files (*.hpp)
└── testing/         # Module test suites (*.cpp)
```

---

## Requirements

* A C++11-compatible compiler (`g++` is used in the `makefile`).
* `make` (optional, for building and running the test suites).

---

## Usage

Because `stimela` is header-only, no separate library compilation is required. Add the repository root to your include path (`-I.`) and include the specific headers you need (or `stimela/stimela.hpp`):

```cpp
#include <stimela/string.hpp>
#include <stimela/regexp.hpp>

int main() {
    stimela::string text("123 Hello 456");
    stimela::regexp re(stimela::string("[a-z]+"), stimela::string("gi"));
    size_t idx = re.index_of(text); // 4
    return 0;
}
```

Compile your program with `-std=c++11` and `-I/path/to/stimela`:

```bash
g++ -std=c++11 -I. main.cpp -o main
```

---

## Building & Running Tests

The provided `makefile` compiles every test suite with strict warnings (`-Wall -Wextra -Wpedantic -Wshadow`), debug symbols (`-g -O0`), and `-std=c++11`.

* **Build all test binaries:**
  ```bash
  make build
  ```

* **Build and run all tests:**
  ```bash
  make test
  ```

* **Build an individual module's test binary** (e.g., `regexp`, `string`, `json`):
  ```bash
  make regexp
  ./testing/regexp.elf
  ```

---

## Documentation

Detailed API references and usage examples for each class are located in the [`readme/`](readme/) directory.

---

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.