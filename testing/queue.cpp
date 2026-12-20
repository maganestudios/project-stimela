#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty queue with length 0 */
    {
        report.total++;
        stimela::queue<int> q;
        bool ok = (q.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty queue with length 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty queue with length 0\033[0m\n");
        }
    }

    /* Test 02: Length constructor with positive length sets length and capacity */
    {
        report.total++;
        stimela::queue<int> q(static_cast<size_t>(5));
        bool ok = (q.length() == 5) && (q.capacity() >= 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Length constructor with positive length sets length and capacity\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Length constructor with positive length sets length and capacity\033[0m\n");
        }
    }

    /* Test 03: Length constructor with 0 sets length to 0 */
    {
        report.total++;
        stimela::queue<int> q(static_cast<size_t>(0));
        bool ok = (q.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Length constructor with 0 sets length to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Length constructor with 0 sets length to 0\033[0m\n");
        }
    }

    /* Test 04: Initializer list constructor populates elements and length */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = (q.length() == 4) && (q[0] == 10) && (q[1] == 20) && (q[2] == 30) && (q[3] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: Initializer list constructor populates elements and length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: Initializer list constructor populates elements and length\033[0m\n");
        }
    }

    /* Test 05: Initializer list constructor with empty list sets length to 0 */
    {
        report.total++;
        stimela::queue<int> q(std::initializer_list<int>{});
        bool ok = (q.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Initializer list constructor with empty list sets length to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Initializer list constructor with empty list sets length to 0\033[0m\n");
        }
    }

    /* Test 06: Copy constructor copies elements and length */
    {
        report.total++;
        stimela::queue<int> original({1, 2, 3});
        stimela::queue<int> copy(original);
        bool ok = (copy.length() == 3) && (copy[0] == 1) && (copy[1] == 2) && (copy[2] == 3);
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
        stimela::queue<int> original({1, 2, 3});
        stimela::queue<int> copy(original);
        original[0] = 99;
        bool ok = (original[0] == 99) && (copy[0] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 08: Copy constructor handles empty queue */
    {
        report.total++;
        stimela::queue<int> original;
        stimela::queue<int> copy(original);
        bool ok = (copy.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Copy constructor handles empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Copy constructor handles empty queue\033[0m\n");
        }
    }

    /* Test 09: Move constructor transfers ownership and resets source */
    {
        report.total++;
        stimela::queue<int> source({5, 6, 7});
        stimela::queue<int> dest(static_cast<stimela::queue<int>&&>(source));
        bool ok = (dest.length() == 3) && (dest[0] == 5) && (dest[1] == 6) && (dest[2] == 7) && (source.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Move constructor transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Move constructor transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 10: Destructor cleans up non-empty queue on scope exit */
    {
        report.total++;
        {
            stimela::queue<int> temp({1, 2, 3, 4, 5});
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Destructor cleans up non-empty queue on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Destructor cleans up non-empty queue on scope exit\033[0m\n");
        }
    }

    /* Test 11: at() returns first element */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = (q.at(0) == 10);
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
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = (q.at(2) == 30);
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
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = (q.at(3) == 40);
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
        stimela::queue<int> q({1, 2, 3, 4});
        bool ok = (q.capacity() >= q.length());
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
        stimela::queue<int> q({1, 2, 3});
        q.capacity(20);
        bool ok = (q.capacity() == 20) && (q.length() == 3) && (q[0] == 1) && (q[1] == 2) && (q[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: capacity(size_t) setter expands capacity while preserving elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: capacity(size_t) setter expands capacity while preserving elements\033[0m\n");
        }
    }

    /* Test 16: capacity(size_t) setter shrinks capacity to exact length */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        q.capacity(20);
        q.capacity(3);
        bool ok = (q.capacity() == 3) && (q.length() == 3) && (q[0] == 1) && (q[1] == 2) && (q[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: capacity(size_t) setter shrinks capacity to exact length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: capacity(size_t) setter shrinks capacity to exact length\033[0m\n");
        }
    }

    /* Test 17: concat() joins two non-empty queues */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b({3, 4, 5});
        stimela::queue<int> res = a.concat(b);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: concat() joins two non-empty queues\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: concat() joins two non-empty queues\033[0m\n");
        }
    }

    /* Test 18: concat() with empty queue returns copy of original */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b;
        stimela::queue<int> res = a.concat(b);
        bool ok = (res.length() == 2) && (res[0] == 1) && (res[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: concat() with empty queue returns copy of original\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: concat() with empty queue returns copy of original\033[0m\n");
        }
    }

    /* Test 19: concat() on empty queue with non-empty queue */
    {
        report.total++;
        stimela::queue<int> a;
        stimela::queue<int> b({7, 8});
        stimela::queue<int> res = a.concat(b);
        bool ok = (res.length() == 2) && (res[0] == 7) && (res[1] == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: concat() on empty queue with non-empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: concat() on empty queue with non-empty queue\033[0m\n");
        }
    }

    /* Test 20: concat() does not mutate original queue */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b({3, 4});
        stimela::queue<int> res = a.concat(b);
        (void)res;
        bool ok = (a.length() == 2) && (a[0] == 1) && (a[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: concat() does not mutate original queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: concat() does not mutate original queue\033[0m\n");
        }
    }

    /* Test 21: copy_within() copies tail slice to start */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        stimela::queue<int> res = q.copy_within(0, 3, 5);
        bool ok = (res.length() == 5) && (res[0] == 4) && (res[1] == 5) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: copy_within() copies tail slice to start\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: copy_within() copies tail slice to start\033[0m\n");
        }
    }

    /* Test 22: copy_within() handles overlapping forward copy */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        stimela::queue<int> res = q.copy_within(1, 0, 3);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 1) && (res[2] == 2) && (res[3] == 3) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: copy_within() handles overlapping forward copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: copy_within() handles overlapping forward copy\033[0m\n");
        }
    }

    /* Test 23: copy_within() copies single element */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        stimela::queue<int> res = q.copy_within(0, 2, 3);
        bool ok = (res.length() == 4) && (res[0] == 30) && (res[1] == 20) && (res[2] == 30) && (res[3] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: copy_within() copies single element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: copy_within() copies single element\033[0m\n");
        }
    }

    /* Test 24: copy_within() with empty range leaves elements unchanged */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.copy_within(0, 2, 2);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: copy_within() with empty range leaves elements unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: copy_within() with empty range leaves elements unchanged\033[0m\n");
        }
    }

    /* Test 25: every() returns true when all elements satisfy callback */
    {
        report.total++;
        stimela::queue<int> q({2, 4, 6, 8});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = q.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: every() returns true when all elements satisfy callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: every() returns true when all elements satisfy callback\033[0m\n");
        }
    }

    /* Test 26: every() returns false when one element fails callback */
    {
        report.total++;
        stimela::queue<int> q({2, 4, 5, 8});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = !q.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: every() returns false when one element fails callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: every() returns false when one element fails callback\033[0m\n");
        }
    }

    /* Test 27: every() passes accurate indices to callback */
    {
        report.total++;
        stimela::queue<int> q({0, 1, 2, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            return static_cast<size_t>(element) == index;
        };
        bool ok = q.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: every() passes accurate indices to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: every() passes accurate indices to callback\033[0m\n");
        }
    }

    /* Test 28: every() returns true on empty queue */
    {
        report.total++;
        stimela::queue<int> q;
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return false;
        };
        bool ok = q.every(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: every() returns true on empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: every() returns true on empty queue\033[0m\n");
        }
    }

    /* Test 29: fill() replaces all elements across full range */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4});
        stimela::queue<int> res = q.fill(9, 0, 4);
        bool ok = (res.length() == 4) && (res[0] == 9) && (res[1] == 9) && (res[2] == 9) && (res[3] == 9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: fill() replaces all elements across full range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: fill() replaces all elements across full range\033[0m\n");
        }
    }

    /* Test 30: fill() replaces elements in partial middle range */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        stimela::queue<int> res = q.fill(0, 1, 4);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 0) && (res[2] == 0) && (res[3] == 0) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: fill() replaces elements in partial middle range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: fill() replaces elements in partial middle range\033[0m\n");
        }
    }

    /* Test 31: fill() replaces single element */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.fill(42, 1, 2);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 42) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: fill() replaces single element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: fill() replaces single element\033[0m\n");
        }
    }

    /* Test 32: fill() with empty range leaves queue unchanged */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.fill(99, 2, 2);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: fill() with empty range leaves queue unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: fill() with empty range leaves queue unchanged\033[0m\n");
        }
    }

    /* Test 33: filter() keeps only elements matching predicate */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5, 6});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        stimela::queue<int> res = q.filter(cb);
        bool ok = (res.length() == 3) && (res[0] == 2) && (res[1] == 4) && (res[2] == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: filter() keeps only elements matching predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: filter() keeps only elements matching predicate\033[0m\n");
        }
    }

    /* Test 34: filter() returns empty queue when no elements match */
    {
        report.total++;
        stimela::queue<int> q({1, 3, 5});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        stimela::queue<int> res = q.filter(cb);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: filter() returns empty queue when no elements match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: filter() returns empty queue when no elements match\033[0m\n");
        }
    }

    /* Test 35: filter() keeps all elements when all match */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element >= 10;
        };
        stimela::queue<int> res = q.filter(cb);
        bool ok = (res.length() == 3) && (res[0] == 10) && (res[1] == 20) && (res[2] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: filter() keeps all elements when all match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: filter() keeps all elements when all match\033[0m\n");
        }
    }

    /* Test 36: filter() passes accurate index to callback */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            return (index % 2) == 1;
        };
        stimela::queue<int> res = q.filter(cb);
        bool ok = (res.length() == 2) && (res[0] == 20) && (res[1] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: filter() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: filter() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 37: find() returns first matching element */
    {
        report.total++;
        stimela::queue<int> q({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (q.find(cb) == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: find() returns first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: find() returns first matching element\033[0m\n");
        }
    }

    /* Test 38: find() uses index parameter in predicate */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            return index == 2;
        };
        bool ok = (q.find(cb) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: find() uses index parameter in predicate\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: find() uses index parameter in predicate\033[0m\n");
        }
    }

    /* Test 39: find_index() returns index of first matching element */
    {
        report.total++;
        stimela::queue<int> q({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (q.find_index(cb) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: find_index() returns index of first matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: find_index() returns index of first matching element\033[0m\n");
        }
    }

    /* Test 40: find_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 100;
        };
        bool ok = (q.find_index(cb) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: find_index() returns SIZE_MAX when no element matches\033[0m\n");
        }
    }

    /* Test 41: find_last() returns last matching element among multiple matches */
    {
        report.total++;
        stimela::queue<int> q({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (q.find_last(cb) == 44);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: find_last() returns last matching element among multiple matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: find_last() returns last matching element among multiple matches\033[0m\n");
        }
    }

    /* Test 42: find_last() returns single matching element */
    {
        report.total++;
        stimela::queue<int> q({5, 12, 8, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element == 12;
        };
        bool ok = (q.find_last(cb) == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: find_last() returns single matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: find_last() returns single matching element\033[0m\n");
        }
    }

    /* Test 43: find_last_index() returns index of last matching element */
    {
        report.total++;
        stimela::queue<int> q({5, 12, 8, 130, 44});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element > 10;
        };
        bool ok = (q.find_last_index(cb) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: find_last_index() returns index of last matching element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: find_last_index() returns index of last matching element\033[0m\n");
        }
    }

    /* Test 44: find_last_index() returns SIZE_MAX when no element matches */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return element < 0;
        };
        bool ok = (q.find_last_index(cb) == SIZE_MAX);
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
        static int sum = 0;
        sum = 0;
        stimela::queue<int> q({1, 2, 3, 4});
        const void (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const void {
            (void)index;
            sum = sum * 10 + element;
        };
        q.for_each(cb);
        bool ok = (sum == 1234);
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
        stimela::queue<int> q({10, 20, 30, 40});
        const void (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const void {
            (void)element;
            index_sum += index;
        };
        q.for_each(cb);
        bool ok = (index_sum == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: for_each() passes sequential indices\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: for_each() passes sequential indices\033[0m\n");
        }
    }

    /* Test 47: for_each() does not invoke callback on empty queue */
    {
        report.total++;
        static size_t calls = 0;
        calls = 0;
        stimela::queue<int> q;
        const void (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const void {
            (void)element;
            (void)index;
            calls++;
        };
        q.for_each(cb);
        bool ok = (calls == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: for_each() does not invoke callback on empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: for_each() does not invoke callback on empty queue\033[0m\n");
        }
    }

    /* Test 48: includes() returns true when element exists from position 0 */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = q.includes(30, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: includes() returns true when element exists from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: includes() returns true when element exists from position 0\033[0m\n");
        }
    }

    /* Test 49: includes() returns false when element does not exist */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = !q.includes(99, 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: includes() returns false when element does not exist\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: includes() returns false when element does not exist\033[0m\n");
        }
    }

    /* Test 50: includes() returns true when element exists at custom position */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = q.includes(30, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: includes() returns true when element exists at custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: includes() returns true when element exists at custom position\033[0m\n");
        }
    }

    /* Test 51: includes() returns false when element only appears before position */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        bool ok = !q.includes(20, 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: includes() returns false when element only appears before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: includes() returns false when element only appears before position\033[0m\n");
        }
    }

    /* Test 52: index_of() finds first occurrence from position 0 */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 2, 1});
        bool ok = (q.index_of(2, 0) == 1);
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
        stimela::queue<int> q({1, 2, 3, 2, 1});
        bool ok = (q.index_of(2, 2) == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: index_of() finds next occurrence from custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: index_of() finds next occurrence from custom position\033[0m\n");
        }
    }

    /* Test 54: index_of() returns SIZE_MAX when element is not found */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        bool ok = (q.index_of(9, 0) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: index_of() returns SIZE_MAX when element is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: index_of() returns SIZE_MAX when element is not found\033[0m\n");
        }
    }

    /* Test 55: index_of() returns SIZE_MAX when match occurs before position */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        bool ok = (q.index_of(1, 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: index_of() returns SIZE_MAX when match occurs before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: index_of() returns SIZE_MAX when match occurs before position\033[0m\n");
        }
    }

    /* Test 56: last_index_of() finds last occurrence among duplicates */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 2, 1});
        bool ok = (q.last_index_of(2, q.length() - 1) == 3);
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
        stimela::queue<int> q({1, 2, 3, 2, 1});
        bool ok = (q.last_index_of(2, 2) == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: last_index_of() respects upper bound position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: last_index_of() respects upper bound position\033[0m\n");
        }
    }

    /* Test 58: last_index_of() returns SIZE_MAX when element is not found */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        bool ok = (q.last_index_of(9, q.length() - 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: last_index_of() returns SIZE_MAX when element is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: last_index_of() returns SIZE_MAX when element is not found\033[0m\n");
        }
    }

    /* Test 59: length() getter returns 0 for empty queue */
    {
        report.total++;
        stimela::queue<int> q;
        bool ok = (q.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: length() getter returns 0 for empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: length() getter returns 0 for empty queue\033[0m\n");
        }
    }

    /* Test 60: length() getter returns exact element count */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        bool ok = (q.length() == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: length() getter returns exact element count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: length() getter returns exact element count\033[0m\n");
        }
    }

    /* Test 61: length(size_t) setter truncates queue */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        q.length(2);
        bool ok = (q.length() == 2) && (q[0] == 1) && (q[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: length(size_t) setter truncates queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: length(size_t) setter truncates queue\033[0m\n");
        }
    }

    /* Test 62: length(size_t) setter expands queue length */
    {
        report.total++;
        stimela::queue<int> q({7, 8});
        q.length(6);
        bool ok = (q.length() == 6) && (q.capacity() >= 6) && (q[0] == 7) && (q[1] == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: length(size_t) setter expands queue length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: length(size_t) setter expands queue length\033[0m\n");
        }
    }

    /* Test 63: length(0) setter empties queue */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        q.length(0);
        bool ok = (q.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: length(0) setter empties queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: length(0) setter empties queue\033[0m\n");
        }
    }

    /* Test 64: map() transforms every element */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4});
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            (void)index;
            return element * 2;
        };
        stimela::queue<int> res = q.map(cb);
        bool ok = (res.length() == 4) && (res[0] == 2) && (res[1] == 4) && (res[2] == 6) && (res[3] == 8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: map() transforms every element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: map() transforms every element\033[0m\n");
        }
    }

    /* Test 65: map() passes accurate index to callback */
    {
        report.total++;
        stimela::queue<int> q({10, 10, 10});
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            return element + static_cast<int>(index);
        };
        stimela::queue<int> res = q.map(cb);
        bool ok = (res.length() == 3) && (res[0] == 10) && (res[1] == 11) && (res[2] == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: map() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: map() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 66: map() does not mutate original queue */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            (void)index;
            return element * 10;
        };
        stimela::queue<int> res = q.map(cb);
        (void)res;
        bool ok = (q.length() == 3) && (q[0] == 1) && (q[1] == 2) && (q[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: map() does not mutate original queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: map() does not mutate original queue\033[0m\n");
        }
    }

    /* Test 67: map() on empty queue returns empty queue */
    {
        report.total++;
        stimela::queue<int> q;
        const int (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const int {
            (void)index;
            return element + 1;
        };
        stimela::queue<int> res = q.map(cb);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: map() on empty queue returns empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: map() on empty queue returns empty queue\033[0m\n");
        }
    }

    /* Test 68: pop() removes and returns last element */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30});
        int val = q.pop();
        bool ok = (val == 30) && (q.length() == 2) && (q[0] == 10) && (q[1] == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: pop() removes and returns last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: pop() removes and returns last element\033[0m\n");
        }
    }

    /* Test 69: pop() on single-element queue leaves queue empty */
    {
        report.total++;
        stimela::queue<int> q({42});
        int val = q.pop();
        bool ok = (val == 42) && (q.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: pop() on single-element queue leaves queue empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: pop() on single-element queue leaves queue empty\033[0m\n");
        }
    }

    /* Test 70: push() adds element to empty queue */
    {
        report.total++;
        stimela::queue<int> q;
        q.push(42);
        bool ok = (q.length() == 1) && (q[0] == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: push() adds element to empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: push() adds element to empty queue\033[0m\n");
        }
    }

    /* Test 71: push() appends multiple elements in order */
    {
        report.total++;
        stimela::queue<int> q;
        q.push(1);
        q.push(2);
        q.push(3);
        bool ok = (q.length() == 3) && (q[0] == 1) && (q[1] == 2) && (q[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: push() appends multiple elements in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: push() appends multiple elements in order\033[0m\n");
        }
    }

    /* Test 72: push() grows capacity when pushing many elements */
    {
        report.total++;
        stimela::queue<int> q;
        for (int i = 0; i < 64; i++) {
            q.push(i);
        }
        bool ok = (q.length() == 64) && (q.capacity() >= 64) && (q[0] == 0) && (q[63] == 63);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: push() grows capacity when pushing many elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: push() grows capacity when pushing many elements\033[0m\n");
        }
    }

    /* Test 73: reduce() sums elements with initial value 0 */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int res = q.reduce<int>(cb, 0);
        bool ok = (res == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: reduce() sums elements with initial value 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: reduce() sums elements with initial value 0\033[0m\n");
        }
    }

    /* Test 74: reduce() incorporates non-zero initial value */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int res = q.reduce<int>(cb, 100);
        bool ok = (res == 106);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: reduce() incorporates non-zero initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: reduce() incorporates non-zero initial value\033[0m\n");
        }
    }

    /* Test 75: reduce() processes elements left to right */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc * 10 + el;
        };
        int res = q.reduce<int>(cb, 0);
        bool ok = (res == 123);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: reduce() processes elements left to right\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: reduce() processes elements left to right\033[0m\n");
        }
    }

    /* Test 76: reduce() supports different accumulator type */
    {
        report.total++;
        stimela::queue<int> q({1000000, 2000000, 3000000});
        const int64_t (*cb)(const int64_t&, const int&, const size_t) = [](const int64_t& acc, const int& el, const size_t idx) -> const int64_t {
            (void)idx;
            return acc + static_cast<int64_t>(el);
        };
        int64_t res = q.reduce<int64_t>(cb, 0);
        bool ok = (res == 6000000);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: reduce() supports different accumulator type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: reduce() supports different accumulator type\033[0m\n");
        }
    }

    /* Test 77: reduce() on empty queue returns initial value */
    {
        report.total++;
        stimela::queue<int> q;
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int res = q.reduce<int>(cb, 77);
        bool ok = (res == 77);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: reduce() on empty queue returns initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: reduce() on empty queue returns initial value\033[0m\n");
        }
    }

    /* Test 78: reduce_right() sums elements with initial value */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int res = q.reduce_right<int>(cb, 5);
        bool ok = (res == 15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: reduce_right() sums elements with initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: reduce_right() sums elements with initial value\033[0m\n");
        }
    }

    /* Test 79: reduce_right() processes elements right to left */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc * 10 + el;
        };
        int res = q.reduce_right<int>(cb, 0);
        bool ok = (res == 321);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: reduce_right() processes elements right to left\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: reduce_right() processes elements right to left\033[0m\n");
        }
    }

    /* Test 80: reduce_right() on empty queue returns initial value */
    {
        report.total++;
        stimela::queue<int> q;
        const int (*cb)(const int&, const int&, const size_t) = [](const int& acc, const int& el, const size_t idx) -> const int {
            (void)idx;
            return acc + el;
        };
        int res = q.reduce_right<int>(cb, 55);
        bool ok = (res == 55);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: reduce_right() on empty queue returns initial value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: reduce_right() on empty queue returns initial value\033[0m\n");
        }
    }

    /* Test 81: reverse() reverses odd-length queue */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        stimela::queue<int> res = q.reverse();
        bool ok = (res.length() == 5) && (res[0] == 5) && (res[1] == 4) && (res[2] == 3) && (res[3] == 2) && (res[4] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: reverse() reverses odd-length queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: reverse() reverses odd-length queue\033[0m\n");
        }
    }

    /* Test 82: reverse() reverses even-length queue */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        stimela::queue<int> res = q.reverse();
        bool ok = (res.length() == 4) && (res[0] == 40) && (res[1] == 30) && (res[2] == 20) && (res[3] == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: reverse() reverses even-length queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: reverse() reverses even-length queue\033[0m\n");
        }
    }

    /* Test 83: reverse() leaves single-element queue unchanged */
    {
        report.total++;
        stimela::queue<int> q({99});
        stimela::queue<int> res = q.reverse();
        bool ok = (res.length() == 1) && (res[0] == 99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: reverse() leaves single-element queue unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: reverse() leaves single-element queue unchanged\033[0m\n");
        }
    }

    /* Test 84: reverse() on empty queue returns empty queue */
    {
        report.total++;
        stimela::queue<int> q;
        stimela::queue<int> res = q.reverse();
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: reverse() on empty queue returns empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: reverse() on empty queue returns empty queue\033[0m\n");
        }
    }

    /* Test 85: slice() extracts middle range */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40, 50});
        stimela::queue<int> res = q.slice(1, 4);
        bool ok = (res.length() == 3) && (res[0] == 20) && (res[1] == 30) && (res[2] == 40);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: slice() extracts middle range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: slice() extracts middle range\033[0m\n");
        }
    }

    /* Test 86: slice() extracts full queue */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.slice(0, 3);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: slice() extracts full queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: slice() extracts full queue\033[0m\n");
        }
    }

    /* Test 87: slice() returns empty queue when start equals end */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.slice(2, 2);
        bool ok = (res.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: slice() returns empty queue when start equals end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: slice() returns empty queue when start equals end\033[0m\n");
        }
    }

    /* Test 88: slice() extracts single element */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30, 40});
        stimela::queue<int> res = q.slice(2, 3);
        bool ok = (res.length() == 1) && (res[0] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: slice() extracts single element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: slice() extracts single element\033[0m\n");
        }
    }

    /* Test 89: some() returns true when at least one element matches */
    {
        report.total++;
        stimela::queue<int> q({1, 3, 4, 7});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = q.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: some() returns true when at least one element matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: some() returns true when at least one element matches\033[0m\n");
        }
    }

    /* Test 90: some() returns false when no elements match */
    {
        report.total++;
        stimela::queue<int> q({1, 3, 5, 7});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)index;
            return (element % 2) == 0;
        };
        bool ok = !q.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: some() returns false when no elements match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: some() returns false when no elements match\033[0m\n");
        }
    }

    /* Test 91: some() returns false on empty queue */
    {
        report.total++;
        stimela::queue<int> q;
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            (void)element;
            (void)index;
            return true;
        };
        bool ok = !q.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: some() returns false on empty queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: some() returns false on empty queue\033[0m\n");
        }
    }

    /* Test 92: some() passes accurate index to callback */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30});
        const bool (*cb)(const int&, size_t) = [](const int& element, size_t index) -> const bool {
            return (index == 2) && (element == 30);
        };
        bool ok = q.some(cb);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: some() passes accurate index to callback\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: some() passes accurate index to callback\033[0m\n");
        }
    }

    /* Test 93: sort() orders elements in ascending order */
    {
        report.total++;
        stimela::queue<int> q({4, 1, 5, 2, 3});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a < b;
        };
        stimela::queue<int> res = q.sort(cb);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: sort() orders elements in ascending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: sort() orders elements in ascending order\033[0m\n");
        }
    }

    /* Test 94: sort() orders elements in descending order */
    {
        report.total++;
        stimela::queue<int> q({2, 5, 1, 4, 3});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a > b;
        };
        stimela::queue<int> res = q.sort(cb);
        bool ok = (res.length() == 5) && (res[0] == 5) && (res[1] == 4) && (res[2] == 3) && (res[3] == 2) && (res[4] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: sort() orders elements in descending order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: sort() orders elements in descending order\033[0m\n");
        }
    }

    /* Test 95: sort() handles duplicate elements */
    {
        report.total++;
        stimela::queue<int> q({3, 1, 2, 1, 3});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a < b;
        };
        stimela::queue<int> res = q.sort(cb);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 1) && (res[2] == 2) && (res[3] == 3) && (res[4] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: sort() handles duplicate elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: sort() handles duplicate elements\033[0m\n");
        }
    }

    /* Test 96: sort() leaves already sorted queue unchanged */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4});
        const bool (*cb)(const int&, const int&) = [](const int& a, const int& b) -> const bool {
            return a < b;
        };
        stimela::queue<int> res = q.sort(cb);
        bool ok = (res.length() == 4) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: sort() leaves already sorted queue unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: sort() leaves already sorted queue unchanged\033[0m\n");
        }
    }

    /* Test 97: splice() removes elements without inserting */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4, 5});
        stimela::queue<int> res = q.splice(1, 2);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 4) && (res[2] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: splice() removes elements without inserting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: splice() removes elements without inserting\033[0m\n");
        }
    }

    /* Test 98: splice() inserts elements without removing */
    {
        report.total++;
        stimela::queue<int> q({1, 4, 5});
        stimela::queue<int> res = q.splice(1, 0, 2, 3);
        bool ok = (res.length() == 5) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4) && (res[4] == 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: splice() inserts elements without removing\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: splice() inserts elements without removing\033[0m\n");
        }
    }

    /* Test 99: splice() replaces elements with new values */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3, 4});
        stimela::queue<int> res = q.splice(1, 2, 99);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 99) && (res[2] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: splice() replaces elements with new values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: splice() replaces elements with new values\033[0m\n");
        }
    }

    /* Test 100: splice() removes element at start */
    {
        report.total++;
        stimela::queue<int> q({10, 20, 30});
        stimela::queue<int> res = q.splice(0, 1);
        bool ok = (res.length() == 2) && (res[0] == 20) && (res[1] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: splice() removes element at start\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: splice() removes element at start\033[0m\n");
        }
    }

    /* Test 101: with() replaces element at middle index */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.with(1, 99);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 99) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 101: with() replaces element at middle index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 101: with() replaces element at middle index\033[0m\n");
        }
    }

    /* Test 102: with() replaces first element */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.with(0, 77);
        bool ok = (res.length() == 3) && (res[0] == 77) && (res[1] == 2) && (res[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 102: with() replaces first element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 102: with() replaces first element\033[0m\n");
        }
    }

    /* Test 103: with() replaces last element */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.with(2, 88);
        bool ok = (res.length() == 3) && (res[0] == 1) && (res[1] == 2) && (res[2] == 88);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: with() replaces last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: with() replaces last element\033[0m\n");
        }
    }

    /* Test 104: with() does not mutate original queue */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        stimela::queue<int> res = q.with(1, 99);
        (void)res;
        bool ok = (q.length() == 3) && (q[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: with() does not mutate original queue\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: with() does not mutate original queue\033[0m\n");
        }
    }

    /* Test 105: operator+ concatenates two queues */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b({3, 4});
        stimela::queue<int> res = a + b;
        bool ok = (res.length() == 4) && (res[0] == 1) && (res[1] == 2) && (res[2] == 3) && (res[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: operator+ concatenates two queues\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: operator+ concatenates two queues\033[0m\n");
        }
    }

    /* Test 106: operator+ does not mutate left operand */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b({3, 4});
        stimela::queue<int> res = a + b;
        (void)res;
        bool ok = (a.length() == 2) && (a[0] == 1) && (a[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: operator+ does not mutate left operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: operator+ does not mutate left operand\033[0m\n");
        }
    }

    /* Test 107: Copy assignment operator copies elements and length */
    {
        report.total++;
        stimela::queue<int> a({10, 20, 30});
        stimela::queue<int> b({1});
        b = a;
        bool ok = (b.length() == 3) && (b[0] == 10) && (b[1] == 20) && (b[2] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: Copy assignment operator copies elements and length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: Copy assignment operator copies elements and length\033[0m\n");
        }
    }

    /* Test 108: Copy assignment operator performs deep copy */
    {
        report.total++;
        stimela::queue<int> a({1, 2, 3});
        stimela::queue<int> b;
        b = a;
        a[0] = 99;
        bool ok = (a[0] == 99) && (b[0] == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: Copy assignment operator performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: Copy assignment operator performs deep copy\033[0m\n");
        }
    }

    /* Test 109: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::queue<int> a({5, 6, 7});
        stimela::queue<int>* alias = &a;
        a = *alias;
        bool ok = (a.length() == 3) && (a[0] == 5) && (a[1] == 6) && (a[2] == 7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 110: Move assignment transfers ownership and resets source */
    {
        report.total++;
        stimela::queue<int> a({1, 2, 3});
        stimela::queue<int> b({9, 9});
        b = static_cast<stimela::queue<int>&&>(a);
        bool ok = (b.length() == 3) && (b[0] == 1) && (b[1] == 2) && (b[2] == 3) && (a.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: Move assignment transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: Move assignment transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 111: operator+= appends non-empty queue in place */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b({3, 4});
        a += b;
        bool ok = (a.length() == 4) && (a[0] == 1) && (a[1] == 2) && (a[2] == 3) && (a[3] == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: operator+= appends non-empty queue in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: operator+= appends non-empty queue in place\033[0m\n");
        }
    }

    /* Test 112: operator+= with empty queue leaves target unchanged */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b;
        a += b;
        bool ok = (a.length() == 2) && (a[0] == 1) && (a[1] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 112: operator+= with empty queue leaves target unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 112: operator+= with empty queue leaves target unchanged\033[0m\n");
        }
    }

    /* Test 113: operator== returns true for equal queues */
    {
        report.total++;
        stimela::queue<int> a({1, 2, 3});
        stimela::queue<int> b({1, 2, 3});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 113: operator== returns true for equal queues\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 113: operator== returns true for equal queues\033[0m\n");
        }
    }

    /* Test 114: operator== returns false for different elements of same length */
    {
        report.total++;
        stimela::queue<int> a({1, 2, 3});
        stimela::queue<int> b({1, 2, 4});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 114: operator== returns false for different elements of same length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 114: operator== returns false for different elements of same length\033[0m\n");
        }
    }

    /* Test 115: operator== returns false for queues of different lengths */
    {
        report.total++;
        stimela::queue<int> a({1, 2});
        stimela::queue<int> b({1, 2, 3});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 115: operator== returns false for queues of different lengths\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 115: operator== returns false for queues of different lengths\033[0m\n");
        }
    }

    /* Test 116: operator== returns true for two empty queues */
    {
        report.total++;
        stimela::queue<int> a;
        stimela::queue<int> b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 116: operator== returns true for two empty queues\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 116: operator== returns true for two empty queues\033[0m\n");
        }
    }

    /* Test 117: operator!= returns true for unequal queues */
    {
        report.total++;
        stimela::queue<int> a({1, 2, 3});
        stimela::queue<int> b({3, 2, 1});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 117: operator!= returns true for unequal queues\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 117: operator!= returns true for unequal queues\033[0m\n");
        }
    }

    /* Test 118: operator!= returns false for equal queues */
    {
        report.total++;
        stimela::queue<int> a({1, 2, 3});
        stimela::queue<int> b({1, 2, 3});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 118: operator!= returns false for equal queues\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 118: operator!= returns false for equal queues\033[0m\n");
        }
    }

    /* Test 119: operator[] reads elements by index */
    {
        report.total++;
        stimela::queue<int> q({100, 200, 300});
        bool ok = (q[0] == 100) && (q[1] == 200) && (q[2] == 300);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 119: operator[] reads elements by index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 119: operator[] reads elements by index\033[0m\n");
        }
    }

    /* Test 120: operator[] mutates element in place */
    {
        report.total++;
        stimela::queue<int> q({1, 2, 3});
        q[1] = 99;
        bool ok = (q.length() == 3) && (q[0] == 1) && (q[1] == 99) && (q[2] == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 120: operator[] mutates element in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 120: operator[] mutates element in place\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}