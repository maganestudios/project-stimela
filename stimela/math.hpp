#ifndef _stimela_math_hpp_
#define _stimela_math_hpp_

#include <stimela/standard.hpp>
#include <math.h>

namespace stimela {
    struct math {

        static constexpr double pi = 3.141592653589793;

        static constexpr double e = 2.718281828459045;

        static constexpr double sqrt2 = 1.414213562373095;

        static constexpr double sqrt3 = 1.732050807568877;

        static constexpr double ln2 = 0.693147180559945;

        static constexpr double ln10 = 2.302585092994046;

        static constexpr double phi = 1.618033988749895;

        static constexpr double egamma = 0.577215664901533;

        static double abs(const double value) {
            return ::fabs(value);
        }

        static double acos(const double value) {
            if (value != value || value < -1.0 || value > 1.0) {
                return NAN;
            }
            return ::acos(value);
        }

        static double acosh(const double value) {
            if (value != value || value < 1.0) {
                return NAN;
            }
            return ::acosh(value);
        }

        static double asin(const double value) {
            if (value != value || value < -1.0 || value > 1.0) {
                return NAN;
            }
            return ::asin(value);
        }

        static double asinh(const double value) {
            return ::asinh(value);
        }

        static double atan(const double value) {
            return ::atan(value);
        }

        static double atan2(const double y, const double x) {
            return ::atan2(y, x);
        }

        static double atanh(const double value) {
            if (value != value || value < -1.0 || value > 1.0) {
                return NAN;
            }
            return ::atanh(value);
        }

        static double cbrt(const double value) {
            return ::cbrt(value);
        }

        static double ceil(const double value) {
            return ::ceil(value);
        }

        static intmax_t clz32(const intmax_t value) {
            uint32_t x = static_cast<uint32_t>(value);
            if (x == 0u) {
                return 32;
            }
            intmax_t n = 0;
            if ((x & 0xFFFF0000u) == 0u) { n += 16; x <<= 16; }
            if ((x & 0xFF000000u) == 0u) { n += 8;  x <<= 8;  }
            if ((x & 0xF0000000u) == 0u) { n += 4;  x <<= 4;  }
            if ((x & 0xC0000000u) == 0u) { n += 2;  x <<= 2;  }
            if ((x & 0x80000000u) == 0u) { n += 1; }
            return n;
        }

        static double cos(const double value) {
            return ::cos(value);
        }

        static double cosh(const double value) {
            return ::cosh(value);
        }

        static double exp(const double value) {
            return ::exp(value);
        }

        static double expm1(const double value) {
            return ::expm1(value);
        }

        static double floor(const double value) {
            return ::floor(value);
        }

        static double f16round(const double value) {
            if (value != value || (value - value) != 0.0 || value == 0.0) {
                return value;
            }
            double ax = ::fabs(value);
            if (ax >= 65520.0) {
                return ::copysign(INFINITY, value);
            }
            double min_normal = ::ldexp(1.0, -14);
            double res = 0.0;
            if (ax < min_normal) {
                double scaled = ::ldexp(ax, 24);
                double fl = ::floor(scaled);
                double diff = scaled - fl;
                if (diff > 0.5 || (diff == 0.5 && (static_cast<uint64_t>(fl) & 1ULL) != 0ULL)) {
                    fl += 1.0;
                }
                res = ::ldexp(fl, -24);
            } else {
                int exp = 0;
                double frac = ::frexp(ax, &exp);
                double scaled = ::ldexp(frac, 11);
                double fl = ::floor(scaled);
                double diff = scaled - fl;
                if (diff > 0.5 || (diff == 0.5 && (static_cast<uint64_t>(fl) & 1ULL) != 0ULL)) {
                    fl += 1.0;
                }
                res = ::ldexp(fl, exp - 11);
            }
            return ::copysign(res, value);
        }

        static double fround(const double value) {
            return static_cast<double>(static_cast<float>(value));
        }

        template <typename... Args>
        static double hypot(const Args&... value) {
            const size_t count = sizeof...(Args);
            if (count == 0) {
                return 0.0;
            }
            double vals[count + 1] = { static_cast<double>(value)... };
            double max_abs = 0.0;
            bool has_inf = false;
            bool has_nan = false;

            for (size_t i = 0; i < count; ++i) {
                double v = vals[i];
                if (v != v) {
                    has_nan = true;
                } else if ((v - v) != 0.0) {
                    has_inf = true;
                } else {
                    double av = ::fabs(v);
                    if (av > max_abs) {
                        max_abs = av;
                    }
                }
            }

            if (has_inf) {
                return INFINITY;
            }
            if (has_nan) {
                return NAN;
            }
            if (max_abs == 0.0) {
                return 0.0;
            }

            double sum = 0.0;
            double comp = 0.0;
            for (size_t i = 0; i < count; ++i) {
                double r = vals[i] / max_abs;
                double sq = r * r;
                double t = sum + sq;
                if (::fabs(sum) >= ::fabs(sq)) {
                    comp += (sum - t) + sq;
                } else {
                    comp += (sq - t) + sum;
                }
                sum = t;
            }
            return max_abs * ::sqrt(sum + comp);
        }

        static intmax_t imul(const intmax_t a, const intmax_t b) {
            uint32_t ua = static_cast<uint32_t>(a);
            uint32_t ub = static_cast<uint32_t>(b);
            uint32_t prod = ua * ub;
            int32_t res = (prod <= 0x7FFFFFFFu)
                ? static_cast<int32_t>(prod)
                : -static_cast<int32_t>(0u - prod - 1u) - 1;
            return static_cast<intmax_t>(res);
        }

        static double log(const double value) {
            if (value != value || value < 0.0) {
                return NAN;
            }
            return ::log(value);
        }

        static double log10(const double value) {
            if (value != value || value < 0.0) {
                return NAN;
            }
            return ::log10(value);
        }

        static double log1p(const double value) {
            if (value != value || value < -1.0) {
                return NAN;
            }
            return ::log1p(value);
        }

        static double log2(const double value) {
            if (value != value || value < 0.0) {
                return NAN;
            }
            return ::log2(value);
        }

        template <typename... Args>
        static double max(const Args&... value) {
            const size_t count = sizeof...(Args);
            if (count == 0) {
                return -INFINITY;
            }
            double vals[count + 1] = { static_cast<double>(value)... };
            double result = vals[0];
            if (result != result) {
                return NAN;
            }
            for (size_t i = 1; i < count; ++i) {
                double v = vals[i];
                if (v != v) {
                    return NAN;
                }
                if (v > result || (v == 0.0 && result == 0.0 && ::copysign(1.0, v) > ::copysign(1.0, result))) {
                    result = v;
                }
            }
            return result;
        }

        template <typename... Args>
        static double min(const Args&... value) {
            const size_t count = sizeof...(Args);
            if (count == 0) {
                return INFINITY;
            }
            double vals[count + 1] = { static_cast<double>(value)... };
            double result = vals[0];
            if (result != result) {
                return NAN;
            }
            for (size_t i = 1; i < count; ++i) {
                double v = vals[i];
                if (v != v) {
                    return NAN;
                }
                if (v < result || (v == 0.0 && result == 0.0 && ::copysign(1.0, v) < ::copysign(1.0, result))) {
                    result = v;
                }
            }
            return result;
        }

        static double pow(const double base, const double exponent) {
            if (exponent != exponent) {
                return NAN;
            }
            if (exponent == 0.0) {
                return 1.0;
            }
            if (base != base) {
                return NAN;
            }
            if (::fabs(base) == 1.0 && (exponent - exponent) != 0.0) {
                return NAN;
            }
            return ::pow(base, exponent);
        }

        static double random() {
            static uint64_t state = 0ULL;
            static bool seeded = false;
            if (!seeded) {
                size_t entropy = reinterpret_cast<size_t>(&seeded) ^ (reinterpret_cast<size_t>(&state) * 0x9E3779B97F4A7C15ULL);
                state = 0xD1B54A32D192ED03ULL ^ static_cast<uint64_t>(entropy);
                seeded = true;
            }
            state += 0x9E3779B97F4A7C15ULL;
            uint64_t z = state;
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
            z = z ^ (z >> 31);
            return static_cast<double>(z >> 11) * (1.0 / 9007199254740992.0);
        }

        static double round(const double value) {
            if (value != value || (value - value) != 0.0 || value == 0.0) {
                return value;
            }
            if (::fabs(value) >= 4503599627370496.0) {
                return value;
            }
            double fl = ::floor(value);
            double diff = value - fl;
            double res = (diff >= 0.5) ? (fl + 1.0) : fl;
            if (res == 0.0) {
                return ::copysign(0.0, value);
            }
            return res;
        }

        static double sign(const double value) {
            if (value != value || value == 0.0) {
                return value;
            }
            return value > 0.0 ? 1.0 : -1.0;
        }

        static double sin(const double value) {
            return ::sin(value);
        }

        static double sinh(const double value) {
            return ::sinh(value);
        }

        static double sqrt(const double value) {
            if (value != value || value < 0.0) {
                return NAN;
            }
            return ::sqrt(value);
        }

        template <typename... Args>
        static double sumPrecise(const Args&... value) {
            const size_t count = sizeof...(Args);
            if (count == 0) {
                return -0.0;
            }
            double vals[count + 1] = { static_cast<double>(value)... };
            double partials[count + 2];
            size_t pcount = 0;

            bool has_pos_inf = false;
            bool has_neg_inf = false;
            bool has_nan = false;
            bool all_neg_zero = true;
            int64_t overflow_count = 0;
            const double two_1023 = ::ldexp(1.0, 1023);
            const double dbl_max = (2.0 - ::ldexp(1.0, -52)) * two_1023;

            for (size_t i = 0; i < count; ++i) {
                double x = vals[i];
                if (x != x) {
                    has_nan = true;
                    continue;
                }
                if ((x - x) != 0.0) {
                    if (x > 0.0) {
                        has_pos_inf = true;
                    } else {
                        has_neg_inf = true;
                    }
                    continue;
                }
                if (x == 0.0) {
                    if (::copysign(1.0, x) > 0.0) {
                        all_neg_zero = false;
                    }
                    continue;
                }

                all_neg_zero = false;
                size_t idx = 0;
                for (size_t j = 0; j < pcount; ++j) {
                    double y = partials[j];
                    if (::fabs(x) < ::fabs(y)) {
                        double tmp = x;
                        x = y;
                        y = tmp;
                    }
                    double hi = x + y;
                    if ((hi - hi) != 0.0) {
                        if (x > 0.0) {
                            x -= two_1023;
                            ++overflow_count;
                            hi = x + y;
                            if ((hi - hi) != 0.0) {
                                y -= two_1023;
                                ++overflow_count;
                            }
                        } else {
                            x += two_1023;
                            --overflow_count;
                            hi = x + y;
                            if ((hi - hi) != 0.0) {
                                y += two_1023;
                                --overflow_count;
                            }
                        }
                        if (::fabs(x) < ::fabs(y)) {
                            double tmp = x;
                            x = y;
                            y = tmp;
                        }
                        hi = x + y;
                    }
                    double lo = y - (hi - x);
                    if (lo != 0.0) {
                        partials[idx++] = lo;
                    }
                    x = hi;
                }
                if (x != 0.0) {
                    partials[idx++] = x;
                }
                pcount = idx;
            }

            if (has_nan || (has_pos_inf && has_neg_inf)) {
                return NAN;
            }
            if (has_pos_inf) {
                return INFINITY;
            }
            if (has_neg_inf) {
                return -INFINITY;
            }
            if (all_neg_zero) {
                return -0.0;
            }

            while (overflow_count != 0) {
                double step = (overflow_count > 0) ? two_1023 : -two_1023;
                bool opposite_sign = (pcount > 0) && ((step > 0.0 && partials[pcount - 1] < 0.0) || (step < 0.0 && partials[pcount - 1] > 0.0));
                if (!opposite_sign) {
                    if (overflow_count >= 2) {
                        return INFINITY;
                    }
                    if (overflow_count <= -2) {
                        return -INFINITY;
                    }
                    if (pcount == 0) {
                        return step;
                    }
                    double top = partials[pcount - 1];
                    double test_hi = step + top;
                    if ((test_hi - test_hi) != 0.0) {
                        double excess = (step > 0.0)
                            ? ((top - step) + ::ldexp(1.0, 970))
                            : ((step - top) + ::ldexp(1.0, 970));
                        if (excess == 0.0) {
                            if (pcount > 1 && ((step > 0.0 && partials[pcount - 2] < 0.0) || (step < 0.0 && partials[pcount - 2] > 0.0))) {
                                return ::copysign(dbl_max, step);
                            }
                            return ::copysign(INFINITY, step);
                        }
                        if (excess <= ::ldexp(1.0, 970) && pcount > 1) {
                            double lower = (step > 0.0) ? partials[pcount - 2] : -partials[pcount - 2];
                            double rem = excess + lower;
                            if (rem < 0.0) {
                                return ::copysign(dbl_max, step);
                            }
                            if (rem == 0.0 && pcount > 2 && ((step > 0.0 && partials[pcount - 3] < 0.0) || (step < 0.0 && partials[pcount - 3] > 0.0))) {
                                return ::copysign(dbl_max, step);
                            }
                        }
                        return ::copysign(INFINITY, step);
                    }
                }

                double x = step;
                size_t idx = 0;
                for (size_t j = 0; j < pcount; ++j) {
                    double y = partials[j];
                    if (::fabs(x) < ::fabs(y)) {
                        double tmp = x;
                        x = y;
                        y = tmp;
                    }
                    double hi = x + y;
                    double lo = y - (hi - x);
                    if (lo != 0.0) {
                        partials[idx++] = lo;
                    }
                    x = hi;
                }
                if (x != 0.0) {
                    partials[idx++] = x;
                }
                pcount = idx;
                overflow_count += (overflow_count > 0) ? -1 : 1;
            }

            if (pcount == 0) {
                return 0.0;
            }

            size_t n = pcount;
            double hi = partials[--n];
            while (n > 0) {
                double x = hi;
                double y = partials[--n];
                hi = x + y;
                double lo = y - (hi - x);
                if (lo != 0.0) {
                    if (n > 0) {
                        double next = partials[n - 1];
                        if ((lo < 0.0 && next < 0.0) || (lo > 0.0 && next > 0.0)) {
                            double y2 = lo * 2.0;
                            double x2 = hi + y2;
                            if (y2 == x2 - hi) {
                                hi = x2;
                            }
                        }
                    }
                    break;
                }
            }
            return hi;
        }

        static double tan(const double value) {
            return ::tan(value);
        }

        static double tanh(const double value) {
            return ::tanh(value);
        }

        static double trunc(const double value) {
            return ::trunc(value);
        }

    };
};

#endif