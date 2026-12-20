# Date (`stimela::date`)

Header: `<stimela/date.hpp>` (depends on `<stimela/standard.hpp>`, `<stimela/error.hpp>`, and `<time.h>`)

The `stimela::date` class represents a UTC date and time with millisecond precision, along with day-of-year, day-of-week, and the current local-to-GMT offset in minutes. It provides constructors for the current system time, Unix-epoch timestamps, and explicit date/time components, as well as getters, setters, and standard operator overloads.

To include and use the class:

```cpp
#include <stimela/date.hpp>

stimela::date now;
stimela::date epoch(0);
stimela::date custom(2026, 11, 19, 17, 30, 0, 0); // December 19, 2026 17:30:00.000 UTC

size_t year = custom.year();     // 2026
size_t month = custom.month();   // 11 (0-indexed: 0 = January, 11 = December)
size_t ts = custom.time();       // milliseconds since Unix epoch

```

---

## Class: `stimela::date`

A `<stimela::date>` object stores its state internally in ten private members:

* `size_t m_year`: Full calendar year (e.g., `2026`).
* `size_t m_month`: Zero-indexed month (`0`–`11`).
* `size_t m_day`: Day of the month (`1`–`31`).
* `size_t m_hour`: Hour of the day (`0`–`23`).
* `size_t m_minute`: Minute of the hour (`0`–`59`).
* `size_t m_second`: Second of the minute (`0`–`59`).
* `size_t m_millisecond`: Millisecond of the second (`0`–`999`).
* `size_t m_doy`: Zero-indexed day of the year (`0`–`365`).
* `size_t m_dow`: Zero-indexed day of the week (`0` = Sunday through `6` = Saturday).
* `intmax_t m_gmt`: Local timezone offset from UTC/GMT in minutes (`local - gmt`).



Copy operations copy all ten member fields directly. Move operations copy the state from `other` into `*this` and then reset `other` to the current system date/time via a default-constructed `date` instance.

All timestamp-based and component-based calculations enforce a maximum valid timestamp of `8640000000000000ULL` milliseconds since the Unix epoch (`1970-01-01T00:00:00.000Z`), corresponding to a maximum of `100000000ULL` days.

---

### Constructors & Destructor

#### `date()`

Constructs a date object initialized to the current system time in UTC.

When `TIME_UTC` is defined and compiling with C++17 or newer (or MSVC 1900+), it uses `timespec_get(&ts, TIME_UTC)` to obtain millisecond precision; otherwise it falls back to `::time(nullptr)` with `m_millisecond` set to `0`. `tm_sec` values greater than `59` (e.g., leap seconds) are clamped to `59`. `m_gmt` is computed as the difference in minutes between `localtime` and `gmtime`.

Throws:

* `stimela::error("Error", "Failed to get system time")` if `now_sec` is `static_cast<time_t>(-1)`.
* `stimela::error("RangeError", "System time precedes Unix epoch")` if `now_sec < 0`.
* `stimela::error("Error", "Failed to convert system time to UTC")` if `gmtime` returns `nullptr`.
* `stimela::error("Error", "Failed to convert system time to local time")` if `localtime` returns `nullptr`.



#### `date(time)`

* `time` `<const size_t>` Milliseconds since the Unix epoch (`1970-01-01T00:00:00.000Z`).



Constructs a date object from the given epoch timestamp in milliseconds, decomposing it into UTC calendar and time fields (`m_year` through `m_millisecond`), `m_doy`, and `m_dow`. `m_gmt` is computed from the current system time via `::time(nullptr)`, `gmtime`, and `localtime`.

Throws:

* `stimela::error("RangeError", "Invalid time value")` if `time > 8640000000000000ULL`.
* `stimela::error("Error", "Failed to get system time")` if `::time(nullptr)` fails.
* `stimela::error("Error", "Failed to convert system time to UTC")` if `gmtime` returns `nullptr`.
* `stimela::error("Error", "Failed to convert system time to local time")` if `localtime` returns `nullptr`.



#### `date(year, month, day)`

* `year` `<const size_t>` The year.
* `month` `<const size_t>` The zero-indexed month.
* `day` `<const size_t>` The day of the month.



Delegates to `date(year, month, day, 0, 0, 0, 0)`.

#### `date(year, month, day, hour, minute, second, millisecond)`

* `year` `<const size_t>` The year.
* `month` `<const size_t>` The zero-indexed month.
* `day` `<const size_t>` The day of the month.
* `hour` `<const size_t>` The hour.
* `minute` `<const size_t>` The minute.
* `second` `<const size_t>` The second.
* `millisecond` `<const size_t>` The millisecond.



Constructs a date object from explicit UTC components. Out-of-range component values carry over and normalize automatically (e.g., excess milliseconds carry into seconds, seconds into minutes, minutes into hours, hours into days, and months into years). `m_doy` and `m_dow` are calculated from the normalized date, and `m_gmt` is computed from the current system time.

Throws:

* `stimela::error("RangeError", "Invalid date value")` if carrying causes `size_t` overflow, if `carry_days` or `day` exceeds `100719529ULL`, if `extra_years` or the combined year exceeds `275760ULL`, if the normalized day count is negative or exceeds `100000000ULL`, or if the resulting millisecond timestamp exceeds `8640000000000000ULL`.
* `stimela::error("Error", "Failed to get system time")` if `::time(nullptr)` fails.
* `stimela::error("Error", "Failed to convert system time to UTC")` if `gmtime` returns `nullptr`.
* `stimela::error("Error", "Failed to convert system time to local time")` if `localtime` returns `nullptr`.



#### `date(other)`

* `other` `<const date&>`



Copy constructor. Copies all ten private member fields from `other` into `*this`.

#### `date(other)`

* `other` `<date&&>`



Move constructor. Copies `other` into `*this` via the copy constructor, then resets `other` by assigning a default-constructed `date()` (current system time) to it.

#### `~date()`

Destructor. Empty body.

---

### Methods

> **Note:** None of the member functions in `stimela::date` are marked `const`; they must be called on non-`const` instances.
> 
> 

#### `date.year()`

* Returns: `<size_t>` The value of `m_year`.



#### `date.year(year)`

* `year` `<const size_t>` The new year value.
* Returns: `<void>`



Reconstructs `*this` via `date(year, m_month, m_day, m_hour, m_minute, m_second, m_millisecond)` and move-assigns the result. May throw any error thrown by the 7-argument constructor.

#### `date.month()`

* Returns: `<size_t>` The zero-indexed month (`m_month`, `0`–`11`).



#### `date.month(month)`

* `month` `<const size_t>` The new zero-indexed month value.
* Returns: `<void>`



Reconstructs `*this` via `date(m_year, month, m_day, m_hour, m_minute, m_second, m_millisecond)` and move-assigns the result. Excess months normalize into years. May throw any error thrown by the 7-argument constructor.

#### `date.day()`

* Returns: `<size_t>` The day of the month (`m_day`, `1`–`31`).



#### `date.day(day)`

* `day` `<const size_t>` The new day value.
* Returns: `<void>`



Reconstructs `*this` via `date(m_year, m_month, day, m_hour, m_minute, m_second, m_millisecond)` and move-assigns the result. May throw any error thrown by the 7-argument constructor.

#### `date.hour()`

* Returns: `<size_t>` The hour (`m_hour`, `0`–`23`).



#### `date.hour(hour)`

* `hour` `<const size_t>` The new hour value.
* Returns: `<void>`



Reconstructs `*this` via `date(m_year, m_month, m_day, hour, m_minute, m_second, m_millisecond)` and move-assigns the result. Excess hours normalize into days. May throw any error thrown by the 7-argument constructor.

#### `date.minute()`

* Returns: `<size_t>` The minute (`m_minute`, `0`–`59`).



#### `date.minute(minute)`

* `minute` `<const size_t>` The new minute value.
* Returns: `<void>`



Reconstructs `*this` via `date(m_year, m_month, m_day, m_hour, minute, m_second, m_millisecond)` and move-assigns the result. Excess minutes normalize into hours. May throw any error thrown by the 7-argument constructor.

#### `date.second()`

* Returns: `<size_t>` The second (`m_second`, `0`–`59`).



#### `date.second(second)`

* `second` `<const size_t>` The new second value.
* Returns: `<void>`



Reconstructs `*this` via `date(m_year, m_month, m_day, m_hour, m_minute, second, m_millisecond)` and move-assigns the result. Excess seconds normalize into minutes. May throw any error thrown by the 7-argument constructor.

#### `date.millisecond()`

* Returns: `<size_t>` The millisecond (`m_millisecond`, `0`–`999`).



#### `date.millisecond(millisecond)`

* `millisecond` `<const size_t>` The new millisecond value.
* Returns: `<void>`



Reconstructs `*this` via `date(m_year, m_month, m_day, m_hour, m_minute, m_second, millisecond)` and move-assigns the result. Excess milliseconds normalize into seconds. May throw any error thrown by the 7-argument constructor.

#### `date.time()`

* Returns: `<size_t>` Milliseconds elapsed since the Unix epoch (`1970-01-01T00:00:00.000Z`).



Computes the UTC epoch timestamp in milliseconds from `m_year` through `m_millisecond`.

Throws:

* `stimela::error("RangeError", "Date precedes Unix epoch")` if the computed day offset from the Unix epoch is negative.



#### `date.time(time)`

* `time` `<const size_t>` Milliseconds since the Unix epoch (`1970-01-01T00:00:00.000Z`).
* Returns: `<void>`



Converts the given timestamp into UTC date and time components, then reconstructs `*this` via `date(year, month, day, hour, minute, second, millisecond)` and move-assigns the result.

Throws:

* `stimela::error("RangeError", "Invalid time value")` if `time > 8640000000000000ULL`, or any error thrown by the 7-argument constructor.



#### `date.doy()`

* Returns: `<size_t>` The zero-indexed day of the year (`m_doy`, `0`–`365`).



#### `date.dow()`

* Returns: `<size_t>` The zero-indexed day of the week (`m_dow`, `0` = Sunday through `6` = Saturday).



#### `date.gmt()`

* Returns: `<intmax_t>` The local timezone offset from GMT/UTC in minutes (`m_gmt`).



---

### Operators

#### `operator=(other)` (copy assignment)

* `other` `<const date&>`
* Returns: `<date&>` Reference to `*this`.



Copies all ten member fields from `other` into `*this`. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator=(other)` (move assignment)

* `other` `<date&&>`
* Returns: `<date&>` Reference to `*this`.



Copies `other` into `*this`, then resets `other` by assigning a default-constructed `date()` (current system time) to it. Safe for self-assignment (`if (this == &other) return *this;`).

#### `operator==(other)`

* `other` `<const date&>`
* Returns: `<bool>` `true` if `m_year`, `m_month`, `m_day`, `m_hour`, `m_minute`, `m_second`, and `m_millisecond` are all equal to those of `other`; otherwise `false`.



Does not compare `m_doy`, `m_dow`, or `m_gmt`.

#### `operator!=(other)`

* `other` `<const date&>`
* Returns: `<bool>` `true` if any of `m_year`, `m_month`, `m_day`, `m_hour`, `m_minute`, `m_second`, or `m_millisecond` differs from `other`; otherwise `false`.



Does not compare `m_doy`, `m_dow`, or `m_gmt`.