#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty list with length 0 */
    {
        report.total++;
        stimela::list<int> l;
        bool ok = (l.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty list with length 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty list with length 0\033[0m\n");
        }
    }

    /* Test 02: Default constructor works with non-int type */
    {
        report.total++;
        stimela::list<double> l;
        bool ok = (l.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Default constructor works with non-int type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Default constructor works with non-int type\033[0m\n");
        }
    }

    /* Test 03: Length constructor initializes list with specified length */
    {
        report.total++;
        stimela::list<int> l(5);
        bool ok = (l.length() == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Length constructor initializes list with specified length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Length constructor initializes list with specified length\033[0m\n");
        }
    }

    /* Test 04: Length constructor with 0 initializes empty list */
    {
        report.total++;
        stimela::list<int> l(static_cast<size_t>(0));
        bool ok = (l.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: Length constructor with 0 initializes empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: Length constructor with 0 initializes empty list\033[0m\n");
        }
    }

    /* Test 05: Length constructor sets capacity at least equal to length */
    {
        report.total++;
        stimela::list<int> l(8);
        bool ok = (l.length() == 8) && (l.capacity() >= 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Length constructor sets capacity at least equal to length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Length constructor sets capacity at least equal to length\033[0m\n");
        }
    }

    /* Test 06: Initializer list constructor populates elements and length */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        bool ok = (l.length() == 4) && (l.at(0) == 10) && (l.at(1) == 20) && (l.at(2) == 30) && (l.at(3) == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Initializer list constructor populates elements and length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Initializer list constructor populates elements and length\033[0m\n");
        }
    }

    /* Test 07: Initializer list constructor with single element */
    {
        report.total++;
        stimela::list<int> l({42});
        bool ok = (l.length() == 1) && (l.at(0) == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Initializer list constructor with single element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Initializer list constructor with single element\033[0m\n");
        }
    }

    /* Test 08: Initializer list constructor with empty list */
    {
        report.total++;
        stimela::list<int> l(std::initializer_list<int>{});
        bool ok = (l.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Initializer list constructor with empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Initializer list constructor with empty list\033[0m\n");
        }
    }

    /* Test 09: Copy constructor copies length and elements */
    {
        report.total++;
        stimela::list<int> orig({1, 2, 3});
        stimela::list<int> copy(orig);
        bool ok = (copy.length() == 3) && (copy.at(0) == 1) && (copy.at(1) == 2) && (copy.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Copy constructor copies length and elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Copy constructor copies length and elements\033[0m\n");
        }
    }

    /* Test 10: Copy constructor on empty list produces empty list */
    {
        report.total++;
        stimela::list<int> orig;
        stimela::list<int> copy(orig);
        bool ok = (copy.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Copy constructor on empty list produces empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Copy constructor on empty list produces empty list\033[0m\n");
        }
    }

    /* Test 11: Copy constructor performs deep copy */
    {
        report.total++;
        stimela::list<int> orig({5, 6, 7});
        stimela::list<int> copy(orig);
        orig.length(1);
        bool ok = (orig.length() == 1) && (copy.length() == 3) && (copy.at(2) == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 12: Move constructor transfers elements and resets source */
    {
        report.total++;
        stimela::list<int> src({9, 8, 7});
        stimela::list<int> dst(static_cast<stimela::list<int>&&>(src));
        bool ok = (dst.length() == 3) && (dst.at(0) == 9) && (dst.at(2) == 7) && (src.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: Move constructor transfers elements and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: Move constructor transfers elements and resets source\033[0m\n");
        }
    }

    /* Test 13: Move constructor from empty list produces empty list */
    {
        report.total++;
        stimela::list<int> src;
        stimela::list<int> dst(static_cast<stimela::list<int>&&>(src));
        bool ok = (dst.length() == 0) && (src.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: Move constructor from empty list produces empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: Move constructor from empty list produces empty list\033[0m\n");
        }
    }

    /* Test 14: Destructor cleans up non-empty list on scope exit */
    {
        report.total++;
        {
            stimela::list<int> temp({1, 2, 3, 4, 5});
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: Destructor cleans up non-empty list on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: Destructor cleans up non-empty list on scope exit\033[0m\n");
        }
    }

    /* Test 15: at() returns first element */
    {
        report.total++;
        stimela::list<int> l({100, 200, 300});
        bool ok = (l.at(0) == 100);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: at() returns first element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: at() returns first element\033[0m\n");
        }
    }

    /* Test 16: at() returns middle element */
    {
        report.total++;
        stimela::list<int> l({100, 200, 300});
        bool ok = (l.at(1) == 200);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: at() returns middle element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: at() returns middle element\033[0m\n");
        }
    }

    /* Test 17: at() returns last element */
    {
        report.total++;
        stimela::list<int> l({100, 200, 300});
        bool ok = (l.at(2) == 300);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: at() returns last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: at() returns last element\033[0m\n");
        }
    }

    /* Test 18: capacity() getter returns value >= length */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4});
        bool ok = (l.capacity() >= 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: capacity() getter returns value >= length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: capacity() getter returns value >= length\033[0m\n");
        }
    }

    /* Test 19: capacity(size_t) setter increases capacity and preserves elements */
    {
        report.total++;
        stimela::list<int> l({10, 20});
        l.capacity(16);
        bool ok = (l.capacity() == 16) && (l.length() == 2) && (l.at(0) == 10) && (l.at(1) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: capacity(size_t) setter increases capacity and preserves elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: capacity(size_t) setter increases capacity and preserves elements\033[0m\n");
        }
    }

    /* Test 20: capacity(size_t) setter shrinks capacity */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        l.capacity(2);
        bool ok = (l.capacity() == 2) && (l.length() <= 2) && (l.at(0) == 1) && (l.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: capacity(size_t) setter shrinks capacity\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: capacity(size_t) setter shrinks capacity\033[0m\n");
        }
    }

    /* Test 21: concat() joins two non-empty lists */
    {
        report.total++;
        stimela::list<int> a({1, 2});
        stimela::list<int> b({3, 4, 5});
        stimela::list<int> res = a.concat(b);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 2) &&
                  (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: concat() joins two non-empty lists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: concat() joins two non-empty lists\033[0m\n");
        }
    }

    /* Test 22: concat() with empty right-hand list returns identical elements */
    {
        report.total++;
        stimela::list<int> a({1, 2, 3});
        stimela::list<int> b;
        stimela::list<int> res = a.concat(b);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: concat() with empty right-hand list returns identical elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: concat() with empty right-hand list returns identical elements\033[0m\n");
        }
    }

    /* Test 23: concat() on empty left-hand list returns right-hand elements */
    {
        report.total++;
        stimela::list<int> a;
        stimela::list<int> b({7, 8});
        stimela::list<int> res = a.concat(b);
        bool ok = (res.length() == 2) && (res.at(0) == 7) && (res.at(1) == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: concat() on empty left-hand list returns right-hand elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: concat() on empty left-hand list returns right-hand elements\033[0m\n");
        }
    }

    /* Test 24: concat() does not mutate original list */
    {
        report.total++;
        stimela::list<int> a({1, 2});
        stimela::list<int> b({3, 4});
        stimela::list<int> res = a.concat(b);
        (void)res;
        bool ok = (a.length() == 2) && (a.at(0) == 1) && (a.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: concat() does not mutate original list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: concat() does not mutate original list\033[0m\n");
        }
    }

    /* Test 25: copy_within() copies non-overlapping range to target */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.copy_within(0, 3, 5);
        bool ok = (res.length() == 5) && (res.at(0) == 4) && (res.at(1) == 5) &&
                  (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: copy_within() copies non-overlapping range to target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: copy_within() copies non-overlapping range to target\033[0m\n");
        }
    }

    /* Test 26: copy_within() handles overlapping forward copy */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.copy_within(1, 0, 3);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 1) &&
                  (res.at(2) == 2) && (res.at(3) == 3) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: copy_within() handles overlapping forward copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: copy_within() handles overlapping forward copy\033[0m\n");
        }
    }

    /* Test 27: copy_within() handles overlapping backward copy */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.copy_within(0, 1, 4);
        bool ok = (res.length() == 5) && (res.at(0) == 2) && (res.at(1) == 3) &&
                  (res.at(2) == 4) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: copy_within() handles overlapping backward copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: copy_within() handles overlapping backward copy\033[0m\n");
        }
    }

    /* Test 28: copy_within() with start == end leaves elements unchanged */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.copy_within(0, 2, 2);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: copy_within() with start == end leaves elements unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: copy_within() with start == end leaves elements unchanged\033[0m\n");
        }
    }

    /* Test 29: every() returns true when all elements satisfy predicate */
    {
        report.total++;
        stimela::list<int> l({2, 4, 6, 8});
        bool ok = l.every(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: every() returns true when all elements satisfy predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: every() returns true when all elements satisfy predicate\033[0m\n");
        }
    }

    /* Test 30: every() returns false when one element fails predicate */
    {
        report.total++;
        stimela::list<int> l({2, 4, 5, 8});
        bool ok = !l.every(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: every() returns false when one element fails predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: every() returns false when one element fails predicate\033[0m\n");
        }
    }

    /* Test 31: every() passes accurate index to callback */
    {
        report.total++;
        stimela::list<int> l({0, 1, 2, 3});
        bool ok = l.every(+[](const int& element, size_t index) -> const bool {
            return static_cast<size_t>(element) == index;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: every() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: every() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 32: every() returns true on empty list */
    {
        report.total++;
        stimela::list<int> l;
        bool ok = l.every(+[](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return false;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: every() returns true on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: every() returns true on empty list\033[0m\n");
        }
    }

    /* Test 33: fill() fills entire list range with target value */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4});
        stimela::list<int> res = l.fill(9, 0, 4);
        bool ok = (res.length() == 4) && (res.at(0) == 9) && (res.at(1) == 9) &&
                  (res.at(2) == 9) && (res.at(3) == 9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: fill() fills entire list range with target value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: fill() fills entire list range with target value\033[0m\n");
        }
    }

    /* Test 34: fill() fills partial middle range */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.fill(0, 1, 4);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 0) &&
                  (res.at(2) == 0) && (res.at(3) == 0) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: fill() fills partial middle range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: fill() fills partial middle range\033[0m\n");
        }
    }

    /* Test 35: fill() with start == end leaves list unchanged */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.fill(99, 1, 1);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: fill() with start == end leaves list unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: fill() with start == end leaves list unchanged\033[0m\n");
        }
    }

    /* Test 36: filter() keeps only elements matching predicate */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5, 6});
        stimela::list<int> res = l.filter(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        });
        bool ok = (res.length() == 3) && (res.at(0) == 2) && (res.at(1) == 4) && (res.at(2) == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: filter() keeps only elements matching predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: filter() keeps only elements matching predicate\033[0m\n");
        }
    }

    /* Test 37: filter() returns empty list when no elements match */
    {
        report.total++;
        stimela::list<int> l({1, 3, 5});
        stimela::list<int> res = l.filter(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        });
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: filter() returns empty list when no elements match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: filter() returns empty list when no elements match\033[0m\n");
        }
    }

    /* Test 38: filter() returns all elements when all match */
    {
        report.total++;
        stimela::list<int> l({2, 4, 6});
        stimela::list<int> res = l.filter(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 0;
        });
        bool ok = (res.length() == 3) && (res.at(0) == 2) && (res.at(1) == 4) && (res.at(2) == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: filter() returns all elements when all match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: filter() returns all elements when all match\033[0m\n");
        }
    }

    /* Test 39: filter() passes accurate index to callback */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        stimela::list<int> res = l.filter(+[](const int& element, size_t index) -> const bool {
            (void)element;
            return (index % 2) == 1;
        });
        bool ok = (res.length() == 2) && (res.at(0) == 20) && (res.at(1) == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: filter() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: filter() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 40: filter() on empty list returns empty list */
    {
        report.total++;
        stimela::list<int> l;
        stimela::list<int> res = l.filter(+[](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return true;
        });
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: filter() on empty list returns empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: filter() on empty list returns empty list\033[0m\n");
        }
    }

    /* Test 41: find() returns first matching element */
    {
        report.total++;
        stimela::list<int> l({5, 12, 8, 130, 44});
        int res = l.find(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        });
        bool ok = (res == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: find() returns first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: find() returns first matching element\033[0m\n");
        }
    }

    /* Test 42: find() passes accurate index to callback */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        int res = l.find(+[](const int& element, size_t index) -> const bool {
            (void)element;
            return index == 2;
        });
        bool ok = (res == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: find() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: find() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 43: find_index() returns index of first matching element */
    {
        report.total++;
        stimela::list<int> l({5, 12, 8, 130, 44});
        size_t idx = l.find_index(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 13;
        });
        bool ok = (idx == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: find_index() returns index of first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: find_index() returns index of first matching element\033[0m\n");
        }
    }

    /* Test 44: find_index() returns 0 when first element matches */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30});
        size_t idx = l.find_index(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element == 10;
        });
        bool ok = (idx == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: find_index() returns 0 when first element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: find_index() returns 0 when first element matches\033[0m\n");
        }
    }

    /* Test 45: find_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        size_t idx = l.find_index(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element == 99;
        });
        bool ok = (idx == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 46: find_index() returns SIZE_MAX on empty list */
    {
        report.total++;
        stimela::list<int> l;
        size_t idx = l.find_index(+[](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return true;
        });
        bool ok = (idx == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: find_index() returns SIZE_MAX on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: find_index() returns SIZE_MAX on empty list\033[0m\n");
        }
    }

    /* Test 47: find_last() returns last matching element among multiple matches */
    {
        report.total++;
        stimela::list<int> l({5, 12, 50, 130, 44});
        int res = l.find_last(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 45;
        });
        bool ok = (res == 130);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: find_last() returns last matching element among multiple matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: find_last() returns last matching element among multiple matches\033[0m\n");
        }
    }

    /* Test 48: find_last() passes accurate index to callback */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        int res = l.find_last(+[](const int& element, size_t index) -> const bool {
            (void)element;
            return index < 3;
        });
        bool ok = (res == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: find_last() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: find_last() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 49: find_last_index() returns index of last matching element */
    {
        report.total++;
        stimela::list<int> l({5, 12, 50, 130, 44});
        size_t idx = l.find_last_index(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 45;
        });
        bool ok = (idx == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: find_last_index() returns index of last matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: find_last_index() returns index of last matching element\033[0m\n");
        }
    }

    /* Test 50: find_last_index() returns 0 when only first element matches */
    {
        report.total++;
        stimela::list<int> l({99, 1, 2, 3});
        size_t idx = l.find_last_index(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element == 99;
        });
        bool ok = (idx == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: find_last_index() returns 0 when only first element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: find_last_index() returns 0 when only first element matches\033[0m\n");
        }
    }

    /* Test 51: find_last_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        size_t idx = l.find_last_index(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 100;
        });
        bool ok = (idx == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: find_last_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: find_last_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 52: find_last_index() returns SIZE_MAX on empty list */
    {
        report.total++;
        stimela::list<int> l;
        size_t idx = l.find_last_index(+[](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return true;
        });
        bool ok = (idx == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: find_last_index() returns SIZE_MAX on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: find_last_index() returns SIZE_MAX on empty list\033[0m\n");
        }
    }

    /* Test 53: for_each() visits every element in order */
    {
        report.total++;
        static int sum = 0;
        static size_t visited = 0;
        sum = 0;
        visited = 0;
        stimela::list<int> l({10, 20, 30});
        l.for_each(+[](const int& element, size_t index) -> const void {
            (void)index;
            sum += element;
            visited++;
        });
        bool ok = (sum == 60) && (visited == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: for_each() visits every element in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: for_each() visits every element in order\033[0m\n");
        }
    }

    /* Test 54: for_each() passes sequential indices starting at 0 */
    {
        report.total++;
        static bool order_ok = true;
        static size_t expected_idx = 0;
        order_ok = true;
        expected_idx = 0;
        stimela::list<int> l({5, 6, 7, 8});
        l.for_each(+[](const int& element, size_t index) -> const void {
            (void)element;
            if (index != expected_idx) {
                order_ok = false;
            }
            expected_idx++;
        });
        bool ok = order_ok && (expected_idx == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: for_each() passes sequential indices starting at 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: for_each() passes sequential indices starting at 0\033[0m\n");
        }
    }

    /* Test 55: for_each() does not invoke callback on empty list */
    {
        report.total++;
        static size_t calls = 0;
        calls = 0;
        stimela::list<int> l;
        l.for_each(+[](const int& element, size_t index) -> const void {
            (void)element;
            (void)index;
            calls++;
        });
        bool ok = (calls == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: for_each() does not invoke callback on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: for_each() does not invoke callback on empty list\033[0m\n");
        }
    }

    /* Test 56: includes() returns true when element exists from position 0 */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        bool ok = l.includes(30, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: includes() returns true when element exists from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: includes() returns true when element exists from position 0\033[0m\n");
        }
    }

    /* Test 57: includes() returns false when element does not exist */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        bool ok = !l.includes(99, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: includes() returns false when element does not exist\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: includes() returns false when element does not exist\033[0m\n");
        }
    }

    /* Test 58: includes() returns true when element exists at custom position */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        bool ok = l.includes(30, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: includes() returns true when element exists at custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: includes() returns true when element exists at custom position\033[0m\n");
        }
    }

    /* Test 59: includes() returns false when element only appears before position */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        bool ok = !l.includes(10, 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: includes() returns false when element only appears before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: includes() returns false when element only appears before position\033[0m\n");
        }
    }

    /* Test 60: includes() returns false on empty list */
    {
        report.total++;
        stimela::list<int> l;
        bool ok = !l.includes(1, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: includes() returns false on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: includes() returns false on empty list\033[0m\n");
        }
    }

    /* Test 61: index_of() finds first occurrence from position 0 */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 2, 1});
        bool ok = (l.index_of(2, 0) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: index_of() finds first occurrence from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: index_of() finds first occurrence from position 0\033[0m\n");
        }
    }

    /* Test 62: index_of() finds next occurrence from custom position */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 2, 1});
        bool ok = (l.index_of(2, 2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: index_of() finds next occurrence from custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: index_of() finds next occurrence from custom position\033[0m\n");
        }
    }

    /* Test 63: index_of() returns SIZE_MAX when element is not found */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        bool ok = (l.index_of(99, 0) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: index_of() returns SIZE_MAX when element is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: index_of() returns SIZE_MAX when element is not found\033[0m\n");
        }
    }

    /* Test 64: index_of() returns SIZE_MAX when element occurs before position */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30});
        bool ok = (l.index_of(10, 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: index_of() returns SIZE_MAX when element occurs before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: index_of() returns SIZE_MAX when element occurs before position\033[0m\n");
        }
    }

    /* Test 65: index_of() finds element at index 0 */
    {
        report.total++;
        stimela::list<int> l({7, 8, 9});
        bool ok = (l.index_of(7, 0) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: index_of() finds element at index 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: index_of() finds element at index 0\033[0m\n");
        }
    }

    /* Test 66: last_index_of() finds last occurrence among duplicates */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 2, 1});
        bool ok = (l.last_index_of(2, l.length() - 1) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: last_index_of() finds last occurrence among duplicates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: last_index_of() finds last occurrence among duplicates\033[0m\n");
        }
    }

    /* Test 67: last_index_of() respects upper bound position */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 2, 1});
        bool ok = (l.last_index_of(2, 2) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: last_index_of() respects upper bound position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: last_index_of() respects upper bound position\033[0m\n");
        }
    }

    /* Test 68: last_index_of() returns SIZE_MAX when element is not found */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        bool ok = (l.last_index_of(99, l.length() - 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: last_index_of() returns SIZE_MAX when element is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: last_index_of() returns SIZE_MAX when element is not found\033[0m\n");
        }
    }

    /* Test 69: last_index_of() finds single occurrence */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30});
        bool ok = (l.last_index_of(20, l.length() - 1) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: last_index_of() finds single occurrence\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: last_index_of() finds single occurrence\033[0m\n");
        }
    }

    /* Test 70: length() getter returns 0 for empty list */
    {
        report.total++;
        stimela::list<int> l;
        bool ok = (l.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: length() getter returns 0 for empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: length() getter returns 0 for empty list\033[0m\n");
        }
    }

    /* Test 71: length() getter returns exact element count */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5, 6, 7});
        bool ok = (l.length() == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: length() getter returns exact element count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: length() getter returns exact element count\033[0m\n");
        }
    }

    /* Test 72: length(size_t) setter truncates list */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40, 50});
        l.length(2);
        bool ok = (l.length() == 2) && (l.at(0) == 10) && (l.at(1) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: length(size_t) setter truncates list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: length(size_t) setter truncates list\033[0m\n");
        }
    }

    /* Test 73: length(size_t) setter expands list */
    {
        report.total++;
        stimela::list<int> l({1, 2});
        l.length(6);
        bool ok = (l.length() == 6) && (l.at(0) == 1) && (l.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: length(size_t) setter expands list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: length(size_t) setter expands list\033[0m\n");
        }
    }

    /* Test 74: length(size_t) setter to 0 empties list */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        l.length(0);
        bool ok = (l.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: length(size_t) setter to 0 empties list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: length(size_t) setter to 0 empties list\033[0m\n");
        }
    }

    /* Test 75: map() transforms each element */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4});
        stimela::list<int> res = l.map(+[](const int& element, size_t index) -> const int {
            (void)index;
            return element * 2;
        });
        bool ok = (res.length() == 4) && (res.at(0) == 2) && (res.at(1) == 4) &&
                  (res.at(2) == 6) && (res.at(3) == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: map() transforms each element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: map() transforms each element\033[0m\n");
        }
    }

    /* Test 76: map() passes accurate index to callback */
    {
        report.total++;
        stimela::list<int> l({10, 10, 10});
        stimela::list<int> res = l.map(+[](const int& element, size_t index) -> const int {
            return element + static_cast<int>(index);
        });
        bool ok = (res.length() == 3) && (res.at(0) == 10) && (res.at(1) == 11) && (res.at(2) == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: map() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: map() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 77: map() on empty list returns empty list */
    {
        report.total++;
        stimela::list<int> l;
        stimela::list<int> res = l.map(+[](const int& element, size_t index) -> const int {
            (void)index;
            return element * 10;
        });
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: map() on empty list returns empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: map() on empty list returns empty list\033[0m\n");
        }
    }

    /* Test 78: map() does not mutate original list */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.map(+[](const int& element, size_t index) -> const int {
            (void)index;
            return element + 5;
        });
        (void)res;
        bool ok = (l.at(0) == 1) && (l.at(1) == 2) && (l.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: map() does not mutate original list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: map() does not mutate original list\033[0m\n");
        }
    }

    /* Test 79: reduce() sums elements from initial value 0 */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4});
        int res = l.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 0);
        bool ok = (res == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: reduce() sums elements from initial value 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: reduce() sums elements from initial value 0\033[0m\n");
        }
    }

    /* Test 80: reduce() uses non-zero initial accumulator value */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        int res = l.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 100);
        bool ok = (res == 106);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: reduce() uses non-zero initial accumulator value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: reduce() uses non-zero initial accumulator value\033[0m\n");
        }
    }

    /* Test 81: reduce() processes elements left-to-right */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        int res = l.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc * 10 + el;
        }, 0);
        bool ok = (res == 123);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: reduce() processes elements left-to-right\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: reduce() processes elements left-to-right\033[0m\n");
        }
    }

    /* Test 82: reduce() supports different accumulator type */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        int64_t res = l.reduce<int64_t>(+[](const int64_t& acc, const int& el, const size_t idx) -> const int64_t {
            (void)idx;
            return acc + static_cast<int64_t>(el) * 1000000000LL;
        }, 0LL);
        bool ok = (res == 6000000000LL);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: reduce() supports different accumulator type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: reduce() supports different accumulator type\033[0m\n");
        }
    }

    /* Test 83: reduce() returns initial value on empty list */
    {
        report.total++;
        stimela::list<int> l;
        int res = l.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 42);
        bool ok = (res == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: reduce() returns initial value on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: reduce() returns initial value on empty list\033[0m\n");
        }
    }

    /* Test 84: reduce_right() sums elements from initial value */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4});
        int res = l.reduce_right<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 0);
        bool ok = (res == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: reduce_right() sums elements from initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: reduce_right() sums elements from initial value\033[0m\n");
        }
    }

    /* Test 85: reduce_right() processes elements right-to-left */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        int res = l.reduce_right<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc * 10 + el;
        }, 0);
        bool ok = (res == 321);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: reduce_right() processes elements right-to-left\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: reduce_right() processes elements right-to-left\033[0m\n");
        }
    }

    /* Test 86: reduce_right() supports different accumulator type */
    {
        report.total++;
        stimela::list<int> l({2, 3, 4});
        int64_t res = l.reduce_right<int64_t>(+[](const int64_t& acc, const int& el, const size_t idx) -> const int64_t {
            (void)idx;
            return acc * static_cast<int64_t>(el);
        }, 1LL);
        bool ok = (res == 24LL);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: reduce_right() supports different accumulator type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: reduce_right() supports different accumulator type\033[0m\n");
        }
    }

    /* Test 87: reduce_right() returns initial value on empty list */
    {
        report.total++;
        stimela::list<int> l;
        int res = l.reduce_right<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 77);
        bool ok = (res == 77);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: reduce_right() returns initial value on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: reduce_right() returns initial value on empty list\033[0m\n");
        }
    }

    /* Test 88: reverse() reverses odd-length list */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.reverse();
        bool ok = (res.length() == 5) && (res.at(0) == 5) && (res.at(1) == 4) &&
                  (res.at(2) == 3) && (res.at(3) == 2) && (res.at(4) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: reverse() reverses odd-length list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: reverse() reverses odd-length list\033[0m\n");
        }
    }

    /* Test 89: reverse() reverses even-length list */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40});
        stimela::list<int> res = l.reverse();
        bool ok = (res.length() == 4) && (res.at(0) == 40) && (res.at(1) == 30) &&
                  (res.at(2) == 20) && (res.at(3) == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: reverse() reverses even-length list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: reverse() reverses even-length list\033[0m\n");
        }
    }

    /* Test 90: reverse() on single-element list leaves element unchanged */
    {
        report.total++;
        stimela::list<int> l({42});
        stimela::list<int> res = l.reverse();
        bool ok = (res.length() == 1) && (res.at(0) == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: reverse() on single-element list leaves element unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: reverse() on single-element list leaves element unchanged\033[0m\n");
        }
    }

    /* Test 91: reverse() on empty list returns empty list */
    {
        report.total++;
        stimela::list<int> l;
        stimela::list<int> res = l.reverse();
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: reverse() on empty list returns empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: reverse() on empty list returns empty list\033[0m\n");
        }
    }

    /* Test 92: slice() extracts middle range */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30, 40, 50});
        stimela::list<int> res = l.slice(1, 4);
        bool ok = (res.length() == 3) && (res.at(0) == 20) && (res.at(1) == 30) && (res.at(2) == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: slice() extracts middle range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: slice() extracts middle range\033[0m\n");
        }
    }

    /* Test 93: slice() extracts full list */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.slice(0, l.length());
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: slice() extracts full list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: slice() extracts full list\033[0m\n");
        }
    }

    /* Test 94: slice() returns empty list when start equals end */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.slice(2, 2);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: slice() returns empty list when start equals end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: slice() returns empty list when start equals end\033[0m\n");
        }
    }

    /* Test 95: slice() extracts single element */
    {
        report.total++;
        stimela::list<int> l({5, 10, 15, 20});
        stimela::list<int> res = l.slice(2, 3);
        bool ok = (res.length() == 1) && (res.at(0) == 15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: slice() extracts single element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: slice() extracts single element\033[0m\n");
        }
    }

    /* Test 96: some() returns true when at least one element matches */
    {
        report.total++;
        stimela::list<int> l({1, 3, 5, 8, 9});
        bool ok = l.some(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: some() returns true when at least one element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: some() returns true when at least one element matches\033[0m\n");
        }
    }

    /* Test 97: some() returns false when no element matches */
    {
        report.total++;
        stimela::list<int> l({1, 3, 5, 7});
        bool ok = !l.some(+[](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: some() returns false when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: some() returns false when no element matches\033[0m\n");
        }
    }

    /* Test 98: some() passes accurate index to callback */
    {
        report.total++;
        stimela::list<int> l({10, 20, 30});
        bool ok = l.some(+[](const int& element, size_t index) -> const bool {
            return (element == 30) && (index == 2);
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: some() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: some() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 99: some() returns false on empty list */
    {
        report.total++;
        stimela::list<int> l;
        bool ok = !l.some(+[](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return true;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: some() returns false on empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: some() returns false on empty list\033[0m\n");
        }
    }

    /* Test 100: sort() sorts elements in ascending order */
    {
        report.total++;
        stimela::list<int> l({4, 1, 5, 2, 3});
        stimela::list<int> res = l.sort(+[](const int& a, const int& b) -> const bool {
            return a < b;
        });
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 2) &&
                  (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: sort() sorts elements in ascending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: sort() sorts elements in ascending order\033[0m\n");
        }
    }

    /* Test 101: sort() sorts elements in descending order */
    {
        report.total++;
        stimela::list<int> l({4, 1, 5, 2, 3});
        stimela::list<int> res = l.sort(+[](const int& a, const int& b) -> const bool {
            return a > b;
        });
        bool ok = (res.length() == 5) && (res.at(0) == 5) && (res.at(1) == 4) &&
                  (res.at(2) == 3) && (res.at(3) == 2) && (res.at(4) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 101: sort() sorts elements in descending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 101: sort() sorts elements in descending order\033[0m\n");
        }
    }

    /* Test 102: sort() handles duplicate values */
    {
        report.total++;
        stimela::list<int> l({3, 1, 2, 3, 1});
        stimela::list<int> res = l.sort(+[](const int& a, const int& b) -> const bool {
            return a < b;
        });
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 1) &&
                  (res.at(2) == 2) && (res.at(3) == 3) && (res.at(4) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 102: sort() handles duplicate values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 102: sort() handles duplicate values\033[0m\n");
        }
    }

    /* Test 103: sort() handles single-element list */
    {
        report.total++;
        stimela::list<int> l({7});
        stimela::list<int> res = l.sort(+[](const int& a, const int& b) -> const bool {
            return a < b;
        });
        bool ok = (res.length() == 1) && (res.at(0) == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: sort() handles single-element list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: sort() handles single-element list\033[0m\n");
        }
    }

    /* Test 104: splice() removes elements without inserting */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.splice(1, 2);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 4) && (res.at(2) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: splice() removes elements without inserting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: splice() removes elements without inserting\033[0m\n");
        }
    }

    /* Test 105: splice() inserts elements without removing (count == 0) */
    {
        report.total++;
        stimela::list<int> l({1, 4, 5});
        stimela::list<int> res = l.splice(1, 0, 2, 3);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 2) &&
                  (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: splice() inserts elements without removing (count == 0)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: splice() inserts elements without removing (count == 0)\033[0m\n");
        }
    }

    /* Test 106: splice() replaces elements with same count of new elements */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4});
        stimela::list<int> res = l.splice(1, 2, 20, 30);
        bool ok = (res.length() == 4) && (res.at(0) == 1) && (res.at(1) == 20) &&
                  (res.at(2) == 30) && (res.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: splice() replaces elements with same count of new elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: splice() replaces elements with same count of new elements\033[0m\n");
        }
    }

    /* Test 107: splice() replaces elements with more elements than removed */
    {
        report.total++;
        stimela::list<int> l({1, 2, 5});
        stimela::list<int> res = l.splice(1, 1, 20, 30, 40);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 20) &&
                  (res.at(2) == 30) && (res.at(3) == 40) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: splice() replaces elements with more elements than removed\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: splice() replaces elements with more elements than removed\033[0m\n");
        }
    }

    /* Test 108: splice() replaces elements with fewer elements than removed */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3, 4, 5});
        stimela::list<int> res = l.splice(1, 3, 99);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 99) && (res.at(2) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: splice() replaces elements with fewer elements than removed\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: splice() replaces elements with fewer elements than removed\033[0m\n");
        }
    }

    /* Test 109: with() replaces element at first index */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.with(0, 99);
        bool ok = (res.length() == 3) && (res.at(0) == 99) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: with() replaces element at first index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: with() replaces element at first index\033[0m\n");
        }
    }

    /* Test 110: with() replaces element at middle index */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.with(1, 99);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 99) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: with() replaces element at middle index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: with() replaces element at middle index\033[0m\n");
        }
    }

    /* Test 111: with() replaces element at last index */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.with(2, 99);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: with() replaces element at last index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: with() replaces element at last index\033[0m\n");
        }
    }

    /* Test 112: with() does not mutate original list */
    {
        report.total++;
        stimela::list<int> l({1, 2, 3});
        stimela::list<int> res = l.with(1, 99);
        (void)res;
        bool ok = (l.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 112: with() does not mutate original list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 112: with() does not mutate original list\033[0m\n");
        }
    }

    /* Test 113: operator+ concatenates two non-empty lists */
    {
        report.total++;
        stimela::list<int> a({1, 2});
        stimela::list<int> b({3, 4});
        stimela::list<int> res = a + b;
        bool ok = (res.length() == 4) && (res.at(0) == 1) && (res.at(1) == 2) &&
                  (res.at(2) == 3) && (res.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 113: operator+ concatenates two non-empty lists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 113: operator+ concatenates two non-empty lists\033[0m\n");
        }
    }

    /* Test 114: operator+ does not mutate left operand */
    {
        report.total++;
        stimela::list<int> a({1, 2});
        stimela::list<int> b({3, 4});
        stimela::list<int> res = a + b;
        (void)res;
        bool ok = (a.length() == 2) && (a.at(0) == 1) && (a.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 114: operator+ does not mutate left operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 114: operator+ does not mutate left operand\033[0m\n");
        }
    }

    /* Test 115: Copy assignment copies length and elements */
    {
        report.total++;
        stimela::list<int> a({10, 20, 30});
        stimela::list<int> b({1});
        b = a;
        bool ok = (b.length() == 3) && (b.at(0) == 10) && (b.at(1) == 20) && (b.at(2) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 115: Copy assignment copies length and elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 115: Copy assignment copies length and elements\033[0m\n");
        }
    }

    /* Test 116: Copy assignment performs deep copy */
    {
        report.total++;
        stimela::list<int> a({1, 2, 3});
        stimela::list<int> b;
        b = a;
        a.length(1);
        bool ok = (a.length() == 1) && (b.length() == 3) && (b.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 116: Copy assignment performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 116: Copy assignment performs deep copy\033[0m\n");
        }
    }

    /* Test 117: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::list<int> a({5, 10, 15});
        stimela::list<int>* alias = &a;
        a = *alias;
        bool ok = (a.length() == 3) && (a.at(0) == 5) && (a.at(1) == 10) && (a.at(2) == 15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 117: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 117: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 118: Move assignment transfers ownership and resets source */
    {
        report.total++;
        stimela::list<int> a({7, 8, 9});
        stimela::list<int> b({1, 2});
        b = static_cast<stimela::list<int>&&>(a);
        bool ok = (b.length() == 3) && (b.at(0) == 7) && (b.at(2) == 9) && (a.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 118: Move assignment transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 118: Move assignment transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 119: operator+= appends non-empty list in place */
    {
        report.total++;
        stimela::list<int> a({1, 2});
        a += stimela::list<int>({3, 4, 5});
        bool ok = (a.length() == 5) && (a.at(0) == 1) && (a.at(2) == 3) && (a.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 119: operator+= appends non-empty list in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 119: operator+= appends non-empty list in place\033[0m\n");
        }
    }

    /* Test 120: operator+= with empty list leaves target unchanged */
    {
        report.total++;
        stimela::list<int> a({1, 2, 3});
        a += stimela::list<int>();
        bool ok = (a.length() == 3) && (a.at(0) == 1) && (a.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 120: operator+= with empty list leaves target unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 120: operator+= with empty list leaves target unchanged\033[0m\n");
        }
    }

    /* Test 121: operator== returns true for equal lists */
    {
        report.total++;
        stimela::list<int> a({1, 2, 3});
        stimela::list<int> b({1, 2, 3});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 121: operator== returns true for equal lists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 121: operator== returns true for equal lists\033[0m\n");
        }
    }

    /* Test 122: operator== returns false for different elements of same length */
    {
        report.total++;
        stimela::list<int> a({1, 2, 3});
        stimela::list<int> b({1, 2, 4});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 122: operator== returns false for different elements of same length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 122: operator== returns false for different elements of same length\033[0m\n");
        }
    }

    /* Test 123: operator== returns false for lists of different lengths */
    {
        report.total++;
        stimela::list<int> a({1, 2});
        stimela::list<int> b({1, 2, 3});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 123: operator== returns false for lists of different lengths\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 123: operator== returns false for lists of different lengths\033[0m\n");
        }
    }

    /* Test 124: operator== returns true for two empty lists */
    {
        report.total++;
        stimela::list<int> a;
        stimela::list<int> b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 124: operator== returns true for two empty lists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 124: operator== returns true for two empty lists\033[0m\n");
        }
    }

    /* Test 125: operator!= returns true for unequal lists */
    {
        report.total++;
        stimela::list<int> a({1, 2, 3});
        stimela::list<int> b({4, 5, 6});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 125: operator!= returns true for unequal lists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 125: operator!= returns true for unequal lists\033[0m\n");
        }
    }

    /* Test 126: operator!= returns false for equal lists */
    {
        report.total++;
        stimela::list<int> a({10, 20});
        stimela::list<int> b({10, 20});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 126: operator!= returns false for equal lists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 126: operator!= returns false for equal lists\033[0m\n");
        }
    }

    /* Test 127: operator[] reads elements by index */
    {
        report.total++;
        stimela::list<int> l({11, 22, 33});
        bool ok = (l[0] == 11) && (l[1] == 22) && (l[2] == 33);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 127: operator[] reads elements by index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 127: operator[] reads elements by index\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}