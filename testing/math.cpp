#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Constant pi matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::pi - 3.141592653589793) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Constant pi matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Constant pi matches expected value\033[0m\n");
        }
    }

    /* Test 02: Constant e matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::e - 2.718281828459045) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Constant e matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Constant e matches expected value\033[0m\n");
        }
    }

    /* Test 03: Constant sqrt2 matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sqrt2 - 1.414213562373095) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Constant sqrt2 matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Constant sqrt2 matches expected value\033[0m\n");
        }
    }

    /* Test 04: Constant sqrt3 matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sqrt3 - 1.732050807568877) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: Constant sqrt3 matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: Constant sqrt3 matches expected value\033[0m\n");
        }
    }

    /* Test 05: Constant ln2 matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::ln2 - 0.693147180559945) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Constant ln2 matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Constant ln2 matches expected value\033[0m\n");
        }
    }

    /* Test 06: Constant ln10 matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::ln10 - 2.302585092994046) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Constant ln10 matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Constant ln10 matches expected value\033[0m\n");
        }
    }

    /* Test 07: Constant phi matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::phi - 1.618033988749895) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Constant phi matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Constant phi matches expected value\033[0m\n");
        }
    }

    /* Test 08: Constant egamma matches expected value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::egamma - 0.577215664901533) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Constant egamma matches expected value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Constant egamma matches expected value\033[0m\n");
        }
    }

    /* Test 09: abs() with positive number */
    {
        report.total++;
        bool ok = (stimela::math::abs(42.5) == 42.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: abs() with positive number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: abs() with positive number\033[0m\n");
        }
    }

    /* Test 10: abs() with negative number */
    {
        report.total++;
        bool ok = (stimela::math::abs(-42.5) == 42.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: abs() with negative number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: abs() with negative number\033[0m\n");
        }
    }

    /* Test 11: abs() with negative zero returns positive zero */
    {
        report.total++;
        double res = stimela::math::abs(-0.0);
        bool ok = (res == 0.0) && !signbit(res);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: abs() with negative zero returns positive zero\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: abs() with negative zero returns positive zero\033[0m\n");
        }
    }

    /* Test 12: abs() with negative infinity returns positive infinity */
    {
        report.total++;
        double res = stimela::math::abs(-INFINITY);
        bool ok = isinf(res) && (res > 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: abs() with negative infinity returns positive infinity\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: abs() with negative infinity returns positive infinity\033[0m\n");
        }
    }

    /* Test 13: abs() with NaN returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::abs(NAN));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: abs() with NaN returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: abs() with NaN returns NaN\033[0m\n");
        }
    }

    /* Test 14: acos(1.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::acos(1.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: acos(1.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: acos(1.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 15: acos(0.0) returns pi / 2 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::acos(0.0) - (stimela::math::pi / 2.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: acos(0.0) returns pi / 2\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: acos(0.0) returns pi / 2\033[0m\n");
        }
    }

    /* Test 16: acos(-1.0) returns pi */
    {
        report.total++;
        bool ok = (fabs(stimela::math::acos(-1.0) - stimela::math::pi) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: acos(-1.0) returns pi\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: acos(-1.0) returns pi\033[0m\n");
        }
    }

    /* Test 17: acos() out of domain (> 1.0) returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::acos(1.5));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: acos() out of domain (> 1.0) returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: acos() out of domain (> 1.0) returns NaN\033[0m\n");
        }
    }

    /* Test 18: acos() out of domain (< -1.0) returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::acos(-1.5));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: acos() out of domain (< -1.0) returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: acos() out of domain (< -1.0) returns NaN\033[0m\n");
        }
    }

    /* Test 19: acosh(1.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::acosh(1.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: acosh(1.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: acosh(1.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 20: acosh(2.0) matches standard C acosh(2.0) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::acosh(2.0) - ::acosh(2.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: acosh(2.0) matches standard C acosh(2.0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: acosh(2.0) matches standard C acosh(2.0)\033[0m\n");
        }
    }

    /* Test 21: acosh() with value < 1.0 returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::acosh(0.5));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: acosh() with value < 1.0 returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: acosh() with value < 1.0 returns NaN\033[0m\n");
        }
    }

    /* Test 22: asin(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::asin(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: asin(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: asin(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 23: asin(1.0) returns pi / 2 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::asin(1.0) - (stimela::math::pi / 2.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: asin(1.0) returns pi / 2\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: asin(1.0) returns pi / 2\033[0m\n");
        }
    }

    /* Test 24: asin(-1.0) returns -pi / 2 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::asin(-1.0) - (-stimela::math::pi / 2.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: asin(-1.0) returns -pi / 2\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: asin(-1.0) returns -pi / 2\033[0m\n");
        }
    }

    /* Test 25: asin() out of domain returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::asin(2.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: asin() out of domain returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: asin() out of domain returns NaN\033[0m\n");
        }
    }

    /* Test 26: asinh(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::asinh(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: asinh(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: asinh(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 27: asinh(1.0) matches standard C asinh(1.0) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::asinh(1.0) - ::asinh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: asinh(1.0) matches standard C asinh(1.0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: asinh(1.0) matches standard C asinh(1.0)\033[0m\n");
        }
    }

    /* Test 28: asinh(-1.0) is odd (-asinh(1.0)) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::asinh(-1.0) + stimela::math::asinh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: asinh(-1.0) is odd (-asinh(1.0))\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: asinh(-1.0) is odd (-asinh(1.0))\033[0m\n");
        }
    }

    /* Test 29: atan(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: atan(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: atan(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 30: atan(1.0) returns pi / 4 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan(1.0) - (stimela::math::pi / 4.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: atan(1.0) returns pi / 4\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: atan(1.0) returns pi / 4\033[0m\n");
        }
    }

    /* Test 31: atan(-1.0) returns -pi / 4 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan(-1.0) - (-stimela::math::pi / 4.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: atan(-1.0) returns -pi / 4\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: atan(-1.0) returns -pi / 4\033[0m\n");
        }
    }

    /* Test 32: atan(INFINITY) returns pi / 2 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan(INFINITY) - (stimela::math::pi / 2.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: atan(INFINITY) returns pi / 2\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: atan(INFINITY) returns pi / 2\033[0m\n");
        }
    }

    /* Test 33: atan2(1.0, 1.0) in Quadrant I returns pi / 4 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan2(1.0, 1.0) - (stimela::math::pi / 4.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: atan2(1.0, 1.0) in Quadrant I returns pi / 4\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: atan2(1.0, 1.0) in Quadrant I returns pi / 4\033[0m\n");
        }
    }

    /* Test 34: atan2(1.0, -1.0) in Quadrant II returns 3 * pi / 4 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan2(1.0, -1.0) - (3.0 * stimela::math::pi / 4.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: atan2(1.0, -1.0) in Quadrant II returns 3 * pi / 4\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: atan2(1.0, -1.0) in Quadrant II returns 3 * pi / 4\033[0m\n");
        }
    }

    /* Test 35: atan2(-1.0, -1.0) in Quadrant III returns -3 * pi / 4 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan2(-1.0, -1.0) - (-3.0 * stimela::math::pi / 4.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: atan2(-1.0, -1.0) in Quadrant III returns -3 * pi / 4\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: atan2(-1.0, -1.0) in Quadrant III returns -3 * pi / 4\033[0m\n");
        }
    }

    /* Test 36: atan2(-1.0, 1.0) in Quadrant IV returns -pi / 4 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan2(-1.0, 1.0) - (-stimela::math::pi / 4.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: atan2(-1.0, 1.0) in Quadrant IV returns -pi / 4\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: atan2(-1.0, 1.0) in Quadrant IV returns -pi / 4\033[0m\n");
        }
    }

    /* Test 37: atan2(1.0, 0.0) returns pi / 2 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atan2(1.0, 0.0) - (stimela::math::pi / 2.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: atan2(1.0, 0.0) returns pi / 2\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: atan2(1.0, 0.0) returns pi / 2\033[0m\n");
        }
    }

    /* Test 38: atan2(0.0, 0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::atan2(0.0, 0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: atan2(0.0, 0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: atan2(0.0, 0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 39: atanh(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atanh(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: atanh(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: atanh(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 40: atanh(0.5) matches standard C atanh(0.5) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::atanh(0.5) - ::atanh(0.5)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: atanh(0.5) matches standard C atanh(0.5)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: atanh(0.5) matches standard C atanh(0.5)\033[0m\n");
        }
    }

    /* Test 41: atanh(1.0) returns +INFINITY */
    {
        report.total++;
        double res = stimela::math::atanh(1.0);
        bool ok = isinf(res) && (res > 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: atanh(1.0) returns +INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: atanh(1.0) returns +INFINITY\033[0m\n");
        }
    }

    /* Test 42: atanh(-1.0) returns -INFINITY */
    {
        report.total++;
        double res = stimela::math::atanh(-1.0);
        bool ok = isinf(res) && (res < 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: atanh(-1.0) returns -INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: atanh(-1.0) returns -INFINITY\033[0m\n");
        }
    }

    /* Test 43: atanh() out of domain returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::atanh(2.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: atanh() out of domain returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: atanh() out of domain returns NaN\033[0m\n");
        }
    }

    /* Test 44: cbrt(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::cbrt(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: cbrt(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: cbrt(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 45: cbrt(27.0) returns 3.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cbrt(27.0) - 3.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: cbrt(27.0) returns 3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: cbrt(27.0) returns 3.0\033[0m\n");
        }
    }

    /* Test 46: cbrt(-27.0) returns -3.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cbrt(-27.0) - (-3.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: cbrt(-27.0) returns -3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: cbrt(-27.0) returns -3.0\033[0m\n");
        }
    }

    /* Test 47: cbrt(1.0) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cbrt(1.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: cbrt(1.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: cbrt(1.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 48: ceil() rounds positive fraction upward */
    {
        report.total++;
        bool ok = (stimela::math::ceil(2.1) == 3.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: ceil() rounds positive fraction upward\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: ceil() rounds positive fraction upward\033[0m\n");
        }
    }

    /* Test 49: ceil() rounds negative fraction toward zero */
    {
        report.total++;
        bool ok = (stimela::math::ceil(-2.9) == -2.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: ceil() rounds negative fraction toward zero\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: ceil() rounds negative fraction toward zero\033[0m\n");
        }
    }

    /* Test 50: ceil() leaves exact integer unchanged */
    {
        report.total++;
        bool ok = (stimela::math::ceil(5.0) == 5.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: ceil() leaves exact integer unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: ceil() leaves exact integer unchanged\033[0m\n");
        }
    }

    /* Test 51: ceil(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::ceil(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: ceil(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: ceil(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 52: clz32(0) returns 32 */
    {
        report.total++;
        bool ok = (stimela::math::clz32(0) == 32);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: clz32(0) returns 32\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: clz32(0) returns 32\033[0m\n");
        }
    }

    /* Test 53: clz32(1) returns 31 */
    {
        report.total++;
        bool ok = (stimela::math::clz32(1) == 31);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: clz32(1) returns 31\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: clz32(1) returns 31\033[0m\n");
        }
    }

    /* Test 54: clz32(0x80000000) returns 0 */
    {
        report.total++;
        bool ok = (stimela::math::clz32(0x80000000) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: clz32(0x80000000) returns 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: clz32(0x80000000) returns 0\033[0m\n");
        }
    }

    /* Test 55: clz32(0x0000FFFF) returns 16 */
    {
        report.total++;
        bool ok = (stimela::math::clz32(0x0000FFFF) == 16);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: clz32(0x0000FFFF) returns 16\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: clz32(0x0000FFFF) returns 16\033[0m\n");
        }
    }

    /* Test 56: clz32(-1) returns 0 (32-bit unsigned conversion) */
    {
        report.total++;
        bool ok = (stimela::math::clz32(-1) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: clz32(-1) returns 0 (32-bit unsigned conversion)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: clz32(-1) returns 0 (32-bit unsigned conversion)\033[0m\n");
        }
    }

    /* Test 57: cos(0.0) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cos(0.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: cos(0.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: cos(0.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 58: cos(pi / 2) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cos(stimela::math::pi / 2.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: cos(pi / 2) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: cos(pi / 2) returns 0.0\033[0m\n");
        }
    }

    /* Test 59: cos(pi) returns -1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cos(stimela::math::pi) - (-1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: cos(pi) returns -1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: cos(pi) returns -1.0\033[0m\n");
        }
    }

    /* Test 60: cos(2 * pi) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cos(2.0 * stimela::math::pi) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: cos(2 * pi) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: cos(2 * pi) returns 1.0\033[0m\n");
        }
    }

    /* Test 61: cosh(0.0) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cosh(0.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: cosh(0.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: cosh(0.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 62: cosh(1.0) matches standard C cosh(1.0) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cosh(1.0) - ::cosh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: cosh(1.0) matches standard C cosh(1.0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: cosh(1.0) matches standard C cosh(1.0)\033[0m\n");
        }
    }

    /* Test 63: cosh(-1.0) is even (equals cosh(1.0)) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::cosh(-1.0) - stimela::math::cosh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: cosh(-1.0) is even (equals cosh(1.0))\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: cosh(-1.0) is even (equals cosh(1.0))\033[0m\n");
        }
    }

    /* Test 64: exp(0.0) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::exp(0.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: exp(0.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: exp(0.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 65: exp(1.0) returns e */
    {
        report.total++;
        bool ok = (fabs(stimela::math::exp(1.0) - stimela::math::e) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: exp(1.0) returns e\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: exp(1.0) returns e\033[0m\n");
        }
    }

    /* Test 66: exp(-1.0) returns 1 / e */
    {
        report.total++;
        bool ok = (fabs(stimela::math::exp(-1.0) - (1.0 / stimela::math::e)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: exp(-1.0) returns 1 / e\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: exp(-1.0) returns 1 / e\033[0m\n");
        }
    }

    /* Test 67: expm1(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::expm1(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: expm1(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: expm1(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 68: expm1(1.0) returns e - 1 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::expm1(1.0) - (stimela::math::e - 1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: expm1(1.0) returns e - 1\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: expm1(1.0) returns e - 1\033[0m\n");
        }
    }

    /* Test 69: expm1() preserves accuracy for small inputs */
    {
        report.total++;
        double x = 1e-10;
        bool ok = (fabs(stimela::math::expm1(x) - ::expm1(x)) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: expm1() preserves accuracy for small inputs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: expm1() preserves accuracy for small inputs\033[0m\n");
        }
    }

    /* Test 70: floor() rounds positive fraction downward */
    {
        report.total++;
        bool ok = (stimela::math::floor(2.9) == 2.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: floor() rounds positive fraction downward\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: floor() rounds positive fraction downward\033[0m\n");
        }
    }

    /* Test 71: floor() rounds negative fraction away from zero */
    {
        report.total++;
        bool ok = (stimela::math::floor(-2.1) == -3.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: floor() rounds negative fraction away from zero\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: floor() rounds negative fraction away from zero\033[0m\n");
        }
    }

    /* Test 72: floor() leaves exact integer unchanged */
    {
        report.total++;
        bool ok = (stimela::math::floor(5.0) == 5.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: floor() leaves exact integer unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: floor() leaves exact integer unchanged\033[0m\n");
        }
    }

    /* Test 73: floor(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::floor(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: floor(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: floor(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 74: f16round() preserves exact half-precision value */
    {
        report.total++;
        bool ok = (stimela::math::f16round(1.5) == 1.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: f16round() preserves exact half-precision value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: f16round() preserves exact half-precision value\033[0m\n");
        }
    }

    /* Test 75: f16round() rounds 1.337 to nearest IEEE 754 binary16 value */
    {
        report.total++;
        bool ok = (stimela::math::f16round(1.337) == 1.3369140625);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: f16round() rounds 1.337 to nearest IEEE 754 binary16 value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: f16round() rounds 1.337 to nearest IEEE 754 binary16 value\033[0m\n");
        }
    }

    /* Test 76: f16round(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::f16round(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: f16round(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: f16round(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 77: f16round() overflows values above 65504 to +INFINITY */
    {
        report.total++;
        double res = stimela::math::f16round(65520.0);
        bool ok = isinf(res) && (res > 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: f16round() overflows values above 65504 to +INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: f16round() overflows values above 65504 to +INFINITY\033[0m\n");
        }
    }

    /* Test 78: f16round() underflows tiny positive values to 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::f16round(1e-10) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: f16round() underflows tiny positive values to 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: f16round() underflows tiny positive values to 0.0\033[0m\n");
        }
    }

    /* Test 79: f16round(NAN) returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::f16round(NAN));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: f16round(NAN) returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: f16round(NAN) returns NaN\033[0m\n");
        }
    }

    /* Test 80: fround() preserves exact single-precision value */
    {
        report.total++;
        bool ok = (stimela::math::fround(1.5) == 1.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: fround() preserves exact single-precision value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: fround() preserves exact single-precision value\033[0m\n");
        }
    }

    /* Test 81: fround() rounds double to nearest IEEE 754 float32 */
    {
        report.total++;
        double expected = static_cast<double>(static_cast<float>(1.337));
        bool ok = (stimela::math::fround(1.337) == expected);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: fround() rounds double to nearest IEEE 754 float32\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: fround() rounds double to nearest IEEE 754 float32\033[0m\n");
        }
    }

    /* Test 82: fround(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::fround(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: fround(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: fround(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 83: fround(INFINITY) returns +INFINITY */
    {
        report.total++;
        double res = stimela::math::fround(INFINITY);
        bool ok = isinf(res) && (res > 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: fround(INFINITY) returns +INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: fround(INFINITY) returns +INFINITY\033[0m\n");
        }
    }

    /* Test 84: fround(NAN) returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::fround(NAN));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: fround(NAN) returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: fround(NAN) returns NaN\033[0m\n");
        }
    }

    /* Test 85: hypot() with two arguments (3, 4) returns 5.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::hypot(3.0, 4.0) - 5.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: hypot() with two arguments (3, 4) returns 5.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: hypot() with two arguments (3, 4) returns 5.0\033[0m\n");
        }
    }

    /* Test 86: hypot() with three arguments (3, 4, 12) returns 13.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::hypot(3.0, 4.0, 12.0) - 13.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: hypot() with three arguments (3, 4, 12) returns 13.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: hypot() with three arguments (3, 4, 12) returns 13.0\033[0m\n");
        }
    }

    /* Test 87: hypot() with single negative argument returns its absolute value */
    {
        report.total++;
        bool ok = (fabs(stimela::math::hypot(-5.0) - 5.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: hypot() with single negative argument returns its absolute value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: hypot() with single negative argument returns its absolute value\033[0m\n");
        }
    }

    /* Test 88: hypot() with all zeros returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::hypot(0.0, 0.0, 0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: hypot() with all zeros returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: hypot() with all zeros returns 0.0\033[0m\n");
        }
    }

    /* Test 89: hypot() with INFINITY returns +INFINITY */
    {
        report.total++;
        double res = stimela::math::hypot(3.0, INFINITY);
        bool ok = isinf(res) && (res > 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: hypot() with INFINITY returns +INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: hypot() with INFINITY returns +INFINITY\033[0m\n");
        }
    }

    /* Test 90: imul() multiplies two positive integers */
    {
        report.total++;
        bool ok = (stimela::math::imul(3, 4) == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: imul() multiplies two positive integers\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: imul() multiplies two positive integers\033[0m\n");
        }
    }

    /* Test 91: imul() multiplies negative and positive integer */
    {
        report.total++;
        bool ok = (stimela::math::imul(-5, 12) == -60);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: imul() multiplies negative and positive integer\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: imul() multiplies negative and positive integer\033[0m\n");
        }
    }

    /* Test 92: imul() wraps 32-bit unsigned 0xFFFFFFFF * 5 to -5 */
    {
        report.total++;
        bool ok = (stimela::math::imul(0xFFFFFFFF, 5) == -5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: imul() wraps 32-bit unsigned 0xFFFFFFFF * 5 to -5\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: imul() wraps 32-bit unsigned 0xFFFFFFFF * 5 to -5\033[0m\n");
        }
    }

    /* Test 93: imul() wraps 32-bit unsigned 0xFFFFFFFE * 5 to -10 */
    {
        report.total++;
        bool ok = (stimela::math::imul(0xFFFFFFFE, 5) == -10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: imul() wraps 32-bit unsigned 0xFFFFFFFE * 5 to -10\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: imul() wraps 32-bit unsigned 0xFFFFFFFE * 5 to -10\033[0m\n");
        }
    }

    /* Test 94: imul() with zero returns 0 */
    {
        report.total++;
        bool ok = (stimela::math::imul(0, 99999) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: imul() with zero returns 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: imul() with zero returns 0\033[0m\n");
        }
    }

    /* Test 95: log(1.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log(1.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: log(1.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: log(1.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 96: log(e) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log(stimela::math::e) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: log(e) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: log(e) returns 1.0\033[0m\n");
        }
    }

    /* Test 97: log(0.0) returns -INFINITY */
    {
        report.total++;
        double res = stimela::math::log(0.0);
        bool ok = isinf(res) && (res < 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: log(0.0) returns -INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: log(0.0) returns -INFINITY\033[0m\n");
        }
    }

    /* Test 98: log() with negative input returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::log(-1.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: log() with negative input returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: log() with negative input returns NaN\033[0m\n");
        }
    }

    /* Test 99: log10(1.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log10(1.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: log10(1.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: log10(1.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 100: log10(10.0) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log10(10.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: log10(10.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: log10(10.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 101: log10(1000.0) returns 3.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log10(1000.0) - 3.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 101: log10(1000.0) returns 3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 101: log10(1000.0) returns 3.0\033[0m\n");
        }
    }

    /* Test 102: log10(0.0) returns -INFINITY */
    {
        report.total++;
        double res = stimela::math::log10(0.0);
        bool ok = isinf(res) && (res < 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 102: log10(0.0) returns -INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 102: log10(0.0) returns -INFINITY\033[0m\n");
        }
    }

    /* Test 103: log10() with negative input returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::log10(-10.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: log10() with negative input returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: log10() with negative input returns NaN\033[0m\n");
        }
    }

    /* Test 104: log1p(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::log1p(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: log1p(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: log1p(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 105: log1p(e - 1) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log1p(stimela::math::e - 1.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: log1p(e - 1) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: log1p(e - 1) returns 1.0\033[0m\n");
        }
    }

    /* Test 106: log1p() preserves accuracy for small inputs */
    {
        report.total++;
        double x = 1e-10;
        bool ok = (fabs(stimela::math::log1p(x) - ::log1p(x)) < 1e-15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: log1p() preserves accuracy for small inputs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: log1p() preserves accuracy for small inputs\033[0m\n");
        }
    }

    /* Test 107: log1p(-1.0) returns -INFINITY */
    {
        report.total++;
        double res = stimela::math::log1p(-1.0);
        bool ok = isinf(res) && (res < 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: log1p(-1.0) returns -INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: log1p(-1.0) returns -INFINITY\033[0m\n");
        }
    }

    /* Test 108: log1p() with value < -1.0 returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::log1p(-2.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: log1p() with value < -1.0 returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: log1p() with value < -1.0 returns NaN\033[0m\n");
        }
    }

    /* Test 109: log2(1.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log2(1.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: log2(1.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: log2(1.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 110: log2(2.0) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log2(2.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: log2(2.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: log2(2.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 111: log2(1024.0) returns 10.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::log2(1024.0) - 10.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: log2(1024.0) returns 10.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: log2(1024.0) returns 10.0\033[0m\n");
        }
    }

    /* Test 112: log2(0.0) returns -INFINITY */
    {
        report.total++;
        double res = stimela::math::log2(0.0);
        bool ok = isinf(res) && (res < 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 112: log2(0.0) returns -INFINITY\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 112: log2(0.0) returns -INFINITY\033[0m\n");
        }
    }

    /* Test 113: log2() with negative input returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::log2(-4.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 113: log2() with negative input returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 113: log2() with negative input returns NaN\033[0m\n");
        }
    }

    /* Test 114: max() with multiple positive values */
    {
        report.total++;
        bool ok = (stimela::math::max(1.0, 5.5, 3.2, 4.9) == 5.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 114: max() with multiple positive values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 114: max() with multiple positive values\033[0m\n");
        }
    }

    /* Test 115: max() with multiple negative values */
    {
        report.total++;
        bool ok = (stimela::math::max(-10.0, -3.5, -20.0, -4.0) == -3.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 115: max() with multiple negative values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 115: max() with multiple negative values\033[0m\n");
        }
    }

    /* Test 116: max() with mixed positive and negative values */
    {
        report.total++;
        bool ok = (stimela::math::max(-5.0, 0.0, 2.5, -1.0) == 2.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 116: max() with mixed positive and negative values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 116: max() with mixed positive and negative values\033[0m\n");
        }
    }

    /* Test 117: max() with single argument */
    {
        report.total++;
        bool ok = (stimela::math::max(42.0) == 42.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 117: max() with single argument\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 117: max() with single argument\033[0m\n");
        }
    }

    /* Test 118: max() with NaN returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::max(1.0, NAN, 3.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 118: max() with NaN returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 118: max() with NaN returns NaN\033[0m\n");
        }
    }

    /* Test 119: min() with multiple positive values */
    {
        report.total++;
        bool ok = (stimela::math::min(5.0, 1.5, 3.2, 4.9) == 1.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 119: min() with multiple positive values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 119: min() with multiple positive values\033[0m\n");
        }
    }

    /* Test 120: min() with multiple negative values */
    {
        report.total++;
        bool ok = (stimela::math::min(-10.0, -3.5, -20.0, -4.0) == -20.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 120: min() with multiple negative values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 120: min() with multiple negative values\033[0m\n");
        }
    }

    /* Test 121: min() with mixed positive and negative values */
    {
        report.total++;
        bool ok = (stimela::math::min(5.0, 0.0, -2.5, 1.0) == -2.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 121: min() with mixed positive and negative values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 121: min() with mixed positive and negative values\033[0m\n");
        }
    }

    /* Test 122: min() with single argument */
    {
        report.total++;
        bool ok = (stimela::math::min(-7.0) == -7.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 122: min() with single argument\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 122: min() with single argument\033[0m\n");
        }
    }

    /* Test 123: min() with NaN returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::min(1.0, NAN, 3.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 123: min() with NaN returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 123: min() with NaN returns NaN\033[0m\n");
        }
    }

    /* Test 124: pow(2.0, 3.0) returns 8.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::pow(2.0, 3.0) - 8.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 124: pow(2.0, 3.0) returns 8.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 124: pow(2.0, 3.0) returns 8.0\033[0m\n");
        }
    }

    /* Test 125: pow(5.0, 0.0) returns 1.0 */
    {
        report.total++;
        bool ok = (stimela::math::pow(5.0, 0.0) == 1.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 125: pow(5.0, 0.0) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 125: pow(5.0, 0.0) returns 1.0\033[0m\n");
        }
    }

    /* Test 126: pow(2.0, -2.0) returns 0.25 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::pow(2.0, -2.0) - 0.25) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 126: pow(2.0, -2.0) returns 0.25\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 126: pow(2.0, -2.0) returns 0.25\033[0m\n");
        }
    }

    /* Test 127: pow(9.0, 0.5) returns 3.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::pow(9.0, 0.5) - 3.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 127: pow(9.0, 0.5) returns 3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 127: pow(9.0, 0.5) returns 3.0\033[0m\n");
        }
    }

    /* Test 128: pow(-2.0, 3.0) returns -8.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::pow(-2.0, 3.0) - (-8.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 128: pow(-2.0, 3.0) returns -8.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 128: pow(-2.0, 3.0) returns -8.0\033[0m\n");
        }
    }

    /* Test 129: pow(-2.0, 0.5) returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::pow(-2.0, 0.5));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 129: pow(-2.0, 0.5) returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 129: pow(-2.0, 0.5) returns NaN\033[0m\n");
        }
    }

    /* Test 130: random() returns value in range [0.0, 1.0) */
    {
        report.total++;
        double r = stimela::math::random();
        bool ok = (r >= 0.0) && (r < 1.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 130: random() returns value in range [0.0, 1.0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 130: random() returns value in range [0.0, 1.0)\033[0m\n");
        }
    }

    /* Test 131: random() stays within [0.0, 1.0) across 1000 iterations */
    {
        report.total++;
        bool ok = true;
        for (size_t i = 0; i < 1000; i++) {
            double r = stimela::math::random();
            if (!(r >= 0.0 && r < 1.0)) {
                ok = false;
                break;
            }
        }
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 131: random() stays within [0.0, 1.0) across 1000 iterations\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 131: random() stays within [0.0, 1.0) across 1000 iterations\033[0m\n");
        }
    }

    /* Test 132: random() produces non-constant output across calls */
    {
        report.total++;
        double first = stimela::math::random();
        bool ok = false;
        for (size_t i = 0; i < 20; i++) {
            if (stimela::math::random() != first) {
                ok = true;
                break;
            }
        }
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 132: random() produces non-constant output across calls\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 132: random() produces non-constant output across calls\033[0m\n");
        }
    }

    /* Test 133: round() rounds 2.4 down to 2.0 */
    {
        report.total++;
        bool ok = (stimela::math::round(2.4) == 2.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 133: round() rounds 2.4 down to 2.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 133: round() rounds 2.4 down to 2.0\033[0m\n");
        }
    }

    /* Test 134: round() rounds 2.6 up to 3.0 */
    {
        report.total++;
        bool ok = (stimela::math::round(2.6) == 3.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 134: round() rounds 2.6 up to 3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 134: round() rounds 2.6 up to 3.0\033[0m\n");
        }
    }

    /* Test 135: round() rounds 2.5 up to 3.0 */
    {
        report.total++;
        bool ok = (stimela::math::round(2.5) == 3.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 135: round() rounds 2.5 up to 3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 135: round() rounds 2.5 up to 3.0\033[0m\n");
        }
    }

    /* Test 136: round() rounds -2.4 toward zero to -2.0 */
    {
        report.total++;
        bool ok = (stimela::math::round(-2.4) == -2.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 136: round() rounds -2.4 toward zero to -2.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 136: round() rounds -2.4 toward zero to -2.0\033[0m\n");
        }
    }

    /* Test 137: round() rounds -2.6 away from zero to -3.0 */
    {
        report.total++;
        bool ok = (stimela::math::round(-2.6) == -3.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 137: round() rounds -2.6 away from zero to -3.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 137: round() rounds -2.6 away from zero to -3.0\033[0m\n");
        }
    }

    /* Test 138: round() leaves exact integer unchanged */
    {
        report.total++;
        bool ok = (stimela::math::round(4.0) == 4.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 138: round() leaves exact integer unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 138: round() leaves exact integer unchanged\033[0m\n");
        }
    }

    /* Test 139: sign() returns 1.0 for positive number */
    {
        report.total++;
        bool ok = (stimela::math::sign(42.5) == 1.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 139: sign() returns 1.0 for positive number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 139: sign() returns 1.0 for positive number\033[0m\n");
        }
    }

    /* Test 140: sign() returns -1.0 for negative number */
    {
        report.total++;
        bool ok = (stimela::math::sign(-42.5) == -1.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 140: sign() returns -1.0 for negative number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 140: sign() returns -1.0 for negative number\033[0m\n");
        }
    }

    /* Test 141: sign(+0.0) returns +0.0 */
    {
        report.total++;
        double res = stimela::math::sign(0.0);
        bool ok = (res == 0.0) && !signbit(res);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 141: sign(+0.0) returns +0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 141: sign(+0.0) returns +0.0\033[0m\n");
        }
    }

    /* Test 142: sign(-0.0) returns -0.0 */
    {
        report.total++;
        double res = stimela::math::sign(-0.0);
        bool ok = (res == 0.0) && signbit(res);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 142: sign(-0.0) returns -0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 142: sign(-0.0) returns -0.0\033[0m\n");
        }
    }

    /* Test 143: sign(NAN) returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::sign(NAN));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 143: sign(NAN) returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 143: sign(NAN) returns NaN\033[0m\n");
        }
    }

    /* Test 144: sin(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sin(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 144: sin(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 144: sin(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 145: sin(pi / 2) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sin(stimela::math::pi / 2.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 145: sin(pi / 2) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 145: sin(pi / 2) returns 1.0\033[0m\n");
        }
    }

    /* Test 146: sin(pi) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sin(stimela::math::pi) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 146: sin(pi) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 146: sin(pi) returns 0.0\033[0m\n");
        }
    }

    /* Test 147: sin(-pi / 2) returns -1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sin(-stimela::math::pi / 2.0) - (-1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 147: sin(-pi / 2) returns -1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 147: sin(-pi / 2) returns -1.0\033[0m\n");
        }
    }

    /* Test 148: sinh(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sinh(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 148: sinh(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 148: sinh(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 149: sinh(1.0) matches standard C sinh(1.0) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sinh(1.0) - ::sinh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 149: sinh(1.0) matches standard C sinh(1.0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 149: sinh(1.0) matches standard C sinh(1.0)\033[0m\n");
        }
    }

    /* Test 150: sinh(-1.0) is odd (-sinh(1.0)) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sinh(-1.0) + stimela::math::sinh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 150: sinh(-1.0) is odd (-sinh(1.0))\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 150: sinh(-1.0) is odd (-sinh(1.0))\033[0m\n");
        }
    }

    /* Test 151: sqrt(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::sqrt(0.0) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 151: sqrt(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 151: sqrt(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 152: sqrt(16.0) returns 4.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sqrt(16.0) - 4.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 152: sqrt(16.0) returns 4.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 152: sqrt(16.0) returns 4.0\033[0m\n");
        }
    }

    /* Test 153: sqrt(2.0) matches constant sqrt2 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::sqrt(2.0) - stimela::math::sqrt2) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 153: sqrt(2.0) matches constant sqrt2\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 153: sqrt(2.0) matches constant sqrt2\033[0m\n");
        }
    }

    /* Test 154: sqrt() with negative input returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::sqrt(-1.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 154: sqrt() with negative input returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 154: sqrt() with negative input returns NaN\033[0m\n");
        }
    }

    /* Test 155: sumPrecise() sums basic positive numbers */
    {
        report.total++;
        bool ok = (stimela::math::sumPrecise(1.0, 2.0, 3.0, 4.0) == 10.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 155: sumPrecise() sums basic positive numbers\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 155: sumPrecise() sums basic positive numbers\033[0m\n");
        }
    }

    /* Test 156: sumPrecise() avoids catastrophic cancellation (1e20 + 0.1 - 1e20 == 0.1) */
    {
        report.total++;
        bool ok = (stimela::math::sumPrecise(1e20, 0.1, -1e20) == 0.1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 156: sumPrecise() avoids catastrophic cancellation (1e20 + 0.1 - 1e20 == 0.1)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 156: sumPrecise() avoids catastrophic cancellation (1e20 + 0.1 - 1e20 == 0.1)\033[0m\n");
        }
    }

    /* Test 157: sumPrecise() with single argument returns that value */
    {
        report.total++;
        bool ok = (stimela::math::sumPrecise(3.5) == 3.5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 157: sumPrecise() with single argument returns that value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 157: sumPrecise() with single argument returns that value\033[0m\n");
        }
    }

    /* Test 158: sumPrecise() with NaN returns NaN */
    {
        report.total++;
        bool ok = isnan(stimela::math::sumPrecise(1.0, NAN, 2.0));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 158: sumPrecise() with NaN returns NaN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 158: sumPrecise() with NaN returns NaN\033[0m\n");
        }
    }

    /* Test 159: tan(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tan(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 159: tan(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 159: tan(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 160: tan(pi / 4) returns 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tan(stimela::math::pi / 4.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 160: tan(pi / 4) returns 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 160: tan(pi / 4) returns 1.0\033[0m\n");
        }
    }

    /* Test 161: tan(-pi / 4) returns -1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tan(-stimela::math::pi / 4.0) - (-1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 161: tan(-pi / 4) returns -1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 161: tan(-pi / 4) returns -1.0\033[0m\n");
        }
    }

    /* Test 162: tan(pi) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tan(stimela::math::pi) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 162: tan(pi) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 162: tan(pi) returns 0.0\033[0m\n");
        }
    }

    /* Test 163: tanh(0.0) returns 0.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tanh(0.0) - 0.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 163: tanh(0.0) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 163: tanh(0.0) returns 0.0\033[0m\n");
        }
    }

    /* Test 164: tanh(1.0) matches standard C tanh(1.0) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tanh(1.0) - ::tanh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 164: tanh(1.0) matches standard C tanh(1.0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 164: tanh(1.0) matches standard C tanh(1.0)\033[0m\n");
        }
    }

    /* Test 165: tanh(-1.0) is odd (-tanh(1.0)) */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tanh(-1.0) + stimela::math::tanh(1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 165: tanh(-1.0) is odd (-tanh(1.0))\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 165: tanh(-1.0) is odd (-tanh(1.0))\033[0m\n");
        }
    }

    /* Test 166: tanh(100.0) approaches 1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tanh(100.0) - 1.0) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 166: tanh(100.0) approaches 1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 166: tanh(100.0) approaches 1.0\033[0m\n");
        }
    }

    /* Test 167: tanh(-100.0) approaches -1.0 */
    {
        report.total++;
        bool ok = (fabs(stimela::math::tanh(-100.0) - (-1.0)) < 1e-12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 167: tanh(-100.0) approaches -1.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 167: tanh(-100.0) approaches -1.0\033[0m\n");
        }
    }

    /* Test 168: trunc() removes fractional part of positive number */
    {
        report.total++;
        bool ok = (stimela::math::trunc(4.9) == 4.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 168: trunc() removes fractional part of positive number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 168: trunc() removes fractional part of positive number\033[0m\n");
        }
    }

    /* Test 169: trunc() removes fractional part of negative number */
    {
        report.total++;
        bool ok = (stimela::math::trunc(-4.9) == -4.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 169: trunc() removes fractional part of negative number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 169: trunc() removes fractional part of negative number\033[0m\n");
        }
    }

    /* Test 170: trunc(0.7) returns 0.0 */
    {
        report.total++;
        bool ok = (stimela::math::trunc(0.7) == 0.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 170: trunc(0.7) returns 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 170: trunc(0.7) returns 0.0\033[0m\n");
        }
    }

    /* Test 171: trunc(-0.7) returns -0.0 */
    {
        report.total++;
        double res = stimela::math::trunc(-0.7);
        bool ok = (res == 0.0) && signbit(res);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 171: trunc(-0.7) returns -0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 171: trunc(-0.7) returns -0.0\033[0m\n");
        }
    }

    /* Test 172: trunc() leaves exact integer unchanged */
    {
        report.total++;
        bool ok = (stimela::math::trunc(7.0) == 7.0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 172: trunc() leaves exact integer unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 172: trunc() leaves exact integer unchanged\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}