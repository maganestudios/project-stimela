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
        stimela::list<int> l;
        bool ok = (l.length() == 0 && l.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty list with 0 length and capacity" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty list with 0 length and capacity" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l((size_t)5);
        bool ok = (l.length() == 5 && l.capacity() == 10);
        for (size_t i = 0; i < 5 && ok; ++i) {
            if (l.at(i) != 0) {
                ok = false;
            }
        }
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Length constructor zero-initializes nodes and sets capacity to 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Length constructor zero-initializes nodes and sets capacity to 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {10, 20, 30, 40};
        bool ok = (l.length() == 4 && l.capacity() == 8 &&
                   l.at(0) == 10 && l.at(1) == 20 && l.at(2) == 30 && l.at(3) == 40);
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
        stimela::list<int> orig = {1, 2, 3};
        stimela::list<int> copy(orig);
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
        stimela::list<int> src = {7, 8, 9};
        stimela::list<int> moved((stimela::list<int>&&)(src));
        bool ok = (moved.length() == 3 && moved.capacity() == 6 &&
                   moved.at(0) == 7 && moved.at(2) == 9 &&
                   src.length() == 0 && src.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and resets moved-from list" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and resets moved-from list" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {5, 10, 15};
        bool ok = (l.at(0) == 5 && l.at(2) == 15 && l.at(3) == 0 && l.at(99) == 0 &&
                   l[0] == 5 && l[1] == 10 && l[3] == 0 && l[99] == 0);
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
        stimela::list<int> l = {1, 2, 3, 4};
        l.capacity(2);
        bool ok = (l.capacity() == 2 && l.length() == 2 && l.at(0) == 1 && l.at(1) == 2);
        l.capacity(10);
        ok = ok && (l.capacity() == 10 && l.length() == 2 && l.at(0) == 1 && l.at(1) == 2);
        l.capacity(0);
        ok = ok && (l.capacity() == 0 && l.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: capacity(size_t) shrinks, expands, and clears list accurately" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: capacity(size_t) shrinks, expands, and clears list accurately" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {1, 2, 3, 4};
        l.length(2);
        bool ok = (l.length() == 2 && l.capacity() == 4 && l.at(0) == 1 && l.at(1) == 2);
        l.length(5);
        ok = ok && (l.length() == 5 && l.capacity() == 10 &&
                    l.at(0) == 1 && l.at(1) == 2 && l.at(2) == 0 && l.at(4) == 0);
        l.length(0);
        ok = ok && (l.length() == 0 && l.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: length(size_t) resizes list and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: length(size_t) resizes list and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> a = {1, 2};
        stimela::list<int> b = {3, 4, 5};
        stimela::list<int> c = a.concat(b);
        bool ok = (c.length() == 5 && c.capacity() == 10 &&
                   c.at(0) == 1 && c.at(2) == 3 && c.at(4) == 5 &&
                   a.length() == 2);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: concat() combines lists without mutating receiver" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: concat() combines lists without mutating receiver" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {1, 2, 3, 4, 5};
        stimela::list<int> c = l.copyWithin(0, 3, 5);
        stimela::list<int> d = l.copyWithin(2, 4, 2);
        bool ok = (c.at(0) == 4 && c.at(1) == 5 && c.at(2) == 3 && c.at(3) == 4 && c.at(4) == 5 &&
                   d == l && l.at(0) == 1);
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
        stimela::list<int> a = {2, 4, 6, 8};
        stimela::list<int> b = {2, 3, 6, 8};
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
        stimela::list<int> l = {1, 2, 3, 4, 5};
        stimela::list<int> f = l.fill(9, 1, 4);
        bool ok = (f.at(0) == 1 && f.at(1) == 9 && f.at(2) == 9 && f.at(3) == 9 && f.at(4) == 5 &&
                   l.at(1) == 2);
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
        stimela::list<int> l = {1, 2, 3, 4, 5, 6};
        const bool (*is_even)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        };
        stimela::list<int> f = l.filter(is_even);
        stimela::list<int> n = l.filter(nullptr);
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
        stimela::list<int> l = {3, 7, 12, 5, 18};
        const bool (*gt_ten)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 10;
        };
        const bool (*gt_hundred)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 100;
        };
        bool ok = (l.find(gt_ten) == 12 && l.findIndex(gt_ten) == 2 &&
                   l.find(gt_hundred) == 0 && l.findIndex(gt_hundred) == npos &&
                   l.find(nullptr) == 0 && l.findIndex(nullptr) == npos);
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
        stimela::list<int> l = {3, 7, 12, 5, 18};
        const bool (*gt_ten)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 10;
        };
        const bool (*gt_hundred)(const int&, size_t) = [](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 100;
        };
        bool ok = (l.findLast(gt_ten) == 18 && l.findLastIndex(gt_ten) == 4 &&
                   l.findLast(gt_hundred) == 0 && l.findLastIndex(gt_hundred) == npos &&
                   l.findLast(nullptr) == 0 && l.findLastIndex(nullptr) == npos);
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
        stimela::list<int> l = {10, 20, 30};
        const void (*acc)(const int&, size_t) = [](const int& el, size_t idx) -> const void {
            sum += el;
            idx_sum += idx;
        };
        l.forEach(acc);
        l.forEach(nullptr);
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
        stimela::list<int> l = {1, 2, 3, 2, 5};
        bool ok = (l.includes(2, 0) && l.includes(2, 3) && !l.includes(2, 4) &&
                   !l.includes(99, 0) && !l.includes(1, 50));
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
        stimela::list<int> l = {1, 2, 3, 2, 5};
        bool ok = (l.indexOf(2, 0) == 1 && l.indexOf(2, 2) == 3 &&
                   l.indexOf(2, 4) == npos && l.indexOf(99, 0) == npos);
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
        stimela::list<int> l = {1, 2, 3, 2, 5};
        stimela::list<int> r1 = l.lastIndexOf(2, 10);
        stimela::list<int> r2 = l.lastIndexOf(2, 2);
        stimela::list<int> r3 = l.lastIndexOf(99, 10);
        bool ok = (r1.length() == 1 && r1.at(0) == 3 &&
                   r2.length() == 1 && r2.at(0) == 1 &&
                   r3.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: lastIndexOf() returns 1-element list with last index or empty list" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: lastIndexOf() returns 1-element list with last index or empty list" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {1, 2, 3, 4};
        const int (*dbl)(const int&, size_t) = [](const int& el, size_t idx) -> const int {
            (void)idx;
            return el * 2;
        };
        stimela::list<int> m = l.map(dbl);
        stimela::list<int> n = l.map(nullptr);
        bool ok = (m.length() == 4 && m.capacity() == 8 &&
                   m.at(0) == 2 && m.at(1) == 4 && m.at(2) == 6 && m.at(3) == 8 &&
                   l.at(0) == 1 && n.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: map() transforms elements into a new list without mutating source" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: map() transforms elements into a new list without mutating source" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {1, 2, 3, 4};
        const int (*sum_cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int total = l.reduce<int>(sum_cb, 10);
        int def = l.reduce<int>(nullptr, 10);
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
        stimela::list<int> l = {1, 2, 3};
        const int (*sub_cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc - el;
        };
        // 10 - 3 - 2 - 1 = 4
        stimela::list<int> r = l.reduceRight<int>(sub_cb, 10);
        stimela::list<int> n = l.reduceRight<int>(nullptr, 10);
        bool ok = (r.length() == 1 && r.at(0) == 4 && n.length() == 1 && n.at(0) == 10);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: reduceRight() folds elements right-to-left into 1-element list" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: reduceRight() folds elements right-to-left into 1-element list" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::list<int> l = {1, 2, 3, 4};
        stimela::list<int> r = l.reverse();
        bool ok = (r.length() == 4 && r.at(0) == 4 && r.at(1) == 3 && r.at(2) == 2 && r.at(3) == 1 &&
                   l.at(0) == 1);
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
        stimela::list<int> l = {10, 20, 30, 40, 50};
        stimela::list<int> s1 = l.slice(1, 4);
        stimela::list<int> s2 = l.slice(4, 1);
        stimela::list<int> s3 = l.slice(3, 99);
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
        stimela::list<int> a = {1, 3, 5, 8};
        stimela::list<int> b = {1, 3, 5, 7};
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
        stimela::list<int> l = {5, 2, 8, 1, 3};
        const bool (*desc)(const int&, const int&) = [](const int& x, const int& y) -> const bool {
            return x > y;
        };
        stimela::list<int> asc = l.sort(nullptr);
        stimela::list<int> dsc = l.sort(desc);
        bool ok = (asc.at(0) == 1 && asc.at(1) == 2 && asc.at(2) == 3 && asc.at(3) == 5 && asc.at(4) == 8 &&
                   dsc.at(0) == 8 && dsc.at(1) == 5 && dsc.at(2) == 3 && dsc.at(3) == 2 && dsc.at(4) == 1 &&
                   l.at(0) == 5);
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
        stimela::list<int> l = {1, 2, 3, 4};
        stimela::list<int> s = l.splice(1, 2, 99);
        bool ok = (s.length() == 3 && s.capacity() == 6 &&
                   s.at(0) == 1 && s.at(1) == 99 && s.at(2) == 4 &&
                   l.length() == 4);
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
        stimela::list<int> l = {10, 20, 30};
        stimela::list<int> w = l.with(1, 99);
        stimela::list<int> oob = l.with(10, 99);
        bool ok = (w.at(0) == 10 && w.at(1) == 99 && w.at(2) == 30 &&
                   l.at(1) == 20 && oob == l);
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
        stimela::list<int> a = {1, 2, 3};
        stimela::list<int> b;
        b = a;
        b = b;
        bool ok = (b.length() == 3 && b.capacity() == 6 && b.at(2) == 3);

        stimela::list<int> c;
        c = (stimela::list<int>&&)(a);
        c = (stimela::list<int>&&)(c);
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
        stimela::list<int> a = {1, 2};
        stimela::list<int> b = {3, 4};
        stimela::list<int> sum = a + b;
        stimela::list<int> expected = {1, 2, 3, 4};
        stimela::list<int> diff = {1, 2, 3, 5};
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