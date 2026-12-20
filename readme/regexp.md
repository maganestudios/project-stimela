# Class: `stimela::regexp`

**Header:** `<stimela/regexp.hpp>`

The `stimela::regexp` class compiles and executes regular expressions using an internal bytecode virtual machine with state-visited depth-first execution, grouping, alternation, quantifiers, character classes, and anchors. It depends on `<stimela/standard.hpp>`, `<stimela/string.hpp>`, and `<stimela/error.hpp>`.

To include the module:

```cpp
#include <stimela/regexp.hpp>

```

### Usage Example

```cpp
#include <stimela/regexp.hpp>

stimela::regexp re(stimela::string("[a-z]+"), stimela::string("gi"));
size_t idx = re.index_of(stimela::string("123 Hello 456")); // 4
bool found = re.search(stimela::string("123 Hello"));         // true
bool exact = re.match(stimela::string("Hello"));              // true
stimela::string stripped = re.replaceAll(stimela::string("a1b2c3")); // "123"

```

---

## Flags

Flags are passed as a `stimela::string` to the constructor. Duplicate or unrecognized flags throw `stimela::error` with type `"SyntaxError"`.

| Flag | Member | Description |
| --- | --- | --- |
| `g` | `m_global` | Global matching; causes `replace()` to remove all non-overlapping matches instead of only the first. |
| `i` | `m_ignore_case` | Case-insensitive ASCII matching for literals and character classes. |
| `m` | `m_multiline` | Allows `^` and `$` anchors to match immediately after or before `\n` and `\r`. |
| `s` | `m_dot_all` | Allows `.` to match newline (`\n`) and carriage return (`\r`) characters. |
| `u` | `m_unicode` | Enables stricter syntax checks (rejects lone `{` quantifier brackets and shorthand classes inside character class ranges; disallows quantifying `^`, `$`, `\b`, and `\B`). |
| `y` | `m_sticky` | Restricts matching in `index_of()`, `last_index_of()`, `search()`, `replace()`, and `replaceAll()` to index `0` (or the current cursor position while advancing through matches in `replace()`/`replaceAll()`). |
| `d` | `m_has_indices` | Parsed and stored as a boolean flag (`m_has_indices`). |
| `v` | `m_unicode_sets` | Enables the same stricter syntax checks as `u`; cannot be combined with `u`.

 |

---

## Constructors & Destructor

### `regexp()`

Constructs an empty regular expression with no pattern and no flags by delegating to `regexp(string(), string())`.

### `regexp(search)`

* `search` `<const stimela::string&>` Regular expression pattern.



Constructs a regular expression with the given `search` pattern and no flags by delegating to `regexp(search, string())`.

### `regexp(search, flags)`

* `search` `<const stimela::string&>` Regular expression pattern.
* `flags` `<const stimela::string&>` String of flag characters (`g`, `i`, `m`, `s`, `u`, `y`, `d`, `v`).



Parses `flags` and compiles `search` into internal bytecode (`inst_t* m_prog`) and 256-bit character class bitsets (`cclass_t* m_classes`). Throws `stimela::error` with type `"SyntaxError"` on invalid flags, invalid combinations (`u` + `v`), or malformed regular expression syntax, and `"RangeError"` if a quantifier value or expanded bytecode exceeds `65536`.

### `regexp(other)` *(Copy Constructor)*

* `other` `<const regexp&>`



Creates a deep copy of `other`, duplicating `m_source`, `m_flags`, boolean flag states, compiled bytecode (`m_prog` / `m_prog_len`), and character class array (`m_classes` / `m_class_len`).

### `regexp(other)` *(Move Constructor)*

* `other` `<regexp&&>`



Transfers ownership of `other`'s internal buffers and state to the new instance, resetting `other`'s pointers to `nullptr` and its counts and flags to zero/`false`.

### `~regexp()`

Releases the dynamically allocated bytecode (`m_prog`) and character class (`m_classes`) arrays.

---

## Operators

### `operator=(other)` *(Copy Assignment)*

* `other` `<const regexp&>`
* Returns: `<regexp&>`



Deep-copies the bytecode, character classes, source, and flags from `other` (with self-assignment guard and exception-safe allocation before replacing existing buffers).

### `operator=(other)` *(Move Assignment)*

* `other` `<regexp&&>`
* Returns: `<regexp&>`



Releases existing buffers and moves ownership of `other`'s buffers and state into `*this`, leaving `other` in an empty reset state.

---

## Methods

### `regexp.index_of(pattern)`

* `pattern` `<const stimela::string&>` Input string to search.
* Returns: `<size_t>`



Searches forward from index `0` for the first match of the compiled regular expression in `pattern`.

* Returns `0` if the compiled program is empty (`m_prog == nullptr || m_prog_len == 0`).
* Returns the starting index of the first match, or `static_cast<size_t>(-1)` if no match is found.
* When the `y` (sticky) flag is set, only attempts to match at index `0`.



### `regexp.last_index_of(pattern)`

* `pattern` `<const stimela::string&>` Input string to search.
* Returns: `<size_t>`



Searches backward from `pattern.size()` (or `0` when the `y` sticky flag is set) down to `0` for the last starting index where the regular expression matches.

* Returns `0` (if `y` is set) or `pattern.size()` (otherwise) when the compiled program is empty.
* Returns the starting index of the match, or `static_cast<size_t>(-1)` if no match is found.



### `regexp.match(pattern)`

* `pattern` `<const stimela::string&>` Input string to test.
* Returns: `<bool>`



Tests whether the compiled regular expression matches the entire string `pattern` from index `0` to `pattern.size()`. Returns `pattern.size() == 0` if the compiled program is empty.

### `regexp.replace(pattern)`

* `pattern` `<const stimela::string&>` Input string to process.
* Returns: `<stimela::string>`



Returns a copy of `pattern` with matched substrings removed.

* If the `g` (global) flag is not set, removes only the first match.
* If the `g` (global) flag is set, removes all non-overlapping matches, advancing by one character on zero-length matches to avoid infinite loops.
* If the `y` (sticky) flag is set, stops searching at the first position that fails to match and copies the remainder unchanged.
* Returns a copy of `pattern` unchanged if the compiled program is empty or no match is found.



### `regexp.replaceAll(pattern)`

* `pattern` `<const stimela::string&>` Input string to process.
* Returns: `<stimela::string>`



Returns a copy of `pattern` with all non-overlapping matches removed regardless of whether the `g` (global) flag is set. Advances by one character on zero-length matches, stops at the first non-match when `y` is set, and returns a copy of `pattern` unchanged if the compiled program is empty or no match is found.

### `regexp.search(pattern)`

* `pattern` `<const stimela::string&>` Input string to search.
* Returns: `<bool>`



Searches forward from index `0` and returns `true` if a match exists at or after index `0` (or strictly at index `0` when the `y` sticky flag is set), and `false` otherwise. Returns `true` if the compiled program is empty.

---

## Notes

### Supported Pattern Syntax

The compiler translates patterns into a bytecode VM supporting:

* **Anchors & boundaries:** `^`, `$`, `\b`, `\B`.
* **Wildcards & literals:** `.` (respecting `s`), literals, and escapes (`\n`, `\r`, `\t`, `\f`, `\v`, `\0`, `\cX`, `\xHH`, `\uHHHH` encoded to UTF-8).
* **Character classes:** `[...]`, `[^...]`, ranges (`a-z`), and shorthand classes (`\d`, `\D`, `\w`, `\W`, `\s`, `\S`).
* **Groups & alternation:** `(...)`, non-capturing `(?:...)`, named `(?<name>...)` (parsed for syntax only; capturing/backreferences and lookahead assertions are not implemented), and alternation `|`.
* **Quantifiers:** greedy and lazy (`?` suffix) forms of `*`, `+`, `?`, `{n}`, `{n,}`, and `{n,m}` (bounded by `max_prog_limit = 65536`).



### Error Handling

Invalid flags or malformed patterns throw `stimela::error` with name `"SyntaxError"` during construction, including duplicate flags, combining `u` and `v`, unmatched parentheses, unterminated groups or character classes, invalid ranges, reversed `{n,m}` bounds, unquantifiable atoms, and trailing backslashes. Quantifier values or expanded bytecode exceeding `65536` throw `stimela::error` with name `"RangeError"`.

### Behavior of `replace()` and `replaceAll()`

Neither `replace()` nor `replaceAll()` accepts a replacement string parameter; both methods strip matched substrings from the input `pattern`.