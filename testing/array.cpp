#include <stimela/stimela.hpp>
#include <stdio.h>

#define COLOR_GREEN "\033[32m"
#define COLOR_RED   "\033[31m"
#define COLOR_RESET "\033[0m"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    int test_num = 0;
    int passed = 0;
    int failed = 0;
    const size_t npos = (size_t)(-1);

    {
        stimela::array<int> a;
        bool ok = (a.length() == 0 && a.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty array with 0 length and capacity" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty array with 0 length and capacity" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a((size_t)5);
        bool ok = (a.length() == 5 && a.capacity() == 10);
        for (size_t i = 0; i < 5 && ok; ++i) {
            if (a.at(i) != 0) {
                ok = false;
            }
        }
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Length constructor zero-initializes elements and sets capacity to 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Length constructor zero-initializes elements and sets capacity to 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {10, 20, 30, 40};
        bool ok = (a.length() == 4 && a.capacity() == 8 &&
                   a.at(0) == 10 && a.at(1) == 20 && a.at(2) == 30 && a.at(3) == 40);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Initializer list constructor copies elements and sets capacity to 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Initializer list constructor copies elements and sets capacity to 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> orig = {1, 2, 3};
        stimela::array<int> copy(orig);
        copy.length(5);
        bool ok = (orig.length() == 3 && orig.capacity() == 6 &&
                   copy.length() == 5 && copy.capacity() == 10 &&
                   orig.at(0) == 1 && copy.at(0) == 1 && copy.at(4) == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy constructor performs deep copy independent of original" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy constructor performs deep copy independent of original" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> src = {7, 8, 9};
        stimela::array<int> moved((stimela::array<int>&&)(src));
        bool ok = (moved.length() == 3 && moved.capacity() == 6 &&
                   moved.at(0) == 7 && moved.at(2) == 9 &&
                   src.length() == 0 && src.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and resets moved-from array" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and resets moved-from array" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {5, 10, 15};
        bool ok = (a.at(0) == 5 && a.at(2) == 15 && a.at(3) == 0 && a.at(99) == 0 &&
                   a[0] == 5 && a[1] == 10 && a[3] == 0 && a[99] == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: at() and operator[] return elements and default T() when out of bounds" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: at() and operator[] return elements and default T() when out of bounds" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4};
        a.capacity(2);
        bool ok = (a.capacity() == 2 && a.length() == 2 && a.at(0) == 1 && a.at(1) == 2);
        a.capacity(10);
        ok = ok && (a.capacity() == 10 && a.length() == 2 && a.at(0) == 1 && a.at(1) == 2);
        a.capacity(0);
        ok = ok && (a.capacity() == 0 && a.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: capacity(size_t) shrinks, expands, and clears buffer accurately" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: capacity(size_t) shrinks, expands, and clears buffer accurately" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4};
        a.length(2);
        bool ok = (a.length() == 2 && a.capacity() == 4 && a.at(0) == 1 && a.at(1) == 2);
        a.length(5);
        ok = ok && (a.length() == 5 && a.capacity() == 10 &&
                    a.at(0) == 1 && a.at(1) == 2 && a.at(2) == 0 && a.at(4) == 0);
        a.length(0);
        ok = ok && (a.length() == 0 && a.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: length(size_t) resizes array and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: length(size_t) resizes array and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2};
        stimela::array<int> b = {3, 4, 5};
        stimela::array<int> c = a.concat(b);
        bool ok = (c.length() == 5 && c.capacity() == 10 &&
                   c.at(0) == 1 && c.at(2) == 3 && c.at(4) == 5 &&
                   a.length() == 2);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: concat() combines arrays without mutating receiver" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: concat() combines arrays without mutating receiver" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4, 5};
        stimela::array<int> c = a.copyWithin(0, 3, 5);
        stimela::array<int> d = a.copyWithin(2, 4, 2); // start >= end
        bool ok = (c.at(0) == 4 && c.at(1) == 5 && c.at(2) == 3 && c.at(3) == 4 && c.at(4) == 5 &&
                   d == a && a.at(0) == 1);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: copyWithin() copies subrange to target and handles invalid ranges" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: copyWithin() copies subrange to target and handles invalid ranges" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {2, 4, 6, 8};
        stimela::array<int> b = {2, 3, 6, 8};
        const bool (*is_even)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        };
        bool ok = (a.every(is_even) && !b.every(is_even) && !a.every(nullptr));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: every() checks predicate across all elements and rejects nullptr" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: every() checks predicate across all elements and rejects nullptr" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4, 5};
        stimela::array<int> f = a.fill(9, 1, 4);
        bool ok = (f.at(0) == 1 && f.at(1) == 9 && f.at(2) == 9 && f.at(3) == 9 && f.at(4) == 5 &&
                   a.at(1) == 2);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: fill() replaces range [start, end) without mutating original" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: fill() replaces range [start, end) without mutating original" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4, 5, 6};
        const bool (*is_even)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        };
        stimela::array<int> f = a.filter(is_even);
        stimela::array<int> n = a.filter(nullptr);
        bool ok = (f.length() == 3 && f.capacity() == 6 &&
                   f.at(0) == 2 && f.at(1) == 4 && f.at(2) == 6 &&
                   n.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: filter() returns matching elements with capacity 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: filter() returns matching elements with capacity 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {3, 7, 12, 5, 18};
        const bool (*gt_ten)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 10;
        };
        const bool (*gt_hundred)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 100;
        };
        bool ok = (a.find(gt_ten) == 12 && a.findIndex(gt_ten) == 2 &&
                   a.find(gt_hundred) == 0 && a.findIndex(gt_hundred) == npos &&
                   a.find(nullptr) == 0 && a.findIndex(nullptr) == npos);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: find() and findIndex() return first match or default/npos" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: find() and findIndex() return first match or default/npos" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {3, 7, 12, 5, 18};
        const bool (*gt_ten)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 10;
        };
        const bool (*gt_hundred)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 100;
        };
        bool ok = (a.findLast(gt_ten) == 18 && a.findLastIndex(gt_ten) == 4 &&
                   a.findLast(gt_hundred) == 0 && a.findLastIndex(gt_hundred) == npos &&
                   a.findLast(nullptr) == 0 && a.findLastIndex(nullptr) == npos);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: findLast() and findLastIndex() return last match or default/npos" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: findLast() and findLastIndex() return last match or default/npos" COLOR_RESET "\n", test_num);
        }
    }

    {
        static int sum = 0;
        static size_t idx_sum = 0;
        sum = 0;
        idx_sum = 0;
        stimela::array<int> a = {10, 20, 30};
        const void (*acc)(const int&, size_t) = [](const int& el, size_t idx) -> const void {
            sum += el;
            idx_sum += idx;
        };
        a.forEach(acc);
        a.forEach(nullptr);
        bool ok = (sum == 60 && idx_sum == 3);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: forEach() invokes callback with each element and index" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: forEach() invokes callback with each element and index" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 2, 5};
        bool ok = (a.includes(2, 0) && a.includes(2, 3) && !a.includes(2, 4) &&
                   !a.includes(99, 0) && !a.includes(1, 50));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: includes() searches from given position and handles misses" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: includes() searches from given position and handles misses" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 2, 5};
        bool ok = (a.indexOf(2, 0) == 1 && a.indexOf(2, 2) == 3 &&
                   a.indexOf(2, 4) == npos && a.indexOf(99, 0) == npos);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: indexOf() returns first matching index or npos" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: indexOf() returns first matching index or npos" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 2, 5};
        stimela::array<int> r1 = a.lastIndexOf(2, 10);
        stimela::array<int> r2 = a.lastIndexOf(2, 2);
        stimela::array<int> r3 = a.lastIndexOf(99, 10);
        bool ok = (r1.length() == 1 && r1.at(0) == 3 &&
                   r2.length() == 1 && r2.at(0) == 1 &&
                   r3.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: lastIndexOf() returns 1-element array with last index or empty array" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: lastIndexOf() returns 1-element array with last index or empty array" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4};
        const int (*dbl)(const int&, size_t) = [](const int& el, size_t idx) -> const int {
            (void)idx;
            return el * 2;
        };
        stimela::array<int> m = a.map(dbl);
        stimela::array<int> n = a.map(nullptr);
        bool ok = (m.length() == 4 && m.capacity() == 8 &&
                   m.at(0) == 2 && m.at(1) == 4 && m.at(2) == 6 && m.at(3) == 8 &&
                   a.at(0) == 1 && n.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: map() transforms elements into a new array without mutating source" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: map() transforms elements into a new array without mutating source" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4};
        const int (*sum_cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int total = a.reduce<int>(sum_cb, 10);
        int def = a.reduce<int>(nullptr, 10);
        bool ok = (total == 20 && def == 10);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: reduce() folds elements left-to-right from initial value" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: reduce() folds elements left-to-right from initial value" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3};
        const int (*sub_cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc - el;
        };
        // 10 - 3 - 2 - 1 = 4
        stimela::array<int> r = a.reduceRight<int>(sub_cb, 10);
        stimela::array<int> n = a.reduceRight<int>(nullptr, 10);
        bool ok = (r.length() == 1 && r.at(0) == 4 && n.length() == 1 && n.at(0) == 10);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: reduceRight() folds elements right-to-left into 1-element array" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: reduceRight() folds elements right-to-left into 1-element array" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4};
        stimela::array<int> r = a.reverse();
        bool ok = (r.length() == 4 && r.at(0) == 4 && r.at(1) == 3 && r.at(2) == 2 && r.at(3) == 1 &&
                   a.at(0) == 1);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: reverse() returns reversed copy without mutating original" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: reverse() returns reversed copy without mutating original" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {10, 20, 30, 40, 50};
        stimela::array<int> s1 = a.slice(1, 4);
        stimela::array<int> s2 = a.slice(4, 1);
        stimela::array<int> s3 = a.slice(3, 99);
        bool ok = (s1.length() == 3 && s1.at(0) == 20 && s1.at(2) == 40 &&
                   s2.length() == 0 &&
                   s3.length() == 2 && s3.at(0) == 40 && s3.at(1) == 50);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: slice() extracts half-open subrange and handles reversed/clamped bounds" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: slice() extracts half-open subrange and handles reversed/clamped bounds" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 3, 5, 8};
        stimela::array<int> b = {1, 3, 5, 7};
        const bool (*is_even)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        };
        bool ok = (a.some(is_even) && !b.some(is_even) && !a.some(nullptr));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: some() returns true if any element satisfies predicate" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: some() returns true if any element satisfies predicate" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {5, 2, 8, 1, 3};
        const bool (*desc)(const int&, const int&) = [](const int& x, const int& y) -> const bool {
            return x > y;
        };
        stimela::array<int> asc = a.sort(nullptr);
        stimela::array<int> dsc = a.sort(desc);
        bool ok = (asc.at(0) == 1 && asc.at(1) == 2 && asc.at(2) == 3 && asc.at(3) == 5 && asc.at(4) == 8 &&
                   dsc.at(0) == 8 && dsc.at(1) == 5 && dsc.at(2) == 3 && dsc.at(3) == 2 && dsc.at(4) == 1 &&
                   a.at(0) == 5);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: sort() orders ascending by default and supports custom comparator" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: sort() orders ascending by default and supports custom comparator" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3, 4};
        stimela::array<int> s = a.splice(1, 2, 99);
        bool ok = (s.length() == 3 && s.capacity() == 6 &&
                   s.at(0) == 1 && s.at(1) == 99 && s.at(2) == 4 &&
                   a.length() == 4);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: splice() deletes count elements at start and inserts replacement" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: splice() deletes count elements at start and inserts replacement" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {10, 20, 30};
        stimela::array<int> w = a.with(1, 99);
        stimela::array<int> oob = a.with(10, 99);
        bool ok = (w.at(0) == 10 && w.at(1) == 99 && w.at(2) == 30 &&
                   a.at(1) == 20 && oob == a);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: with() returns copy with element replaced at valid index" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: with() returns copy with element replaced at valid index" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2, 3};
        stimela::array<int> b;
        b = a;
        b = b;
        bool ok = (b.length() == 3 && b.capacity() == 6 && b.at(2) == 3);

        stimela::array<int> c;
        c = (stimela::array<int>&&)(a);
        c = (stimela::array<int>&&)(c);
        ok = ok && (c.length() == 3 && c.capacity() == 6 && a.length() == 0 && a.capacity() == 0);

        c = (size_t)4;
        ok = ok && (c.length() == 4 && c.capacity() == 8 && c.at(0) == 0 && c.at(3) == 0);

        c = {7, 8};
        ok = ok && (c.length() == 2 && c.capacity() == 4 && c.at(0) == 7 && c.at(1) == 8);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy, move, size_t, and initializer_list assignment operators" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy, move, size_t, and initializer_list assignment operators" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> a = {1, 2};
        stimela::array<int> b = {3, 4};
        stimela::array<int> sum = a + b;
        stimela::array<int> expected = {1, 2, 3, 4};
        stimela::array<int> diff = {1, 2, 3, 5};
        bool ok = (sum == expected && !(sum != expected) &&
                   sum != diff && !(sum == diff) &&
                   a.length() == 2);

        a += b;
        ok = ok && (a == expected && a.capacity() == 8);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: operator+, operator+=, operator==, and operator!=" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: operator+, operator+=, operator==, and operator!=" COLOR_RESET "\n", test_num);
        }
    }

    printf("\nSummary: %d/%d tests passed", passed, test_num);
    if (failed > 0) {
        printf(" (" COLOR_RED "%d failed" COLOR_RESET ")\n", failed);
        return 1;
    }
    printf(" (" COLOR_GREEN "all green" COLOR_RESET ")\n");
    return 0;
}