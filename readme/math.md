# Math (`stimela::math`)

**Header:** `<stimela/math.hpp>`

The `stimela::math` struct provides mathematical constants and `static` functions for numeric operations, including trigonometry, logarithms, rounding, bitwise operations, floating-point precision helpers, and pseudorandom number generation. It depends on `<stimela/standard.hpp>` and `<math.h>`.

To include the module:

```cpp
#include <stimela/math.hpp>

```

### Usage Example

The following example uses constants and functions from `stimela::math`:

```cpp
#include <stimela/math.hpp>

double area = stimela::math::pi * stimela::math::pow(5.0, 2.0);
double hyp = stimela::math::hypot(3.0, 4.0);        // 5.0
double exact = stimela::math::sumPrecise(0.1, 0.2); // Exact rounded sum
double r = stimela::math::random();                 // [0.0, 1.0)

```

---

## Constants

All constants are declared as `static constexpr double` within `stimela::math`:

| Name | Type | Value |
| --- | --- | --- |
| `pi` | `<double>` | `3.141592653589793` |
| `e` | `<double>` | `2.718281828459045` |
| `sqrt2` | `<double>` | `1.414213562373095` |
| `sqrt3` | `<double>` | `1.732050807568877` |
| `ln2` | `<double>` | `0.693147180559945` |
| `ln10` | `<double>` | `2.302585092994046` |
| `phi` | `<double>` | `1.618033988749895` |
| `egamma` | `<double>` | `0.577215664901533`

 |

---

## Functions

### `stimela::math::abs(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the absolute value of `value` via `::fabs(value)`.

### `stimela::math::acos(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the arccosine (in radians) of `value` via `::acos(value)`. Returns `NAN` if `value` is `NaN`, less than `-1.0`, or greater than `1.0`.

### `stimela::math::acosh(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the hyperbolic arccosine of `value` via `::acosh(value)`. Returns `NAN` if `value` is `NaN` or less than `1.0`.

### `stimela::math::asin(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the arcsine (in radians) of `value` via `::asin(value)`. Returns `NAN` if `value` is `NaN`, less than `-1.0`, or greater than `1.0`.

### `stimela::math::asinh(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the hyperbolic arcsine of `value` via `::asinh(value)`.

### `stimela::math::atan(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the arctangent (in radians) of `value` via `::atan(value)`.

### `stimela::math::atan2(y, x)`

* `y` `<const double>`
* `x` `<const double>`
* Returns: `<double>`



Returns the angle (in radians) in the plane between the positive x-axis and the ray from `(0, 0)` to `(x, y)` via `::atan2(y, x)`.

### `stimela::math::atanh(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the hyperbolic arctangent of `value` via `::atanh(value)`. Returns `NAN` if `value` is `NaN`, less than `-1.0`, or greater than `1.0`.

### `stimela::math::cbrt(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the cube root of `value` via `::cbrt(value)`.

### `stimela::math::ceil(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the smallest integer value greater than or equal to `value` via `::ceil(value)`.

### `stimela::math::clz32(value)`

* `value` `<const intmax_t>`
* Returns: `<intmax_t>`



Converts `value` to an unsigned 32-bit integer (`uint32_t`) and returns the number of leading zero bits. Returns `32` if the converted value is `0u`.

### `stimela::math::cos(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the cosine of `value` (in radians) via `::cos(value)`.

### `stimela::math::cosh(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the hyperbolic cosine of `value` via `::cosh(value)`.

### `stimela::math::exp(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns $e^{\text{value}}$ via `::exp(value)`.

### `stimela::math::expm1(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns $e^{\text{value}} - 1$ via `::expm1(value)`.

### `stimela::math::floor(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the largest integer value less than or equal to `value` via `::floor(value)`.

### `stimela::math::f16round(value)`

* `value` `<const double>`
* Returns: `<double>`



Rounds `value` to the nearest IEEE 754 binary16 (half-precision) floating-point representation using round-half-to-even (ties to even), preserving sign via `::copysign`.

* Returns `value` unchanged for `NaN`, `±Infinity`, and `±0.0`.
* Overflows to signed `INFINITY` when `|value| >= 65520.0`.
* Handles subnormal values below $2^{-14}$ with `::ldexp(..., -24)` rounding and normal values via `::frexp` / `::ldexp`.



### `stimela::math::fround(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the nearest 32-bit single-precision float representation of `value`, cast back to `double`.

### `stimela::math::hypot(...value)`

* `...value` `<const Args&...>` Variadic arguments convertible to `double`.
* Returns: `<double>`



Returns the square root of the sum of squares of its arguments ($\sqrt{x_1^2 + x_2^2 + \dots}$) using scaling by the maximum absolute value and compensated summation to prevent overflow and underflow.

* Returns `0.0` if called with no arguments or if all arguments are `±0.0`.
* Returns `INFINITY` if any argument is `±Infinity` (even if another argument is `NaN`).
* Returns `NAN` if any argument is `NaN` and none are infinite.



### `stimela::math::imul(a, b)`

* `a` `<const intmax_t>`
* `b` `<const intmax_t>`
* Returns: `<intmax_t>`



Performs C-like 32-bit unsigned multiplication on the truncated `uint32_t` values of `a` and `b`, and returns the result interpreted as a signed 32-bit integer (`int32_t`) widened to `intmax_t`.

### `stimela::math::log(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the natural logarithm ($\ln$) of `value` via `::log(value)`. Returns `NAN` if `value` is `NaN` or less than `0.0`.

### `stimela::math::log10(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the base-10 logarithm of `value` via `::log10(value)`. Returns `NAN` if `value` is `NaN` or less than `0.0`.

### `stimela::math::log1p(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns $\ln(1 + \text{value})$ via `::log1p(value)`. Returns `NAN` if `value` is `NaN` or less than `-1.0`.

### `stimela::math::log2(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the base-2 logarithm of `value` via `::log2(value)`. Returns `NAN` if `value` is `NaN` or less than `0.0`.

### `stimela::math::max(...value)`

* `...value` `<const Args&...>` Variadic arguments convertible to `double`.
* Returns: `<double>`



Returns the largest of the given arguments.

* Returns `-INFINITY` if called with no arguments.
* Returns `NAN` if any argument is `NaN`.
* Distinguishes signed zeros: `+0.0` is treated as greater than `-0.0`.



### `stimela::math::min(...value)`

* `...value` `<const Args&...>` Variadic arguments convertible to `double`.
* Returns: `<double>`



Returns the smallest of the given arguments.

* Returns `INFINITY` if called with no arguments.
* Returns `NAN` if any argument is `NaN`.
* Distinguishes signed zeros: `-0.0` is treated as less than `+0.0`.



### `stimela::math::pow(base, exponent)`

* `base` `<const double>`
* `exponent` `<const double>`
* Returns: `<double>`



Returns `base` raised to the power of `exponent` via `::pow(base, exponent)`.

* Returns `NAN` if `exponent` is `NaN`.
* Returns `1.0` if `exponent` is `0.0` (including `-0.0`), regardless of `base`.
* Returns `NAN` if `base` is `NaN`.
* Returns `NAN` if `|base| == 1.0` and `exponent` is `±Infinity`.



### `stimela::math::random()`

* Returns: `<double>`



Returns a pseudorandom floating-point number in the range `[0.0, 1.0)` using a 64-bit SplitMix64-style generator.

* On first call, the internal `static uint64_t state` is seeded using pointer-derived entropy (`&seeded` and `&state`).
* Produces 53 bits of precision by multiplying `(z >> 11)` by `1.0 / 9007199254740992.0` ($2^{-53}$).



### `stimela::math::round(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns `value` rounded to the nearest integer, rounding ties (`.5`) toward $+\infty$.

* Returns `value` unchanged for `NaN`, `±Infinity`, `±0.0`, or values with `|value| >= 4503599627370496.0` ($2^{52}$).
* Preserves the sign of zero when rounding negative values in `(-0.5, 0.0)` to `-0.0`.



### `stimela::math::sign(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns `1.0` if `value > 0.0`, `-1.0` if `value < 0.0`, and `value` itself if `value` is `NaN`, `+0.0`, or `-0.0`.

### `stimela::math::sin(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the sine of `value` (in radians) via `::sin(value)`.

### `stimela::math::sinh(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the hyperbolic sine of `value` via `::sinh(value)`.

### `stimela::math::sqrt(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the square root of `value` via `::sqrt(value)`. Returns `NAN` if `value` is `NaN` or less than `0.0`.

### `stimela::math::sumPrecise(...value)`

* `...value` `<const Args&...>` Variadic arguments convertible to `double`.
* Returns: `<double>`



Computes the correctly rounded sum of all arguments using Shewchuk-style adaptive floating-point expansion (partial sums) with overflow tracking in multiples of $2^{1023}$.

* Returns `-0.0` if called with no arguments or if all arguments are `-0.0`.
* Returns `NAN` if any argument is `NaN`, or if both `+Infinity` and `-Infinity` are present.
* Returns `INFINITY` or `-INFINITY` if only one sign of infinity is present.
* Tracks overflow/underflow against $2^{1023}$ and resolves the final rounded result against `DBL_MAX` and `±INFINITY`.



### `stimela::math::tan(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the tangent of `value` (in radians) via `::tan(value)`.

### `stimela::math::tanh(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the hyperbolic tangent of `value` via `::tanh(value)`.

### `stimela::math::trunc(value)`

* `value` `<const double>`
* Returns: `<double>`



Returns the integer part of `value` by removing any fractional digits via `::trunc(value)`.

---

## Notes

### Thread Safety of `random()`

`stimela::math::random()` maintains function-local `static` state (`state` and `seeded`) without synchronization and is not thread-safe for concurrent calls across threads.

### Special Value Handling

Several functions explicitly guard against domain errors (returning `NAN` for out-of-range inputs in `acos`, `acosh`, `asin`, `atanh`, `log`, `log10`, `log1p`, `log2`, `sqrt`, and `pow`) and preserve signed zero semantics (`min`, `max`, `round`, `sign`, `sumPrecise`) consistent with IEEE 754 and ECMAScript `Math` behavior.

### Variadic Functions

`hypot`, `max`, `min`, and `sumPrecise` accept any number of arguments convertible to `double` via C++ variadic templates.