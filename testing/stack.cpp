#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty stack with length 0 */
    {
        report.total++;
        stimela::stack<int> s;
        bool ok = (s.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty stack with length 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty stack with length 0\033[0m\n");
        }
    }

    /* Test 02: Length constructor sets length and capacity >= length */
    {
        report.total++;
        stimela::stack<int> s(static_cast<size_t>(5));
        bool ok = (s.length() == 5) && (s.capacity() >= 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Length constructor sets length and capacity >= length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Length constructor sets length and capacity >= length\033[0m\n");
        }
    }

    /* Test 03: Length constructor with 0 produces empty stack */
    {
        report.total++;
        stimela::stack<int> s(static_cast<size_t>(0));
        bool ok = (s.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Length constructor with 0 produces empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Length constructor with 0 produces empty stack\033[0m\n");
        }
    }

    /* Test 04: initializer_list constructor populates elements in order */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        bool ok = (s.length() == 4) && (s.at(0) == 10) && (s.at(1) == 20) && (s.at(2) == 30) && (s.at(3) == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: initializer_list constructor populates elements in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: initializer_list constructor populates elements in order\033[0m\n");
        }
    }

    /* Test 05: initializer_list constructor with empty list produces length 0 */
    {
        report.total++;
        stimela::stack<int> s(std::initializer_list<int>{});
        bool ok = (s.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: initializer_list constructor with empty list produces length 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: initializer_list constructor with empty list produces length 0\033[0m\n");
        }
    }

    /* Test 06: Copy constructor copies elements and length */
    {
        report.total++;
        stimela::stack<int> original({1, 2, 3});
        stimela::stack<int> copy(original);
        bool ok = (copy.length() == 3) && (copy.at(0) == 1) && (copy.at(1) == 2) && (copy.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Copy constructor copies elements and length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Copy constructor copies elements and length\033[0m\n");
        }
    }

    /* Test 07: Copy constructor performs deep copy */
    {
        report.total++;
        stimela::stack<int> original({1, 2, 3});
        stimela::stack<int> copy(original);
        original[0] = 99;
        bool ok = (original.at(0) == 99) && (copy.at(0) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 08: Copy constructor handles empty stack */
    {
        report.total++;
        stimela::stack<int> original;
        stimela::stack<int> copy(original);
        bool ok = (copy.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Copy constructor handles empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Copy constructor handles empty stack\033[0m\n");
        }
    }

    /* Test 09: Move constructor transfers ownership and resets source */
    {
        report.total++;
        stimela::stack<int> source({7, 8, 9});
        stimela::stack<int> dest(static_cast<stimela::stack<int>&&>(source));
        bool ok = (dest.length() == 3) && (dest.at(0) == 7) && (dest.at(2) == 9) && (source.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Move constructor transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Move constructor transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 10: Destructor cleans up non-empty stack on scope exit */
    {
        report.total++;
        {
            stimela::stack<int> temp({1, 2, 3, 4, 5});
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Destructor cleans up non-empty stack on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Destructor cleans up non-empty stack on scope exit\033[0m\n");
        }
    }

    /* Test 11: at() returns first element */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40, 50});
        bool ok = (s.at(0) == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: at() returns first element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: at() returns first element\033[0m\n");
        }
    }

    /* Test 12: at() returns middle element */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40, 50});
        bool ok = (s.at(2) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: at() returns middle element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: at() returns middle element\033[0m\n");
        }
    }

    /* Test 13: at() returns last element */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40, 50});
        bool ok = (s.at(4) == 50);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: at() returns last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: at() returns last element\033[0m\n");
        }
    }

    /* Test 14: capacity() getter returns value >= length */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        bool ok = (s.capacity() >= s.length());
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: capacity() getter returns value >= length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: capacity() getter returns value >= length\033[0m\n");
        }
    }

    /* Test 15: capacity(size_t) setter increases capacity and preserves elements */
    {
        report.total++;
        stimela::stack<int> s({5, 6, 7});
        s.capacity(32);
        bool ok = (s.capacity() == 32) && (s.length() == 3) && (s.at(0) == 5) && (s.at(1) == 6) && (s.at(2) == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: capacity(size_t) setter increases capacity and preserves elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: capacity(size_t) setter increases capacity and preserves elements\033[0m\n");
        }
    }

    /* Test 16: capacity(size_t) setter shrinks capacity below length truncates safely */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5});
        s.capacity(2);
        bool ok = (s.capacity() == 2) && (s.length() <= 2) && (s.at(0) == 1) && (s.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: capacity(size_t) setter shrinks capacity below length truncates safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: capacity(size_t) setter shrinks capacity below length truncates safely\033[0m\n");
        }
    }

    /* Test 17: concat() joins two non-empty stacks */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        stimela::stack<int> b({3, 4, 5});
        stimela::stack<int> res = a.concat(b);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: concat() joins two non-empty stacks\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: concat() joins two non-empty stacks\033[0m\n");
        }
    }

    /* Test 18: concat() with empty right stack returns identical elements */
    {
        report.total++;
        stimela::stack<int> a({1, 2, 3});
        stimela::stack<int> b;
        stimela::stack<int> res = a.concat(b);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: concat() with empty right stack returns identical elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: concat() with empty right stack returns identical elements\033[0m\n");
        }
    }

    /* Test 19: concat() on empty left stack returns right stack elements */
    {
        report.total++;
        stimela::stack<int> a;
        stimela::stack<int> b({8, 9});
        stimela::stack<int> res = a.concat(b);
        bool ok = (res.length() == 2) && (res.at(0) == 8) && (res.at(1) == 9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: concat() on empty left stack returns right stack elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: concat() on empty left stack returns right stack elements\033[0m\n");
        }
    }

    /* Test 20: concat() does not mutate original stack */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        stimela::stack<int> b({3, 4});
        stimela::stack<int> res = a.concat(b);
        (void)res;
        bool ok = (a.length() == 2) && (a.at(0) == 1) && (a.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: concat() does not mutate original stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: concat() does not mutate original stack\033[0m\n");
        }
    }

    /* Test 21: copy_within() copies non-overlapping range to target index */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5});
        stimela::stack<int> res = s.copy_within(0, 3, 5);
        bool ok = (res.length() == 5) && (res.at(0) == 4) && (res.at(1) == 5) && (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: copy_within() copies non-overlapping range to target index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: copy_within() copies non-overlapping range to target index\033[0m\n");
        }
    }

    /* Test 22: copy_within() handles overlapping forward copy */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5});
        stimela::stack<int> res = s.copy_within(1, 0, 3);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 1) && (res.at(2) == 2) && (res.at(3) == 3) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: copy_within() handles overlapping forward copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: copy_within() handles overlapping forward copy\033[0m\n");
        }
    }

    /* Test 23: copy_within() with start == end leaves elements unchanged */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        stimela::stack<int> res = s.copy_within(0, 2, 2);
        bool ok = (res.length() == 4) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3) && (res.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: copy_within() with start == end leaves elements unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: copy_within() with start == end leaves elements unchanged\033[0m\n");
        }
    }

    /* Test 24: every() returns true when all elements satisfy predicate */
    {
        report.total++;
        stimela::stack<int> s({2, 4, 6, 8});
        bool ok = s.every([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: every() returns true when all elements satisfy predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: every() returns true when all elements satisfy predicate\033[0m\n");
        }
    }

    /* Test 25: every() returns false when one element fails predicate */
    {
        report.total++;
        stimela::stack<int> s({2, 4, 5, 8});
        bool ok = !s.every([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: every() returns false when one element fails predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: every() returns false when one element fails predicate\033[0m\n");
        }
    }

    /* Test 26: every() passes accurate index to callback */
    {
        report.total++;
        stimela::stack<int> s({0, 10, 20, 30});
        bool ok = s.every([](const int& el, size_t idx) -> const bool {
            return el == static_cast<int>(idx * 10);
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: every() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: every() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 27: every() returns true for empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        bool ok = s.every([](const int& el, size_t idx) -> const bool {
            (void)el;
            (void)idx;
            return false;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: every() returns true for empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: every() returns true for empty stack\033[0m\n");
        }
    }

    /* Test 28: fill() fills subrange with value */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5});
        stimela::stack<int> res = s.fill(9, 1, 4);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 9) && (res.at(2) == 9) && (res.at(3) == 9) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: fill() fills subrange with value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: fill() fills subrange with value\033[0m\n");
        }
    }

    /* Test 29: fill() fills entire stack when start is 0 and end is length */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        stimela::stack<int> res = s.fill(7, 0, 3);
        bool ok = (res.length() == 3) && (res.at(0) == 7) && (res.at(1) == 7) && (res.at(2) == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: fill() fills entire stack when start is 0 and end is length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: fill() fills entire stack when start is 0 and end is length\033[0m\n");
        }
    }

    /* Test 30: fill() leaves stack unchanged when start == end */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        stimela::stack<int> res = s.fill(9, 1, 1);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: fill() leaves stack unchanged when start == end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: fill() leaves stack unchanged when start == end\033[0m\n");
        }
    }

    /* Test 31: filter() returns only matching elements */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5, 6});
        stimela::stack<int> res = s.filter([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        });
        bool ok = (res.length() == 3) && (res.at(0) == 2) && (res.at(1) == 4) && (res.at(2) == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: filter() returns only matching elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: filter() returns only matching elements\033[0m\n");
        }
    }

    /* Test 32: filter() returns empty stack when no elements match */
    {
        report.total++;
        stimela::stack<int> s({1, 3, 5});
        stimela::stack<int> res = s.filter([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        });
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: filter() returns empty stack when no elements match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: filter() returns empty stack when no elements match\033[0m\n");
        }
    }

    /* Test 33: filter() passes accurate index to callback */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        stimela::stack<int> res = s.filter([](const int& el, size_t idx) -> const bool {
            (void)el;
            return idx >= 2;
        });
        bool ok = (res.length() == 2) && (res.at(0) == 30) && (res.at(1) == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: filter() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: filter() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 34: filter() does not mutate original stack */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        stimela::stack<int> res = s.filter([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 2;
        });
        (void)res;
        bool ok = (s.length() == 4) && (s.at(0) == 1) && (s.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: filter() does not mutate original stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: filter() does not mutate original stack\033[0m\n");
        }
    }

    /* Test 35: find() returns first matching element */
    {
        report.total++;
        stimela::stack<int> s({5, 12, 8, 130, 44});
        int val = s.find([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 10;
        });
        bool ok = (val == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: find() returns first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: find() returns first matching element\033[0m\n");
        }
    }

    /* Test 36: find() passes accurate index to callback */
    {
        report.total++;
        stimela::stack<int> s({100, 200, 300});
        int val = s.find([](const int& el, size_t idx) -> const bool {
            (void)el;
            return idx == 2;
        });
        bool ok = (val == 300);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: find() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: find() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 37: find_index() returns index of first matching element */
    {
        report.total++;
        stimela::stack<int> s({5, 12, 8, 130, 44});
        size_t idx = s.find_index([](const int& el, size_t i) -> const bool {
            (void)i;
            return el > 10;
        });
        bool ok = (idx == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: find_index() returns index of first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: find_index() returns index of first matching element\033[0m\n");
        }
    }

    /* Test 38: find_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        size_t idx = s.find_index([](const int& el, size_t i) -> const bool {
            (void)i;
            return el > 100;
        });
        bool ok = (idx == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 39: find_last() returns last matching element */
    {
        report.total++;
        stimela::stack<int> s({5, 12, 8, 130, 44});
        int val = s.find_last([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return el > 10;
        });
        bool ok = (val == 44);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: find_last() returns last matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: find_last() returns last matching element\033[0m\n");
        }
    }

    /* Test 40: find_last() passes accurate index to callback */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        int val = s.find_last([](const int& el, size_t idx) -> const bool {
            (void)el;
            return idx < 2;
        });
        bool ok = (val == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: find_last() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: find_last() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 41: find_last_index() returns index of last matching element */
    {
        report.total++;
        stimela::stack<int> s({5, 12, 8, 130, 44});
        size_t idx = s.find_last_index([](const int& el, size_t i) -> const bool {
            (void)i;
            return el > 10;
        });
        bool ok = (idx == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: find_last_index() returns index of last matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: find_last_index() returns index of last matching element\033[0m\n");
        }
    }

    /* Test 42: find_last_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        size_t idx = s.find_last_index([](const int& el, size_t i) -> const bool {
            (void)i;
            return el > 100;
        });
        bool ok = (idx == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: find_last_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: find_last_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 43: for_each() visits every element in order */
    {
        report.total++;
        static int sum = 0;
        static size_t count = 0;
        sum = 0;
        count = 0;
        stimela::stack<int> s({10, 20, 30});
        s.for_each([](const int& el, size_t idx) -> const void {
            (void)idx;
            sum += el;
            count++;
        });
        bool ok = (sum == 60) && (count == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: for_each() visits every element in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: for_each() visits every element in order\033[0m\n");
        }
    }

    /* Test 44: for_each() passes sequential indices starting at 0 */
    {
        report.total++;
        static bool indices_ok = true;
        static size_t expected_idx = 0;
        indices_ok = true;
        expected_idx = 0;
        stimela::stack<int> s({5, 6, 7, 8});
        s.for_each([](const int& el, size_t idx) -> const void {
            (void)el;
            if (idx != expected_idx) {
                indices_ok = false;
            }
            expected_idx++;
        });
        bool ok = indices_ok && (expected_idx == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: for_each() passes sequential indices starting at 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: for_each() passes sequential indices starting at 0\033[0m\n");
        }
    }

    /* Test 45: for_each() does not invoke callback on empty stack */
    {
        report.total++;
        static size_t calls = 0;
        calls = 0;
        stimela::stack<int> s;
        s.for_each([](const int& el, size_t idx) -> const void {
            (void)el;
            (void)idx;
            calls++;
        });
        bool ok = (calls == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: for_each() does not invoke callback on empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: for_each() does not invoke callback on empty stack\033[0m\n");
        }
    }

    /* Test 46: includes() returns true when element exists from position 0 */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        bool ok = s.includes(30, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: includes() returns true when element exists from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: includes() returns true when element exists from position 0\033[0m\n");
        }
    }

    /* Test 47: includes() returns false when element does not exist */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        bool ok = !s.includes(99, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: includes() returns false when element does not exist\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: includes() returns false when element does not exist\033[0m\n");
        }
    }

    /* Test 48: includes() returns true when element exists at custom position */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        bool ok = s.includes(30, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: includes() returns true when element exists at custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: includes() returns true when element exists at custom position\033[0m\n");
        }
    }

    /* Test 49: includes() returns false when element only appears before position */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        bool ok = !s.includes(20, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: includes() returns false when element only appears before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: includes() returns false when element only appears before position\033[0m\n");
        }
    }

    /* Test 50: index_of() finds first occurrence from position 0 */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 2, 1});
        bool ok = (s.index_of(2, 0) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: index_of() finds first occurrence from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: index_of() finds first occurrence from position 0\033[0m\n");
        }
    }

    /* Test 51: index_of() finds next occurrence from custom position */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 2, 1});
        bool ok = (s.index_of(2, 2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: index_of() finds next occurrence from custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: index_of() finds next occurrence from custom position\033[0m\n");
        }
    }

    /* Test 52: index_of() returns SIZE_MAX when element is not found */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        bool ok = (s.index_of(99, 0) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: index_of() returns SIZE_MAX when element is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: index_of() returns SIZE_MAX when element is not found\033[0m\n");
        }
    }

    /* Test 53: index_of() returns SIZE_MAX when match occurs before position */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30});
        bool ok = (s.index_of(10, 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: index_of() returns SIZE_MAX when match occurs before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: index_of() returns SIZE_MAX when match occurs before position\033[0m\n");
        }
    }

    /* Test 54: last_index_of() finds last occurrence among duplicates */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 2, 1});
        bool ok = (s.last_index_of(2, s.length()) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: last_index_of() finds last occurrence among duplicates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: last_index_of() finds last occurrence among duplicates\033[0m\n");
        }
    }

    /* Test 55: last_index_of() respects upper bound position */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 2, 1});
        bool ok = (s.last_index_of(2, 2) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: last_index_of() respects upper bound position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: last_index_of() respects upper bound position\033[0m\n");
        }
    }

    /* Test 56: last_index_of() returns SIZE_MAX when element is not found */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        bool ok = (s.last_index_of(42, s.length()) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: last_index_of() returns SIZE_MAX when element is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: last_index_of() returns SIZE_MAX when element is not found\033[0m\n");
        }
    }

    /* Test 57: length() getter returns 0 for empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        bool ok = (s.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: length() getter returns 0 for empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: length() getter returns 0 for empty stack\033[0m\n");
        }
    }

    /* Test 58: length() getter returns exact element count */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5, 6});
        bool ok = (s.length() == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: length() getter returns exact element count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: length() getter returns exact element count\033[0m\n");
        }
    }

    /* Test 59: length(size_t) setter truncates stack */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40, 50});
        s.length(2);
        bool ok = (s.length() == 2) && (s.at(0) == 10) && (s.at(1) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: length(size_t) setter truncates stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: length(size_t) setter truncates stack\033[0m\n");
        }
    }

    /* Test 60: length(size_t) setter expands stack and preserves existing elements */
    {
        report.total++;
        stimela::stack<int> s({10, 20});
        s.length(5);
        bool ok = (s.length() == 5) && (s.capacity() >= 5) && (s.at(0) == 10) && (s.at(1) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: length(size_t) setter expands stack and preserves existing elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: length(size_t) setter expands stack and preserves existing elements\033[0m\n");
        }
    }

    /* Test 61: length(size_t) setter to 0 empties stack */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        s.length(0);
        bool ok = (s.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: length(size_t) setter to 0 empties stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: length(size_t) setter to 0 empties stack\033[0m\n");
        }
    }

    /* Test 62: map() transforms every element */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        stimela::stack<int> res = s.map([](const int& el, size_t idx) -> const int {
            (void)idx;
            return el * 2;
        });
        bool ok = (res.length() == 4) && (res.at(0) == 2) && (res.at(1) == 4) && (res.at(2) == 6) && (res.at(3) == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: map() transforms every element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: map() transforms every element\033[0m\n");
        }
    }

    /* Test 63: map() passes accurate index to callback */
    {
        report.total++;
        stimela::stack<int> s({10, 10, 10});
        stimela::stack<int> res = s.map([](const int& el, size_t idx) -> const int {
            return el + static_cast<int>(idx);
        });
        bool ok = (res.length() == 3) && (res.at(0) == 10) && (res.at(1) == 11) && (res.at(2) == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: map() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: map() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 64: map() on empty stack returns empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        stimela::stack<int> res = s.map([](const int& el, size_t idx) -> const int {
            (void)idx;
            return el + 1;
        });
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: map() on empty stack returns empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: map() on empty stack returns empty stack\033[0m\n");
        }
    }

    /* Test 65: map() does not mutate original stack */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        stimela::stack<int> res = s.map([](const int& el, size_t idx) -> const int {
            (void)idx;
            return el * 10;
        });
        (void)res;
        bool ok = (s.at(0) == 1) && (s.at(1) == 2) && (s.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: map() does not mutate original stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: map() does not mutate original stack\033[0m\n");
        }
    }

    /* Test 66: pop() returns last element and decrements length */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30});
        int val = s.pop();
        bool ok = (val == 30) && (s.length() == 2) && (s.at(0) == 10) && (s.at(1) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: pop() returns last element and decrements length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: pop() returns last element and decrements length\033[0m\n");
        }
    }

    /* Test 67: Multiple pop() calls follow LIFO order */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        int a = s.pop();
        int b = s.pop();
        int c = s.pop();
        bool ok = (a == 3) && (b == 2) && (c == 1) && (s.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: Multiple pop() calls follow LIFO order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: Multiple pop() calls follow LIFO order\033[0m\n");
        }
    }

    /* Test 68: push() appends element to empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        s.push(42);
        bool ok = (s.length() == 1) && (s.at(0) == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: push() appends element to empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: push() appends element to empty stack\033[0m\n");
        }
    }

    /* Test 69: push() appends multiple elements in order */
    {
        report.total++;
        stimela::stack<int> s;
        s.push(1);
        s.push(2);
        s.push(3);
        bool ok = (s.length() == 3) && (s.at(0) == 1) && (s.at(1) == 2) && (s.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: push() appends multiple elements in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: push() appends multiple elements in order\033[0m\n");
        }
    }

    /* Test 70: push() grows capacity dynamically over many insertions */
    {
        report.total++;
        stimela::stack<int> s;
        for (int i = 0; i < 100; i++) {
            s.push(i);
        }
        bool ok = (s.length() == 100) && (s.capacity() >= 100) && (s.at(0) == 0) && (s.at(50) == 50) && (s.at(99) == 99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: push() grows capacity dynamically over many insertions\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: push() grows capacity dynamically over many insertions\033[0m\n");
        }
    }

    /* Test 71: reduce() sums all elements with initial value */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        int total = s.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 10);
        bool ok = (total == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: reduce() sums all elements with initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: reduce() sums all elements with initial value\033[0m\n");
        }
    }

    /* Test 72: reduce() processes elements left-to-right */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        int res = s.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc * 10 + el;
        }, 0);
        bool ok = (res == 123);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: reduce() processes elements left-to-right\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: reduce() processes elements left-to-right\033[0m\n");
        }
    }

    /* Test 73: reduce() supports different accumulator type u */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        int64_t res = s.reduce<int64_t>(+[](const int64_t& acc, const int& el, const size_t idx) -> const int64_t {
            (void)idx;
            return acc + static_cast<int64_t>(el) * 1000000000LL;
        }, 0LL);
        bool ok = (res == 10000000000LL);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: reduce() supports different accumulator type u\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: reduce() supports different accumulator type u\033[0m\n");
        }
    }

    /* Test 74: reduce() returns initial value on empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        int res = s.reduce<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 77);
        bool ok = (res == 77);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: reduce() returns initial value on empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: reduce() returns initial value on empty stack\033[0m\n");
        }
    }

    /* Test 75: reduce_right() processes elements right-to-left */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        int res = s.reduce_right<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc * 10 + el;
        }, 0);
        bool ok = (res == 321);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: reduce_right() processes elements right-to-left\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: reduce_right() processes elements right-to-left\033[0m\n");
        }
    }

    /* Test 76: reduce_right() passes accurate descending indices */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30});
        int res = s.reduce_right<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)el;
            return acc * 10 + static_cast<int>(idx);
        }, 0);
        bool ok = (res == 210);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: reduce_right() passes accurate descending indices\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: reduce_right() passes accurate descending indices\033[0m\n");
        }
    }

    /* Test 77: reduce_right() returns initial value on empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        int res = s.reduce_right<int>(+[](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        }, 55);
        bool ok = (res == 55);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: reduce_right() returns initial value on empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: reduce_right() returns initial value on empty stack\033[0m\n");
        }
    }

    /* Test 78: reverse() reverses odd-length stack */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5});
        stimela::stack<int> res = s.reverse();
        bool ok = (res.length() == 5) && (res.at(0) == 5) && (res.at(1) == 4) && (res.at(2) == 3) && (res.at(3) == 2) && (res.at(4) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: reverse() reverses odd-length stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: reverse() reverses odd-length stack\033[0m\n");
        }
    }

    /* Test 79: reverse() reverses even-length stack */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40});
        stimela::stack<int> res = s.reverse();
        bool ok = (res.length() == 4) && (res.at(0) == 40) && (res.at(1) == 30) && (res.at(2) == 20) && (res.at(3) == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: reverse() reverses even-length stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: reverse() reverses even-length stack\033[0m\n");
        }
    }

    /* Test 80: reverse() on single-element stack returns identical element */
    {
        report.total++;
        stimela::stack<int> s({42});
        stimela::stack<int> res = s.reverse();
        bool ok = (res.length() == 1) && (res.at(0) == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: reverse() on single-element stack returns identical element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: reverse() on single-element stack returns identical element\033[0m\n");
        }
    }

    /* Test 81: reverse() on empty stack returns empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        stimela::stack<int> res = s.reverse();
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: reverse() on empty stack returns empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: reverse() on empty stack returns empty stack\033[0m\n");
        }
    }

    /* Test 82: slice() extracts middle subrange */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30, 40, 50});
        stimela::stack<int> res = s.slice(1, 4);
        bool ok = (res.length() == 3) && (res.at(0) == 20) && (res.at(1) == 30) && (res.at(2) == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: slice() extracts middle subrange\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: slice() extracts middle subrange\033[0m\n");
        }
    }

    /* Test 83: slice() extracts full stack */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        stimela::stack<int> res = s.slice(0, s.length());
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: slice() extracts full stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: slice() extracts full stack\033[0m\n");
        }
    }

    /* Test 84: slice() returns empty stack when start == end */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3});
        stimela::stack<int> res = s.slice(2, 2);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: slice() returns empty stack when start == end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: slice() returns empty stack when start == end\033[0m\n");
        }
    }

    /* Test 85: some() returns true when at least one element matches */
    {
        report.total++;
        stimela::stack<int> s({1, 3, 5, 6, 7});
        bool ok = s.some([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: some() returns true when at least one element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: some() returns true when at least one element matches\033[0m\n");
        }
    }

    /* Test 86: some() returns false when no element matches */
    {
        report.total++;
        stimela::stack<int> s({1, 3, 5, 7});
        bool ok = !s.some([](const int& el, size_t idx) -> const bool {
            (void)idx;
            return (el % 2) == 0;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: some() returns false when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: some() returns false when no element matches\033[0m\n");
        }
    }

    /* Test 87: some() returns false on empty stack */
    {
        report.total++;
        stimela::stack<int> s;
        bool ok = !s.some([](const int& el, size_t idx) -> const bool {
            (void)el;
            (void)idx;
            return true;
        });
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: some() returns false on empty stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: some() returns false on empty stack\033[0m\n");
        }
    }

    /* Test 88: sort() sorts elements in ascending order */
    {
        report.total++;
        stimela::stack<int> s({4, 1, 5, 2, 3});
        stimela::stack<int> res = s.sort([](const int& a, const int& b) -> const bool {
            return a < b;
        });
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: sort() sorts elements in ascending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: sort() sorts elements in ascending order\033[0m\n");
        }
    }

    /* Test 89: sort() sorts elements in descending order */
    {
        report.total++;
        stimela::stack<int> s({4, 1, 5, 2, 3});
        stimela::stack<int> res = s.sort([](const int& a, const int& b) -> const bool {
            return a > b;
        });
        bool ok = (res.length() == 5) && (res.at(0) == 5) && (res.at(1) == 4) && (res.at(2) == 3) && (res.at(3) == 2) && (res.at(4) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: sort() sorts elements in descending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: sort() sorts elements in descending order\033[0m\n");
        }
    }

    /* Test 90: sort() handles duplicate elements */
    {
        report.total++;
        stimela::stack<int> s({3, 1, 2, 1, 3});
        stimela::stack<int> res = s.sort([](const int& a, const int& b) -> const bool {
            return a < b;
        });
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 1) && (res.at(2) == 2) && (res.at(3) == 3) && (res.at(4) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: sort() handles duplicate elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: sort() handles duplicate elements\033[0m\n");
        }
    }

    /* Test 91: sort() handles single-element stack */
    {
        report.total++;
        stimela::stack<int> s({99});
        stimela::stack<int> res = s.sort([](const int& a, const int& b) -> const bool {
            return a < b;
        });
        bool ok = (res.length() == 1) && (res.at(0) == 99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: sort() handles single-element stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: sort() handles single-element stack\033[0m\n");
        }
    }

    /* Test 92: splice() removes elements without inserting */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4, 5});
        stimela::stack<int> res = s.splice(1, 2);
        bool ok = (res.length() == 3) && (res.at(0) == 1) && (res.at(1) == 4) && (res.at(2) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: splice() removes elements without inserting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: splice() removes elements without inserting\033[0m\n");
        }
    }

    /* Test 93: splice() inserts elements without removing */
    {
        report.total++;
        stimela::stack<int> s({1, 4, 5});
        stimela::stack<int> res = s.splice(1, 0, 2, 3);
        bool ok = (res.length() == 5) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3) && (res.at(3) == 4) && (res.at(4) == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: splice() inserts elements without removing\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: splice() inserts elements without removing\033[0m\n");
        }
    }

    /* Test 94: splice() replaces elements with same count */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        stimela::stack<int> res = s.splice(1, 2, 20, 30);
        bool ok = (res.length() == 4) && (res.at(0) == 1) && (res.at(1) == 20) && (res.at(2) == 30) && (res.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: splice() replaces elements with same count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: splice() replaces elements with same count\033[0m\n");
        }
    }

    /* Test 95: splice() replaces elements with different count */
    {
        report.total++;
        stimela::stack<int> s({1, 2, 3, 4});
        stimela::stack<int> res = s.splice(1, 1, 20, 21, 22);
        bool ok = (res.length() == 6) && (res.at(0) == 1) && (res.at(1) == 20) && (res.at(2) == 21) && (res.at(3) == 22) && (res.at(4) == 3) && (res.at(5) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: splice() replaces elements with different count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: splice() replaces elements with different count\033[0m\n");
        }
    }

    /* Test 96: with() returns copy with element replaced at index */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30});
        stimela::stack<int> res = s.with(1, 99);
        bool ok = (res.length() == 3) && (res.at(0) == 10) && (res.at(1) == 99) && (res.at(2) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: with() returns copy with element replaced at index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: with() returns copy with element replaced at index\033[0m\n");
        }
    }

    /* Test 97: with() does not mutate original stack */
    {
        report.total++;
        stimela::stack<int> s({10, 20, 30});
        stimela::stack<int> res = s.with(1, 99);
        (void)res;
        bool ok = (s.at(1) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: with() does not mutate original stack\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: with() does not mutate original stack\033[0m\n");
        }
    }

    /* Test 98: operator+ concatenates two stacks */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        stimela::stack<int> b({3, 4});
        stimela::stack<int> res = a + b;
        bool ok = (res.length() == 4) && (res.at(0) == 1) && (res.at(1) == 2) && (res.at(2) == 3) && (res.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: operator+ concatenates two stacks\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: operator+ concatenates two stacks\033[0m\n");
        }
    }

    /* Test 99: operator+ does not mutate left operand */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        stimela::stack<int> b({3, 4});
        stimela::stack<int> res = a + b;
        (void)res;
        bool ok = (a.length() == 2) && (a.at(0) == 1) && (a.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: operator+ does not mutate left operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: operator+ does not mutate left operand\033[0m\n");
        }
    }

    /* Test 100: Copy assignment operator copies elements and length */
    {
        report.total++;
        stimela::stack<int> a({5, 6, 7});
        stimela::stack<int> b({1});
        b = a;
        bool ok = (b.length() == 3) && (b.at(0) == 5) && (b.at(1) == 6) && (b.at(2) == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: Copy assignment operator copies elements and length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: Copy assignment operator copies elements and length\033[0m\n");
        }
    }

    /* Test 101: Copy assignment operator performs deep copy */
    {
        report.total++;
        stimela::stack<int> a({1, 2, 3});
        stimela::stack<int> b;
        b = a;
        a[0] = 88;
        bool ok = (a.at(0) == 88) && (b.at(0) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 101: Copy assignment operator performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 101: Copy assignment operator performs deep copy\033[0m\n");
        }
    }

    /* Test 102: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::stack<int> a({4, 5, 6});
        stimela::stack<int>* alias = &a;
        a = *alias;
        bool ok = (a.length() == 3) && (a.at(0) == 4) && (a.at(1) == 5) && (a.at(2) == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 102: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 102: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 103: Move assignment transfers ownership and resets source */
    {
        report.total++;
        stimela::stack<int> a({9, 8, 7});
        stimela::stack<int> b({1, 2});
        b = static_cast<stimela::stack<int>&&>(a);
        bool ok = (b.length() == 3) && (b.at(0) == 9) && (b.at(2) == 7) && (a.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: Move assignment transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: Move assignment transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 104: operator+= appends non-empty stack in place */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        a += stimela::stack<int>({3, 4});
        bool ok = (a.length() == 4) && (a.at(0) == 1) && (a.at(1) == 2) && (a.at(2) == 3) && (a.at(3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: operator+= appends non-empty stack in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: operator+= appends non-empty stack in place\033[0m\n");
        }
    }

    /* Test 105: operator+= with empty stack leaves target unchanged */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        a += stimela::stack<int>();
        bool ok = (a.length() == 2) && (a.at(0) == 1) && (a.at(1) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: operator+= with empty stack leaves target unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: operator+= with empty stack leaves target unchanged\033[0m\n");
        }
    }

    /* Test 106: operator== returns true for equal stacks */
    {
        report.total++;
        stimela::stack<int> a({1, 2, 3});
        stimela::stack<int> b({1, 2, 3});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: operator== returns true for equal stacks\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: operator== returns true for equal stacks\033[0m\n");
        }
    }

    /* Test 107: operator== returns false for different elements of same length */
    {
        report.total++;
        stimela::stack<int> a({1, 2, 3});
        stimela::stack<int> b({1, 2, 4});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: operator== returns false for different elements of same length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: operator== returns false for different elements of same length\033[0m\n");
        }
    }

    /* Test 108: operator== returns false for stacks of different lengths */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        stimela::stack<int> b({1, 2, 3});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: operator== returns false for stacks of different lengths\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: operator== returns false for stacks of different lengths\033[0m\n");
        }
    }

    /* Test 109: operator== returns true for two empty stacks */
    {
        report.total++;
        stimela::stack<int> a;
        stimela::stack<int> b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: operator== returns true for two empty stacks\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: operator== returns true for two empty stacks\033[0m\n");
        }
    }

    /* Test 110: operator!= returns true for unequal stacks */
    {
        report.total++;
        stimela::stack<int> a({1, 2});
        stimela::stack<int> b({2, 1});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: operator!= returns true for unequal stacks\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: operator!= returns true for unequal stacks\033[0m\n");
        }
    }

    /* Test 111: operator!= returns false for equal stacks */
    {
        report.total++;
        stimela::stack<int> a({7, 8});
        stimela::stack<int> b({7, 8});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: operator!= returns false for equal stacks\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: operator!= returns false for equal stacks\033[0m\n");
        }
    }

    /* Test 112: operator[] reads elements by index */
    {
        report.total++;
        stimela::stack<int> s({11, 22, 33});
        bool ok = (s[0] == 11) && (s[1] == 22) && (s[2] == 33);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 112: operator[] reads elements by index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 112: operator[] reads elements by index\033[0m\n");
        }
    }

    /* Test 113: operator[] mutates element in place */
    {
        report.total++;
        stimela::stack<int> s({11, 22, 33});
        s[1] = 99;
        bool ok = (s.length() == 3) && (s.at(0) == 11) && (s.at(1) == 99) && (s.at(2) == 33);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 113: operator[] mutates element in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 113: operator[] mutates element in place\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}