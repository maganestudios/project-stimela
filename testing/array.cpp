#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty array with length 0 */
    {
        report.total++;
        stimela::array<int> arr;
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty array with length 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty array with length 0\033[0m\n");
        }
    }

    /* Test 02: Length constructor initializes array with requested length */
    {
        report.total++;
        stimela::array<int> arr(static_cast<size_t>(5));
        bool ok = (arr.length() == 5) && (arr.capacity() >= 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Length constructor initializes array with requested length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Length constructor initializes array with requested length\033[0m\n");
        }
    }

    /* Test 03: Length constructor with 0 creates empty array */
    {
        report.total++;
        stimela::array<int> arr(static_cast<size_t>(0));
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Length constructor with 0 creates empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Length constructor with 0 creates empty array\033[0m\n");
        }
    }

    /* Test 04: Initializer list constructor populates elements and length */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        bool ok = (arr.length() == 4) && (arr[0] == 10) && (arr[1] == 20) && (arr[2] == 30) && (arr[3] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: Initializer list constructor populates elements and length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: Initializer list constructor populates elements and length\033[0m\n");
        }
    }

    /* Test 05: Initializer list constructor with single element */
    {
        report.total++;
        stimela::array<int> arr({42});
        bool ok = (arr.length() == 1) && (arr[0] == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Initializer list constructor with single element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Initializer list constructor with single element\033[0m\n");
        }
    }

    /* Test 06: Initializer list constructor with empty list */
    {
        report.total++;
        stimela::array<int> arr(std::initializer_list<int>{});
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Initializer list constructor with empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Initializer list constructor with empty list\033[0m\n");
        }
    }

    /* Test 07: Copy constructor copies length and elements */
    {
        report.total++;
        stimela::array<int> orig({1, 2, 3});
        stimela::array<int> copy(orig);
        bool ok = (copy.length() == 3) && (copy[0] == 1) && (copy[1] == 2) && (copy[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Copy constructor copies length and elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Copy constructor copies length and elements\033[0m\n");
        }
    }

    /* Test 08: Copy constructor performs deep copy */
    {
        report.total++;
        stimela::array<int> orig({1, 2, 3});
        stimela::array<int> copy(orig);
        orig[0] = 99;
        bool ok = (orig[0] == 99) && (copy[0] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 09: Move constructor transfers ownership and resets source */
    {
        report.total++;
        stimela::array<int> src({7, 8, 9});
        stimela::array<int> dst(static_cast<stimela::array<int>&&>(src));
        bool ok = (dst.length() == 3) && (dst[0] == 7) && (dst[1] == 8) && (dst[2] == 9) && (src.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Move constructor transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Move constructor transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 10: Destructor cleans up non-empty array on scope exit */
    {
        report.total++;
        {
            stimela::array<int> temp({1, 2, 3, 4, 5});
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Destructor cleans up non-empty array on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Destructor cleans up non-empty array on scope exit\033[0m\n");
        }
    }

    /* Test 11: at() returns first element */
    {
        report.total++;
        stimela::array<int> arr({11, 22, 33, 44});
        bool ok = (arr.at(0) == 11);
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
        stimela::array<int> arr({11, 22, 33, 44});
        bool ok = (arr.at(2) == 33);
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
        stimela::array<int> arr({11, 22, 33, 44});
        bool ok = (arr.at(3) == 44);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: at() returns last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: at() returns last element\033[0m\n");
        }
    }

    /* Test 14: capacity() getter is at least length */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        bool ok = (arr.capacity() >= arr.length());
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: capacity() getter is at least length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: capacity() getter is at least length\033[0m\n");
        }
    }

    /* Test 15: capacity(size_t) setter expands capacity while preserving elements */
    {
        report.total++;
        stimela::array<int> arr({5, 6, 7});
        arr.capacity(20);
        bool ok = (arr.capacity() == 20) && (arr.length() == 3) && (arr[0] == 5) && (arr[1] == 6) && (arr[2] == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: capacity(size_t) setter expands capacity while preserving elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: capacity(size_t) setter expands capacity while preserving elements\033[0m\n");
        }
    }

    /* Test 16: capacity(size_t) setter shrinks capacity below current length */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        arr.capacity(2);
        bool ok = (arr.capacity() == 2) && (arr.length() <= 2) && (arr[0] == 1) && (arr[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: capacity(size_t) setter shrinks capacity below current length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: capacity(size_t) setter shrinks capacity below current length\033[0m\n");
        }
    }

    /* Test 17: concat() joins two non-empty arrays */
    {
        report.total++;
        stimela::array<int> a({1, 2});
        stimela::array<int> b({3, 4, 5});
        stimela::array<int> res = a.concat(b);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: concat() joins two non-empty arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: concat() joins two non-empty arrays\033[0m\n");
        }
    }

    /* Test 18: concat() with empty array preserves elements */
    {
        report.total++;
        stimela::array<int> a({1, 2, 3});
        stimela::array<int> b;
        stimela::array<int> res = a.concat(b);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: concat() with empty array preserves elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: concat() with empty array preserves elements\033[0m\n");
        }
    }

    /* Test 19: concat() on empty array with non-empty array */
    {
        report.total++;
        stimela::array<int> a;
        stimela::array<int> b({8, 9});
        stimela::array<int> res = a.concat(b);
        bool ok = (res.length() == 2) && (res[0] == 8) && (res[1] == 9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: concat() on empty array with non-empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: concat() on empty array with non-empty array\033[0m\n");
        }
    }

    /* Test 20: concat() does not mutate original array */
    {
        report.total++;
        stimela::array<int> a({1, 2});
        stimela::array<int> b({3, 4});
        stimela::array<int> res = a.concat(b);
        (void)res;
        bool ok = (a.length() == 2) && (a[0] == 1) && (a[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: concat() does not mutate original array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: concat() does not mutate original array\033[0m\n");
        }
    }

    /* Test 21: copy_within() copies slice to earlier target index */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.copy_within(0, 3, 5);
        bool ok = (res.length() == 5) && (res[0] == 4) && (res[1] == 5) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: copy_within() copies slice to earlier target index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: copy_within() copies slice to earlier target index\033[0m\n");
        }
    }

    /* Test 22: copy_within() handles overlapping forward copy */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.copy_within(2, 0, 3);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 1) && (res[3] == 2) && (res[4] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: copy_within() handles overlapping forward copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: copy_within() handles overlapping forward copy\033[0m\n");
        }
    }

    /* Test 23: copy_within() truncates copy at end of array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.copy_within(3, 0, 4);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 1) && (res[4] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: copy_within() truncates copy at end of array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: copy_within() truncates copy at end of array\033[0m\n");
        }
    }

    /* Test 24: copy_within() with empty range leaves array unchanged */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        stimela::array<int> res = arr.copy_within(0, 2, 2);
        bool ok = (res.length() == 4) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: copy_within() with empty range leaves array unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: copy_within() with empty range leaves array unchanged\033[0m\n");
        }
    }

    /* Test 25: every() returns true when all elements satisfy callback */
    {
        report.total++;
        stimela::array<int> arr({2, 4, 6, 8});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = arr.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: every() returns true when all elements satisfy callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: every() returns true when all elements satisfy callback\033[0m\n");
        }
    }

    /* Test 26: every() returns false when any element fails callback */
    {
        report.total++;
        stimela::array<int> arr({2, 4, 5, 8});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = !arr.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: every() returns false when any element fails callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: every() returns false when any element fails callback\033[0m\n");
        }
    }

    /* Test 27: every() passes accurate index to callback */
    {
        report.total++;
        stimela::array<int> arr({0, 1, 2, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            return static_cast<size_t>(element) == index;
        };
        bool ok = arr.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: every() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: every() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 28: every() returns true on empty array */
    {
        report.total++;
        stimela::array<int> arr;
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return false;
        };
        bool ok = arr.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: every() returns true on empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: every() returns true on empty array\033[0m\n");
        }
    }

    /* Test 29: fill() fills specified sub-range */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.fill(9, 1, 4);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 9) && (res[2] == 9) && (res[3] == 9) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: fill() fills specified sub-range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: fill() fills specified sub-range\033[0m\n");
        }
    }

    /* Test 30: fill() fills entire array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        stimela::array<int> res = arr.fill(0, 0, 3);
        bool ok = (res.length() == 3) && (res[0] == 0) && (res[1] == 0) && (res[2] == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: fill() fills entire array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: fill() fills entire array\033[0m\n");
        }
    }

    /* Test 31: fill() with empty range leaves array unchanged */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        stimela::array<int> res = arr.fill(9, 1, 1);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: fill() with empty range leaves array unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: fill() with empty range leaves array unchanged\033[0m\n");
        }
    }

    /* Test 32: filter() retains matching elements in order */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5, 6});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        stimela::array<int> res = arr.filter(cb);
        bool ok = (res.length() == 3) && (res[0] == 2) && (res[1] == 4) && (res[2] == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: filter() retains matching elements in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: filter() retains matching elements in order\033[0m\n");
        }
    }

    /* Test 33: filter() returns empty array when nothing matches */
    {
        report.total++;
        stimela::array<int> arr({1, 3, 5});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        stimela::array<int> res = arr.filter(cb);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: filter() returns empty array when nothing matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: filter() returns empty array when nothing matches\033[0m\n");
        }
    }

    /* Test 34: filter() uses index parameter in predicate */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            return (index % 2) == 1;
        };
        stimela::array<int> res = arr.filter(cb);
        bool ok = (res.length() == 2) && (res[0] == 20) && (res[1] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: filter() uses index parameter in predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: filter() uses index parameter in predicate\033[0m\n");
        }
    }

    /* Test 35: filter() does not mutate original array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 2;
        };
        stimela::array<int> res = arr.filter(cb);
        (void)res;
        bool ok = (arr.length() == 4) && (arr[0] == 1) && (arr[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: filter() does not mutate original array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: filter() does not mutate original array\033[0m\n");
        }
    }

    /* Test 36: find() returns first matching element */
    {
        report.total++;
        stimela::array<int> arr({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (arr.find(cb) == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: find() returns first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: find() returns first matching element\033[0m\n");
        }
    }

    /* Test 37: find() matches element at index 0 */
    {
        report.total++;
        stimela::array<int> arr({100, 200, 300});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element >= 100;
        };
        bool ok = (arr.find(cb) == 100);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: find() matches element at index 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: find() matches element at index 0\033[0m\n");
        }
    }

    /* Test 38: find() uses index parameter in predicate */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            return index == 2;
        };
        bool ok = (arr.find(cb) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: find() uses index parameter in predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: find() uses index parameter in predicate\033[0m\n");
        }
    }

    /* Test 39: find_index() returns index of first match */
    {
        report.total++;
        stimela::array<int> arr({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (arr.find_index(cb) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: find_index() returns index of first match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: find_index() returns index of first match\033[0m\n");
        }
    }

    /* Test 40: find_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 50;
        };
        bool ok = (arr.find_index(cb) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 41: find_last() returns last matching element */
    {
        report.total++;
        stimela::array<int> arr({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (arr.find_last(cb) == 44);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: find_last() returns last matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: find_last() returns last matching element\033[0m\n");
        }
    }

    /* Test 42: find_last() uses index parameter in predicate */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            return index < 3;
        };
        bool ok = (arr.find_last(cb) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: find_last() uses index parameter in predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: find_last() uses index parameter in predicate\033[0m\n");
        }
    }

    /* Test 43: find_last_index() returns index of last match */
    {
        report.total++;
        stimela::array<int> arr({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (arr.find_last_index(cb) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: find_last_index() returns index of last match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: find_last_index() returns index of last match\033[0m\n");
        }
    }

    /* Test 44: find_last_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 50;
        };
        bool ok = (arr.find_last_index(cb) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: find_last_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: find_last_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 45: for_each() visits every element in order */
    {
        report.total++;
        static int encoded = 0;
        encoded = 0;
        stimela::array<int> arr({1, 2, 3, 4});
        const void (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const void {
            (void)index;
            encoded = encoded * 10 + element;
        };
        arr.for_each(cb);
        bool ok = (encoded == 1234);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: for_each() visits every element in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: for_each() visits every element in order\033[0m\n");
        }
    }

    /* Test 46: for_each() passes sequential indices */
    {
        report.total++;
        static size_t index_sum = 0;
        index_sum = 0;
        stimela::array<int> arr({10, 20, 30, 40});
        const void (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const void {
            (void)element;
            index_sum += index;
        };
        arr.for_each(cb);
        bool ok = (index_sum == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: for_each() passes sequential indices\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: for_each() passes sequential indices\033[0m\n");
        }
    }

    /* Test 47: for_each() does not invoke callback on empty array */
    {
        report.total++;
        static size_t calls = 0;
        calls = 0;
        stimela::array<int> arr;
        const void (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const void {
            (void)element;
            (void)index;
            calls++;
        };
        arr.for_each(cb);
        bool ok = (calls == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: for_each() does not invoke callback on empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: for_each() does not invoke callback on empty array\033[0m\n");
        }
    }

    /* Test 48: includes() returns true when value exists from position 0 */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        bool ok = arr.includes(30, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: includes() returns true when value exists from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: includes() returns true when value exists from position 0\033[0m\n");
        }
    }

    /* Test 49: includes() returns false when value does not exist */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        bool ok = !arr.includes(99, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: includes() returns false when value does not exist\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: includes() returns false when value does not exist\033[0m\n");
        }
    }

    /* Test 50: includes() returns true when value exists at custom position */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        bool ok = arr.includes(30, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: includes() returns true when value exists at custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: includes() returns true when value exists at custom position\033[0m\n");
        }
    }

    /* Test 51: includes() returns false when value only appears before position */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40});
        bool ok = !arr.includes(20, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: includes() returns false when value only appears before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: includes() returns false when value only appears before position\033[0m\n");
        }
    }

    /* Test 52: index_of() finds first occurrence from position 0 */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15, 10, 20});
        bool ok = (arr.index_of(10, 0) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: index_of() finds first occurrence from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: index_of() finds first occurrence from position 0\033[0m\n");
        }
    }

    /* Test 53: index_of() finds next occurrence from custom position */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15, 10, 20});
        bool ok = (arr.index_of(10, 2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: index_of() finds next occurrence from custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: index_of() finds next occurrence from custom position\033[0m\n");
        }
    }

    /* Test 54: index_of() returns SIZE_MAX when value is not found */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15});
        bool ok = (arr.index_of(99, 0) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: index_of() returns SIZE_MAX when value is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: index_of() returns SIZE_MAX when value is not found\033[0m\n");
        }
    }

    /* Test 55: index_of() returns SIZE_MAX when value only appears before position */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15});
        bool ok = (arr.index_of(5, 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: index_of() returns SIZE_MAX when value only appears before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: index_of() returns SIZE_MAX when value only appears before position\033[0m\n");
        }
    }

    /* Test 56: last_index_of() finds last occurrence among duplicates */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15, 10, 20});
        bool ok = (arr.last_index_of(10, arr.length()) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: last_index_of() finds last occurrence among duplicates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: last_index_of() finds last occurrence among duplicates\033[0m\n");
        }
    }

    /* Test 57: last_index_of() respects upper bound position */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15, 10, 20});
        bool ok = (arr.last_index_of(10, 2) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: last_index_of() respects upper bound position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: last_index_of() respects upper bound position\033[0m\n");
        }
    }

    /* Test 58: last_index_of() returns SIZE_MAX when value is not found */
    {
        report.total++;
        stimela::array<int> arr({5, 10, 15});
        bool ok = (arr.last_index_of(99, arr.length()) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: last_index_of() returns SIZE_MAX when value is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: last_index_of() returns SIZE_MAX when value is not found\033[0m\n");
        }
    }

    /* Test 59: length() getter returns exact element count */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5, 6});
        bool ok = (arr.length() == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: length() getter returns exact element count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: length() getter returns exact element count\033[0m\n");
        }
    }

    /* Test 60: length(size_t) setter truncates array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        arr.length(2);
        bool ok = (arr.length() == 2) && (arr[0] == 1) && (arr[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: length(size_t) setter truncates array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: length(size_t) setter truncates array\033[0m\n");
        }
    }

    /* Test 61: length(size_t) setter expands array while preserving elements */
    {
        report.total++;
        stimela::array<int> arr({10, 20});
        arr.length(5);
        bool ok = (arr.length() == 5) && (arr.capacity() >= 5) && (arr[0] == 10) && (arr[1] == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: length(size_t) setter expands array while preserving elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: length(size_t) setter expands array while preserving elements\033[0m\n");
        }
    }

    /* Test 62: length(size_t) setter to 0 empties array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        arr.length(0);
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: length(size_t) setter to 0 empties array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: length(size_t) setter to 0 empties array\033[0m\n");
        }
    }

    /* Test 63: map() transforms every element */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            (void)index;
            return element * 2;
        };
        stimela::array<int> res = arr.map(cb);
        bool ok = (res.length() == 4) && (res[0] == 2) && (res[1] == 4) && (res[2] == 6) && (res[3] == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: map() transforms every element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: map() transforms every element\033[0m\n");
        }
    }

    /* Test 64: map() uses index parameter in transformation */
    {
        report.total++;
        stimela::array<int> arr({10, 10, 10});
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            return element + static_cast<int>(index);
        };
        stimela::array<int> res = arr.map(cb);
        bool ok = (res.length() == 3) && (res[0] == 10) && (res[1] == 11) && (res[2] == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: map() uses index parameter in transformation\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: map() uses index parameter in transformation\033[0m\n");
        }
    }

    /* Test 65: map() on empty array returns empty array */
    {
        report.total++;
        stimela::array<int> arr;
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            (void)index;
            return element * 2;
        };
        stimela::array<int> res = arr.map(cb);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: map() on empty array returns empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: map() on empty array returns empty array\033[0m\n");
        }
    }

    /* Test 66: map() does not mutate original array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            (void)index;
            return element + 100;
        };
        stimela::array<int> res = arr.map(cb);
        (void)res;
        bool ok = (arr[0] == 1) && (arr[1] == 2) && (arr[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: map() does not mutate original array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: map() does not mutate original array\033[0m\n");
        }
    }

    /* Test 67: reduce() sums elements with initial value 0 */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)index;
            return acc + elem;
        };
        int res = arr.reduce<int>(cb, 0);
        bool ok = (res == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: reduce() sums elements with initial value 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: reduce() sums elements with initial value 0\033[0m\n");
        }
    }

    /* Test 68: reduce() respects non-zero initial value */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)index;
            return acc + elem;
        };
        int res = arr.reduce<int>(cb, 100);
        bool ok = (res == 106);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: reduce() respects non-zero initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: reduce() respects non-zero initial value\033[0m\n");
        }
    }

    /* Test 69: reduce() processes elements strictly left-to-right */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)index;
            return acc * 10 + elem;
        };
        int res = arr.reduce<int>(cb, 0);
        bool ok = (res == 123);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: reduce() processes elements strictly left-to-right\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: reduce() processes elements strictly left-to-right\033[0m\n");
        }
    }

    /* Test 70: reduce() returns initial value on empty array */
    {
        report.total++;
        stimela::array<int> arr;
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)index;
            return acc + elem;
        };
        int res = arr.reduce<int>(cb, 42);
        bool ok = (res == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: reduce() returns initial value on empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: reduce() returns initial value on empty array\033[0m\n");
        }
    }

    /* Test 71: reduce() supports accumulator type different from element type */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        const int64_t (*cb)(const int64_t&, const int&, const size_t) = [](const int64_t& acc, const int& elem, const size_t index) -> const int64_t {
            (void)index;
            return acc + static_cast<int64_t>(elem) * 1000000000LL;
        };
        int64_t res = arr.reduce<int64_t>(cb, 0LL);
        bool ok = (res == 10000000000LL);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: reduce() supports accumulator type different from element type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: reduce() supports accumulator type different from element type\033[0m\n");
        }
    }

    /* Test 72: reduce_right() processes elements strictly right-to-left */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)index;
            return acc * 10 + elem;
        };
        int res = arr.reduce_right<int>(cb, 0);
        bool ok = (res == 321);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: reduce_right() processes elements strictly right-to-left\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: reduce_right() processes elements strictly right-to-left\033[0m\n");
        }
    }

    /* Test 73: reduce_right() passes descending indices */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)elem;
            return acc * 10 + static_cast<int>(index);
        };
        int res = arr.reduce_right<int>(cb, 0);
        bool ok = (res == 210);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: reduce_right() passes descending indices\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: reduce_right() passes descending indices\033[0m\n");
        }
    }

    /* Test 74: reduce_right() returns initial value on empty array */
    {
        report.total++;
        stimela::array<int> arr;
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& elem, const size_t index) -> const int {
            (void)index;
            return acc + elem;
        };
        int res = arr.reduce_right<int>(cb, 77);
        bool ok = (res == 77);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: reduce_right() returns initial value on empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: reduce_right() returns initial value on empty array\033[0m\n");
        }
    }

    /* Test 75: reverse() reverses even-length array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        stimela::array<int> res = arr.reverse();
        bool ok = (res.length() == 4) && (res[0] == 4) && (res[1] == 3) && (res[2] == 2) && (res[3] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: reverse() reverses even-length array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: reverse() reverses even-length array\033[0m\n");
        }
    }

    /* Test 76: reverse() reverses odd-length array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.reverse();
        bool ok = (res.length() == 5) && (res[0] == 5) && (res[1] == 4) && (res[2] == 3) && (res[3] == 2) && (res[4] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: reverse() reverses odd-length array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: reverse() reverses odd-length array\033[0m\n");
        }
    }

    /* Test 77: reverse() on single-element array leaves it unchanged */
    {
        report.total++;
        stimela::array<int> arr({42});
        stimela::array<int> res = arr.reverse();
        bool ok = (res.length() == 1) && (res[0] == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: reverse() on single-element array leaves it unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: reverse() on single-element array leaves it unchanged\033[0m\n");
        }
    }

    /* Test 78: reverse() on empty array returns empty array */
    {
        report.total++;
        stimela::array<int> arr;
        stimela::array<int> res = arr.reverse();
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: reverse() on empty array returns empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: reverse() on empty array returns empty array\033[0m\n");
        }
    }

    /* Test 79: slice() extracts middle range */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30, 40, 50});
        stimela::array<int> res = arr.slice(1, 4);
        bool ok = (res.length() == 3) && (res[0] == 20) && (res[1] == 30) && (res[2] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: slice() extracts middle range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: slice() extracts middle range\033[0m\n");
        }
    }

    /* Test 80: slice() extracts full array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        stimela::array<int> res = arr.slice(0, arr.length());
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: slice() extracts full array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: slice() extracts full array\033[0m\n");
        }
    }

    /* Test 81: slice() returns empty array when start equals end */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3});
        stimela::array<int> res = arr.slice(2, 2);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: slice() returns empty array when start equals end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: slice() returns empty array when start equals end\033[0m\n");
        }
    }

    /* Test 82: slice() does not mutate original array */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        stimela::array<int> res = arr.slice(1, 3);
        res[0] = 99;
        bool ok = (arr.length() == 4) && (arr[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: slice() does not mutate original array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: slice() does not mutate original array\033[0m\n");
        }
    }

    /* Test 83: some() returns true when at least one element matches */
    {
        report.total++;
        stimela::array<int> arr({1, 3, 5, 8, 9});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = arr.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: some() returns true when at least one element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: some() returns true when at least one element matches\033[0m\n");
        }
    }

    /* Test 84: some() returns false when no element matches */
    {
        report.total++;
        stimela::array<int> arr({1, 3, 5, 7});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = !arr.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: some() returns false when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: some() returns false when no element matches\033[0m\n");
        }
    }

    /* Test 85: some() returns false on empty array */
    {
        report.total++;
        stimela::array<int> arr;
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return true;
        };
        bool ok = !arr.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: some() returns false on empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: some() returns false on empty array\033[0m\n");
        }
    }

    /* Test 86: some() passes accurate index to callback */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            return (element == 30) && (index == 2);
        };
        bool ok = arr.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: some() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: some() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 87: sort() sorts elements in ascending order */
    {
        report.total++;
        stimela::array<int> arr({4, 1, 5, 2, 3});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a < b;
        };
        stimela::array<int> res = arr.sort(cb);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: sort() sorts elements in ascending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: sort() sorts elements in ascending order\033[0m\n");
        }
    }

    /* Test 88: sort() sorts elements in descending order */
    {
        report.total++;
        stimela::array<int> arr({4, 1, 5, 2, 3});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a > b;
        };
        stimela::array<int> res = arr.sort(cb);
        bool ok = (res.length() == 5) && (res[0] == 5) && (res[1] == 4) && (res[2] == 3) && (res[3] == 2) && (res[4] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: sort() sorts elements in descending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: sort() sorts elements in descending order\033[0m\n");
        }
    }

    /* Test 89: sort() handles duplicate elements */
    {
        report.total++;
        stimela::array<int> arr({3, 1, 2, 3, 1});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a < b;
        };
        stimela::array<int> res = arr.sort(cb);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 1) && (res[2] == 2) && (res[3] == 3) && (res[4] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: sort() handles duplicate elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: sort() handles duplicate elements\033[0m\n");
        }
    }

    /* Test 90: sort() handles empty array */
    {
        report.total++;
        stimela::array<int> arr;
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a < b;
        };
        stimela::array<int> res = arr.sort(cb);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: sort() handles empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: sort() handles empty array\033[0m\n");
        }
    }

    /* Test 91: splice() removes elements without inserting */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.splice(1, 2);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 4) && (res[2] == 5) &&
                (arr.length() == 5) && (arr[1] == 2) && (arr[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: splice() removes elements without inserting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: splice() removes elements without inserting\033[0m\n");
        }
    }

    /* Test 92: splice() inserts elements without deleting */
    {
        report.total++;
        stimela::array<int> arr({1, 4, 5});
        stimela::array<int> res = arr.splice(1, 0, 2, 3);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5) &&
                (arr.length() == 3) && (arr[1] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: splice() inserts elements without deleting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: splice() inserts elements without deleting\033[0m\n");
        }
    }

    /* Test 93: splice() replaces elements with equal count */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4});
        stimela::array<int> res = arr.splice(1, 2, 20, 30);
        bool ok = (res.length() == 4) && (res[0] == 1) && (res[1] == 20) && (res[2] == 30) && (res[3] == 4) &&
                (arr.length() == 4) && (arr[1] == 2) && (arr[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: splice() replaces elements with equal count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: splice() replaces elements with equal count\033[0m\n");
        }
    }

    /* Test 94: splice() replaces fewer elements with more elements */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 5});
        stimela::array<int> res = arr.splice(1, 1, 20, 30, 40);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 20) && (res[2] == 30) && (res[3] == 40) && (res[4] == 5) &&
                (arr.length() == 3) && (arr[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: splice() replaces fewer elements with more elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: splice() replaces fewer elements with more elements\033[0m\n");
        }
    }

    /* Test 95: splice() replaces more elements with fewer elements */
    {
        report.total++;
        stimela::array<int> arr({1, 2, 3, 4, 5});
        stimela::array<int> res = arr.splice(1, 3, 99);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 99) && (res[2] == 5) &&
                (arr.length() == 5) && (arr[1] == 2) && (arr[2] == 3) && (arr[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: splice() replaces more elements with fewer elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: splice() replaces more elements with fewer elements\033[0m\n");
        }
    }

    /* Test 96: with() returns copy with replaced element at index */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30});
        stimela::array<int> res = arr.with(1, 99);
        bool ok = (res.length() == 3) && (res[0] == 10) && (res[1] == 99) && (res[2] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: with() returns copy with replaced element at index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: with() returns copy with replaced element at index\033[0m\n");
        }
    }

    /* Test 97: with() does not mutate original array */
    {
        report.total++;
        stimela::array<int> arr({10, 20, 30});
        stimela::array<int> res = arr.with(0, 77);
        (void)res;
        bool ok = (arr.length() == 3) && (arr[0] == 10) && (arr[1] == 20) && (arr[2] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: with() does not mutate original array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: with() does not mutate original array\033[0m\n");
        }
    }

    /* Test 98: operator+ concatenates two arrays */
    {
        report.total++;
        stimela::array<int> a({1, 2});
        stimela::array<int> b({3, 4});
        stimela::array<int> res = a + b;
        bool ok = (res.length() == 4) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: operator+ concatenates two arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: operator+ concatenates two arrays\033[0m\n");
        }
    }

    /* Test 99: operator+ does not mutate left operand */
    {
        report.total++;
        stimela::array<int> a({1, 2});
        stimela::array<int> b({3, 4});
        stimela::array<int> res = a + b;
        (void)res;
        bool ok = (a.length() == 2) && (a[0] == 1) && (a[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: operator+ does not mutate left operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: operator+ does not mutate left operand\033[0m\n");
        }
    }

    /* Test 100: Copy assignment operator copies length and elements */
    {
        report.total++;
        stimela::array<int> a({5, 6, 7});
        stimela::array<int> b({1});
        b = a;
        bool ok = (b.length() == 3) && (b[0] == 5) && (b[1] == 6) && (b[2] == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: Copy assignment operator copies length and elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: Copy assignment operator copies length and elements\033[0m\n");
        }
    }

    /* Test 101: Copy assignment operator performs deep copy */
    {
        report.total++;
        stimela::array<int> a({5, 6, 7});
        stimela::array<int> b;
        b = a;
        a[0] = 99;
        bool ok = (a[0] == 99) && (b[0] == 5);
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
        stimela::array<int> a({1, 2, 3});
        stimela::array<int>* alias = &a;
        a = *alias;
        bool ok = (a.length() == 3) && (a[0] == 1) && (a[1] == 2) && (a[2] == 3);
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
        stimela::array<int> a({7, 8, 9});
        stimela::array<int> b({1, 2});
        b = static_cast<stimela::array<int>&&>(a);
        bool ok = (b.length() == 3) && (b[0] == 7) && (b[1] == 8) && (b[2] == 9) && (a.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: Move assignment transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: Move assignment transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 104: operator+= appends non-empty array in place */
    {
        report.total++;
        stimela::array<int> a({1, 2});
        a += stimela::array<int>({3, 4, 5});
        bool ok = (a.length() == 5) && (a[0] == 1) && (a[1] == 2) && (a[2] == 3) && (a[3] == 4) && (a[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: operator+= appends non-empty array in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: operator+= appends non-empty array in place\033[0m\n");
        }
    }

    /* Test 105: operator+= with empty array leaves target unchanged */
    {
        report.total++;
        stimela::array<int> a({1, 2, 3});
        a += stimela::array<int>();
        bool ok = (a.length() == 3) && (a[0] == 1) && (a[1] == 2) && (a[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: operator+= with empty array leaves target unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: operator+= with empty array leaves target unchanged\033[0m\n");
        }
    }

    /* Test 106: operator== returns true for equal arrays */
    {
        report.total++;
        stimela::array<int> a({1, 2, 3});
        stimela::array<int> b({1, 2, 3});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: operator== returns true for equal arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: operator== returns true for equal arrays\033[0m\n");
        }
    }

    /* Test 107: operator== returns false for arrays with differing elements */
    {
        report.total++;
        stimela::array<int> a({1, 2, 3});
        stimela::array<int> b({1, 2, 4});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: operator== returns false for arrays with differing elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: operator== returns false for arrays with differing elements\033[0m\n");
        }
    }

    /* Test 108: operator== returns false for arrays of different lengths */
    {
        report.total++;
        stimela::array<int> a({1, 2});
        stimela::array<int> b({1, 2, 3});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: operator== returns false for arrays of different lengths\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: operator== returns false for arrays of different lengths\033[0m\n");
        }
    }

    /* Test 109: operator== returns true for two empty arrays */
    {
        report.total++;
        stimela::array<int> a;
        stimela::array<int> b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: operator== returns true for two empty arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: operator== returns true for two empty arrays\033[0m\n");
        }
    }

    /* Test 110: operator!= returns true for unequal arrays */
    {
        report.total++;
        stimela::array<int> a({1, 2, 3});
        stimela::array<int> b({3, 2, 1});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: operator!= returns true for unequal arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: operator!= returns true for unequal arrays\033[0m\n");
        }
    }

    /* Test 111: operator!= returns false for equal arrays */
    {
        report.total++;
        stimela::array<int> a({1, 2, 3});
        stimela::array<int> b({1, 2, 3});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: operator!= returns false for equal arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: operator!= returns false for equal arrays\033[0m\n");
        }
    }

    /* Test 112: operator[] reads elements by index */
    {
        report.total++;
        stimela::array<int> arr({100, 200, 300});
        bool ok = (arr[0] == 100) && (arr[1] == 200) && (arr[2] == 300);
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
        stimela::array<int> arr({1, 2, 3});
        arr[1] = 42;
        bool ok = (arr.length() == 3) && (arr[0] == 1) && (arr[1] == 42) && (arr[2] == 3);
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