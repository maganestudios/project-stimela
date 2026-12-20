#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty set with size 0 */
    {
        report.total++;
        stimela::set<int> s;
        bool ok = (s.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty set with size 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty set with size 0\033[0m\n");
        }
    }

    /* Test 02: initializer_list constructor with unique elements */
    {
        report.total++;
        stimela::set<int> s({1, 2, 3});
        bool ok = (s.size() == 3) && s.has(1) && s.has(2) && s.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: initializer_list constructor with unique elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: initializer_list constructor with unique elements\033[0m\n");
        }
    }

    /* Test 03: initializer_list constructor deduplicates repeated elements */
    {
        report.total++;
        stimela::set<int> s({1, 2, 2, 3, 1, 3});
        bool ok = (s.size() == 3) && s.has(1) && s.has(2) && s.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: initializer_list constructor deduplicates repeated elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: initializer_list constructor deduplicates repeated elements\033[0m\n");
        }
    }

    /* Test 04: initializer_list constructor with empty list */
    {
        report.total++;
        stimela::set<int> s(std::initializer_list<int>{});
        bool ok = (s.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: initializer_list constructor with empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: initializer_list constructor with empty list\033[0m\n");
        }
    }

    /* Test 05: Copy constructor copies elements and size */
    {
        report.total++;
        stimela::set<int> original({10, 20, 30});
        stimela::set<int> copy(original);
        bool ok = (copy.size() == 3) && copy.has(10) && copy.has(20) && copy.has(30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Copy constructor copies elements and size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Copy constructor copies elements and size\033[0m\n");
        }
    }

    /* Test 06: Copy constructor performs deep copy */
    {
        report.total++;
        stimela::set<int> original({1, 2, 3});
        stimela::set<int> copy(original);
        original.add(4);
        original.remove(1);
        bool ok = (copy.size() == 3) && copy.has(1) && !copy.has(4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 07: Copy constructor on empty set */
    {
        report.total++;
        stimela::set<int> original;
        stimela::set<int> copy(original);
        bool ok = (copy.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Copy constructor on empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Copy constructor on empty set\033[0m\n");
        }
    }

    /* Test 08: Move constructor transfers elements and resets source */
    {
        report.total++;
        stimela::set<int> source({5, 10, 15});
        stimela::set<int> dest(static_cast<stimela::set<int>&&>(source));
        bool ok = (dest.size() == 3) && dest.has(5) && dest.has(10) && dest.has(15) && (source.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Move constructor transfers elements and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Move constructor transfers elements and resets source\033[0m\n");
        }
    }

    /* Test 09: Move constructor on empty set */
    {
        report.total++;
        stimela::set<int> source;
        stimela::set<int> dest(static_cast<stimela::set<int>&&>(source));
        bool ok = (dest.size() == 0) && (source.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Move constructor on empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Move constructor on empty set\033[0m\n");
        }
    }

    /* Test 10: Destructor cleans up non-empty set on scope exit */
    {
        report.total++;
        {
            stimela::set<int> temp({1, 2, 3, 4, 5});
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Destructor cleans up non-empty set on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Destructor cleans up non-empty set on scope exit\033[0m\n");
        }
    }

    /* Test 11: add() inserts element into empty set */
    {
        report.total++;
        stimela::set<int> s;
        s.add(42);
        bool ok = (s.size() == 1) && s.has(42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: add() inserts element into empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: add() inserts element into empty set\033[0m\n");
        }
    }

    /* Test 12: add() inserts multiple distinct elements */
    {
        report.total++;
        stimela::set<int> s;
        s.add(1);
        s.add(2);
        s.add(3);
        bool ok = (s.size() == 3) && s.has(1) && s.has(2) && s.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: add() inserts multiple distinct elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: add() inserts multiple distinct elements\033[0m\n");
        }
    }

    /* Test 13: add() ignores duplicate element */
    {
        report.total++;
        stimela::set<int> s({1, 2});
        s.add(2);
        bool ok = (s.size() == 2) && s.has(1) && s.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: add() ignores duplicate element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: add() ignores duplicate element\033[0m\n");
        }
    }

    /* Test 14: clear() empties a non-empty set */
    {
        report.total++;
        stimela::set<int> s({1, 2, 3});
        s.clear();
        bool ok = (s.size() == 0) && !s.has(1) && !s.has(2) && !s.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: clear() empties a non-empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: clear() empties a non-empty set\033[0m\n");
        }
    }

    /* Test 15: clear() on an already empty set is safe */
    {
        report.total++;
        stimela::set<int> s;
        s.clear();
        bool ok = (s.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: clear() on an already empty set is safe\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: clear() on an already empty set is safe\033[0m\n");
        }
    }

    /* Test 16: add() works normally after clear() */
    {
        report.total++;
        stimela::set<int> s({1, 2, 3});
        s.clear();
        s.add(99);
        bool ok = (s.size() == 1) && s.has(99) && !s.has(1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: add() works normally after clear()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: add() works normally after clear()\033[0m\n");
        }
    }

    /* Test 17: remove() deletes existing element and returns true */
    {
        report.total++;
        stimela::set<int> s({1, 2, 3});
        bool removed = s.remove(2);
        bool ok = removed && (s.size() == 2) && s.has(1) && !s.has(2) && s.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: remove() deletes existing element and returns true\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: remove() deletes existing element and returns true\033[0m\n");
        }
    }

    /* Test 18: remove() deletes first element */
    {
        report.total++;
        stimela::set<int> s({10, 20, 30});
        bool removed = s.remove(10);
        bool ok = removed && (s.size() == 2) && !s.has(10) && s.has(20) && s.has(30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: remove() deletes first element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: remove() deletes first element\033[0m\n");
        }
    }

    /* Test 19: remove() deletes last element */
    {
        report.total++;
        stimela::set<int> s({10, 20, 30});
        bool removed = s.remove(30);
        bool ok = removed && (s.size() == 2) && s.has(10) && s.has(20) && !s.has(30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: remove() deletes last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: remove() deletes last element\033[0m\n");
        }
    }

    /* Test 20: remove() deletes only element leaving set empty */
    {
        report.total++;
        stimela::set<int> s({7});
        bool removed = s.remove(7);
        bool ok = removed && (s.size() == 0) && !s.has(7);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: remove() deletes only element leaving set empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: remove() deletes only element leaving set empty\033[0m\n");
        }
    }

    /* Test 21: remove() returns false for non-existent element */
    {
        report.total++;
        stimela::set<int> s({1, 2, 3});
        bool removed = s.remove(99);
        bool ok = !removed && (s.size() == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: remove() returns false for non-existent element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: remove() returns false for non-existent element\033[0m\n");
        }
    }

    /* Test 22: remove() returns false on empty set */
    {
        report.total++;
        stimela::set<int> s;
        bool removed = s.remove(1);
        bool ok = !removed && (s.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: remove() returns false on empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: remove() returns false on empty set\033[0m\n");
        }
    }

    /* Test 23: remove() returns false when removing same element twice */
    {
        report.total++;
        stimela::set<int> s({1, 2});
        bool first = s.remove(1);
        bool second = s.remove(1);
        bool ok = first && !second && (s.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: remove() returns false when removing same element twice\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: remove() returns false when removing same element twice\033[0m\n");
        }
    }

    /* Test 24: has() returns true for present elements */
    {
        report.total++;
        stimela::set<int> s({4, 8, 15});
        bool ok = s.has(4) && s.has(8) && s.has(15);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: has() returns true for present elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: has() returns true for present elements\033[0m\n");
        }
    }

    /* Test 25: has() returns false for absent element */
    {
        report.total++;
        stimela::set<int> s({4, 8, 15});
        bool ok = !s.has(16);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: has() returns false for absent element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: has() returns false for absent element\033[0m\n");
        }
    }

    /* Test 26: has() returns false on empty set */
    {
        report.total++;
        stimela::set<int> s;
        bool ok = !s.has(0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: has() returns false on empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: has() returns false on empty set\033[0m\n");
        }
    }

    /* Test 27: size() reflects additions and removals accurately */
    {
        report.total++;
        stimela::set<int> s;
        bool ok = (s.size() == 0);
        s.add(1);
        ok = ok && (s.size() == 1);
        s.add(2);
        ok = ok && (s.size() == 2);
        s.remove(1);
        ok = ok && (s.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: size() reflects additions and removals accurately\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: size() reflects additions and removals accurately\033[0m\n");
        }
    }

    /* Test 28: difference() returns elements in this set not in other */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3, 4});
        stimela::set<int> b({3, 4, 5, 6});
        stimela::set<int> res = a.difference(b);
        bool ok = (res.size() == 2) && res.has(1) && res.has(2) && !res.has(3) && !res.has(4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: difference() returns elements in this set not in other\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: difference() returns elements in this set not in other\033[0m\n");
        }
    }

    /* Test 29: difference() of disjoint sets returns all elements of this set */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({3, 4});
        stimela::set<int> res = a.difference(b);
        bool ok = (res.size() == 2) && res.has(1) && res.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: difference() of disjoint sets returns all elements of this set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: difference() of disjoint sets returns all elements of this set\033[0m\n");
        }
    }

    /* Test 30: difference() of identical sets returns empty set */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        stimela::set<int> res = a.difference(b);
        bool ok = (res.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: difference() of identical sets returns empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: difference() of identical sets returns empty set\033[0m\n");
        }
    }

    /* Test 31: difference() with empty other returns copy of this set */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b;
        stimela::set<int> res = a.difference(b);
        bool ok = (res.size() == 3) && res.has(1) && res.has(2) && res.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: difference() with empty other returns copy of this set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: difference() with empty other returns copy of this set\033[0m\n");
        }
    }

    /* Test 32: difference() on empty set returns empty set */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b({1, 2});
        stimela::set<int> res = a.difference(b);
        bool ok = (res.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: difference() on empty set returns empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: difference() on empty set returns empty set\033[0m\n");
        }
    }

    /* Test 33: difference() does not mutate either operand */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({2, 3, 4});
        stimela::set<int> res = a.difference(b);
        (void)res;
        bool ok = (a.size() == 3) && (b.size() == 3) && a.has(2) && b.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: difference() does not mutate either operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: difference() does not mutate either operand\033[0m\n");
        }
    }

    /* Test 34: intersection() returns common elements of overlapping sets */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3, 4});
        stimela::set<int> b({3, 4, 5, 6});
        stimela::set<int> res = a.intersection(b);
        bool ok = (res.size() == 2) && res.has(3) && res.has(4) && !res.has(1) && !res.has(5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: intersection() returns common elements of overlapping sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: intersection() returns common elements of overlapping sets\033[0m\n");
        }
    }

    /* Test 35: intersection() of disjoint sets returns empty set */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({3, 4});
        stimela::set<int> res = a.intersection(b);
        bool ok = (res.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: intersection() of disjoint sets returns empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: intersection() of disjoint sets returns empty set\033[0m\n");
        }
    }

    /* Test 36: intersection() of identical sets returns equal set */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        stimela::set<int> res = a.intersection(b);
        bool ok = (res.size() == 3) && res.has(1) && res.has(2) && res.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: intersection() of identical sets returns equal set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: intersection() of identical sets returns equal set\033[0m\n");
        }
    }

    /* Test 37: intersection() with empty set returns empty set */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b;
        stimela::set<int> res = a.intersection(b);
        bool ok = (res.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: intersection() with empty set returns empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: intersection() with empty set returns empty set\033[0m\n");
        }
    }

    /* Test 38: intersection() does not mutate either operand */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({2, 3, 4});
        stimela::set<int> res = a.intersection(b);
        (void)res;
        bool ok = (a.size() == 3) && (b.size() == 3) && a.has(1) && b.has(4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: intersection() does not mutate either operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: intersection() does not mutate either operand\033[0m\n");
        }
    }

    /* Test 39: union_() combines overlapping sets without duplicates */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({3, 4, 5});
        stimela::set<int> res = a.union_(b);
        bool ok = (res.size() == 5) && res.has(1) && res.has(2) && res.has(3) && res.has(4) && res.has(5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: union_() combines overlapping sets without duplicates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: union_() combines overlapping sets without duplicates\033[0m\n");
        }
    }

    /* Test 40: union_() combines disjoint sets */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({3, 4});
        stimela::set<int> res = a.union_(b);
        bool ok = (res.size() == 4) && res.has(1) && res.has(2) && res.has(3) && res.has(4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: union_() combines disjoint sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: union_() combines disjoint sets\033[0m\n");
        }
    }

    /* Test 41: union_() with empty set returns copy of non-empty set */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b;
        stimela::set<int> res = a.union_(b);
        bool ok = (res.size() == 3) && res.has(1) && res.has(2) && res.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: union_() with empty set returns copy of non-empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: union_() with empty set returns copy of non-empty set\033[0m\n");
        }
    }

    /* Test 42: union_() of two empty sets returns empty set */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b;
        stimela::set<int> res = a.union_(b);
        bool ok = (res.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: union_() of two empty sets returns empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: union_() of two empty sets returns empty set\033[0m\n");
        }
    }

    /* Test 43: union_() does not mutate either operand */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({3, 4});
        stimela::set<int> res = a.union_(b);
        (void)res;
        bool ok = (a.size() == 2) && (b.size() == 2) && !a.has(3) && !b.has(1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: union_() does not mutate either operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: union_() does not mutate either operand\033[0m\n");
        }
    }

    /* Test 44: symmetricDifference() returns elements in either set but not both */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({2, 3, 4});
        stimela::set<int> res = a.symmetricDifference(b);
        bool ok = (res.size() == 2) && res.has(1) && res.has(4) && !res.has(2) && !res.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: symmetricDifference() returns elements in either set but not both\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: symmetricDifference() returns elements in either set but not both\033[0m\n");
        }
    }

    /* Test 45: symmetricDifference() of disjoint sets returns all elements from both */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({3, 4});
        stimela::set<int> res = a.symmetricDifference(b);
        bool ok = (res.size() == 4) && res.has(1) && res.has(2) && res.has(3) && res.has(4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: symmetricDifference() of disjoint sets returns all elements from both\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: symmetricDifference() of disjoint sets returns all elements from both\033[0m\n");
        }
    }

    /* Test 46: symmetricDifference() of identical sets returns empty set */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        stimela::set<int> res = a.symmetricDifference(b);
        bool ok = (res.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: symmetricDifference() of identical sets returns empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: symmetricDifference() of identical sets returns empty set\033[0m\n");
        }
    }

    /* Test 47: symmetricDifference() with empty set returns copy of non-empty set */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b;
        stimela::set<int> res = a.symmetricDifference(b);
        bool ok = (res.size() == 2) && res.has(1) && res.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: symmetricDifference() with empty set returns copy of non-empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: symmetricDifference() with empty set returns copy of non-empty set\033[0m\n");
        }
    }

    /* Test 48: symmetricDifference() does not mutate either operand */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({2, 3});
        stimela::set<int> res = a.symmetricDifference(b);
        (void)res;
        bool ok = (a.size() == 2) && (b.size() == 2) && a.has(2) && b.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: symmetricDifference() does not mutate either operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: symmetricDifference() does not mutate either operand\033[0m\n");
        }
    }

    /* Test 49: isDisjointFrom() returns true for sets with no common elements */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({4, 5, 6});
        bool ok = a.isDisjointFrom(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: isDisjointFrom() returns true for sets with no common elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: isDisjointFrom() returns true for sets with no common elements\033[0m\n");
        }
    }

    /* Test 50: isDisjointFrom() returns false when sets share an element */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({3, 4, 5});
        bool ok = !a.isDisjointFrom(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: isDisjointFrom() returns false when sets share an element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: isDisjointFrom() returns false when sets share an element\033[0m\n");
        }
    }

    /* Test 51: isDisjointFrom() returns true when one set is empty */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b;
        bool ok = a.isDisjointFrom(b) && b.isDisjointFrom(a);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: isDisjointFrom() returns true when one set is empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: isDisjointFrom() returns true when one set is empty\033[0m\n");
        }
    }

    /* Test 52: isDisjointFrom() returns true when both sets are empty */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b;
        bool ok = a.isDisjointFrom(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: isDisjointFrom() returns true when both sets are empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: isDisjointFrom() returns true when both sets are empty\033[0m\n");
        }
    }

    /* Test 53: isSubsetOf() returns true for proper subset */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({1, 2, 3, 4});
        bool ok = a.isSubsetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: isSubsetOf() returns true for proper subset\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: isSubsetOf() returns true for proper subset\033[0m\n");
        }
    }

    /* Test 54: isSubsetOf() returns true for identical sets */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        bool ok = a.isSubsetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: isSubsetOf() returns true for identical sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: isSubsetOf() returns true for identical sets\033[0m\n");
        }
    }

    /* Test 55: isSubsetOf() returns false when this set contains element not in other */
    {
        report.total++;
        stimela::set<int> a({1, 2, 5});
        stimela::set<int> b({1, 2, 3, 4});
        bool ok = !a.isSubsetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: isSubsetOf() returns false when this set contains element not in other\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: isSubsetOf() returns false when this set contains element not in other\033[0m\n");
        }
    }

    /* Test 56: isSubsetOf() returns true when this set is empty */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b({1, 2});
        bool ok = a.isSubsetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: isSubsetOf() returns true when this set is empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: isSubsetOf() returns true when this set is empty\033[0m\n");
        }
    }

    /* Test 57: isSubsetOf() returns false when non-empty set is checked against empty set */
    {
        report.total++;
        stimela::set<int> a({1});
        stimela::set<int> b;
        bool ok = !a.isSubsetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: isSubsetOf() returns false when non-empty set is checked against empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: isSubsetOf() returns false when non-empty set is checked against empty set\033[0m\n");
        }
    }

    /* Test 58: isSubsetOf() returns true when both sets are empty */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b;
        bool ok = a.isSubsetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: isSubsetOf() returns true when both sets are empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: isSubsetOf() returns true when both sets are empty\033[0m\n");
        }
    }

    /* Test 59: isSupersetOf() returns true for proper superset */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3, 4});
        stimela::set<int> b({2, 3});
        bool ok = a.isSupersetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: isSupersetOf() returns true for proper superset\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: isSupersetOf() returns true for proper superset\033[0m\n");
        }
    }

    /* Test 60: isSupersetOf() returns true for identical sets */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        bool ok = a.isSupersetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: isSupersetOf() returns true for identical sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: isSupersetOf() returns true for identical sets\033[0m\n");
        }
    }

    /* Test 61: isSupersetOf() returns false when other contains element not in this */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({2, 3, 4});
        bool ok = !a.isSupersetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: isSupersetOf() returns false when other contains element not in this\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: isSupersetOf() returns false when other contains element not in this\033[0m\n");
        }
    }

    /* Test 62: isSupersetOf() returns true when other is empty */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b;
        bool ok = a.isSupersetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: isSupersetOf() returns true when other is empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: isSupersetOf() returns true when other is empty\033[0m\n");
        }
    }

    /* Test 63: isSupersetOf() returns false when this is empty and other is non-empty */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b({1});
        bool ok = !a.isSupersetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: isSupersetOf() returns false when this is empty and other is non-empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: isSupersetOf() returns false when this is empty and other is non-empty\033[0m\n");
        }
    }

    /* Test 64: isSupersetOf() returns true when both sets are empty */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b;
        bool ok = a.isSupersetOf(b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: isSupersetOf() returns true when both sets are empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: isSupersetOf() returns true when both sets are empty\033[0m\n");
        }
    }

    /* Test 65: entries() returns array with all elements of set */
    {
        report.total++;
        stimela::set<int> s({10, 20, 30});
        stimela::array<int> arr = s.entries();
        bool found10 = false;
        bool found20 = false;
        bool found30 = false;
        for (size_t i = 0; i < arr.length(); i++) {
            if (arr[i] == 10) found10 = true;
            if (arr[i] == 20) found20 = true;
            if (arr[i] == 30) found30 = true;
        }
        bool ok = (arr.length() == 3) && found10 && found20 && found30;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: entries() returns array with all elements of set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: entries() returns array with all elements of set\033[0m\n");
        }
    }

    /* Test 66: entries() on empty set returns empty array */
    {
        report.total++;
        stimela::set<int> s;
        stimela::array<int> arr = s.entries();
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: entries() on empty set returns empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: entries() on empty set returns empty array\033[0m\n");
        }
    }

    /* Test 67: values() returns array with all elements of set */
    {
        report.total++;
        stimela::set<int> s({5, 15, 25});
        stimela::array<int> arr = s.values();
        bool found5 = false;
        bool found15 = false;
        bool found25 = false;
        for (size_t i = 0; i < arr.length(); i++) {
            if (arr[i] == 5) found5 = true;
            if (arr[i] == 15) found15 = true;
            if (arr[i] == 25) found25 = true;
        }
        bool ok = (arr.length() == 3) && found5 && found15 && found25;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: values() returns array with all elements of set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: values() returns array with all elements of set\033[0m\n");
        }
    }

    /* Test 68: values() on empty set returns empty array */
    {
        report.total++;
        stimela::set<int> s;
        stimela::array<int> arr = s.values();
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: values() on empty set returns empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: values() on empty set returns empty array\033[0m\n");
        }
    }

    /* Test 69: keys() returns sequential indices 0..length-1 for non-empty set */
    {
        report.total++;
        stimela::set<int> s({100, 200, 300});
        stimela::array<size_t> k = s.keys();
        bool ok = (k.length() == 3) && (k[0] == 0) && (k[1] == 1) && (k[2] == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: keys() returns sequential indices 0..length-1 for non-empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: keys() returns sequential indices 0..length-1 for non-empty set\033[0m\n");
        }
    }

    /* Test 70: keys() on empty set returns empty array */
    {
        report.total++;
        stimela::set<int> s;
        stimela::array<size_t> k = s.keys();
        bool ok = (k.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: keys() on empty set returns empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: keys() on empty set returns empty array\033[0m\n");
        }
    }

    /* Test 71: forEach() invokes callback once per element */
    {
        report.total++;
        stimela::set<int> s({2, 4, 6});
        static size_t call_count = 0;
        static int sum = 0;
        call_count = 0;
        sum = 0;
        s.forEach([](const int& element, const size_t index) {
            (void)index;
            call_count++;
            sum += element;
        });
        bool ok = (call_count == 3) && (sum == 12);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: forEach() invokes callback once per element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: forEach() invokes callback once per element\033[0m\n");
        }
    }

    /* Test 72: forEach() passes sequential indices starting from 0 */
    {
        report.total++;
        stimela::set<int> s({10, 20, 30, 40});
        static size_t expected_index = 0;
        static bool indices_ok = true;
        expected_index = 0;
        indices_ok = true;
        s.forEach([](const int& element, const size_t index) {
            (void)element;
            if (index != expected_index) {
                indices_ok = false;
            }
            expected_index++;
        });
        bool ok = indices_ok && (expected_index == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: forEach() passes sequential indices starting from 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: forEach() passes sequential indices starting from 0\033[0m\n");
        }
    }

    /* Test 73: forEach() does not invoke callback on empty set */
    {
        report.total++;
        stimela::set<int> s;
        static size_t call_count = 0;
        call_count = 0;
        s.forEach([](const int& element, const size_t index) {
            (void)element;
            (void)index;
            call_count++;
        });
        bool ok = (call_count == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: forEach() does not invoke callback on empty set\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: forEach() does not invoke callback on empty set\033[0m\n");
        }
    }

    /* Test 74: Copy assignment copies elements and overwrites previous content */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({99});
        b = a;
        bool ok = (b.size() == 3) && b.has(1) && b.has(2) && b.has(3) && !b.has(99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: Copy assignment copies elements and overwrites previous content\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: Copy assignment copies elements and overwrites previous content\033[0m\n");
        }
    }

    /* Test 75: Copy assignment performs deep copy */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b;
        b = a;
        a.add(3);
        a.remove(1);
        bool ok = (b.size() == 2) && b.has(1) && b.has(2) && !b.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: Copy assignment performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: Copy assignment performs deep copy\033[0m\n");
        }
    }

    /* Test 76: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::set<int> a({7, 8, 9});
        stimela::set<int>* alias = &a;
        a = *alias;
        bool ok = (a.size() == 3) && a.has(7) && a.has(8) && a.has(9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 77: Move assignment transfers ownership and resets source */
    {
        report.total++;
        stimela::set<int> a({10, 20, 30});
        stimela::set<int> b({99});
        b = static_cast<stimela::set<int>&&>(a);
        bool ok = (b.size() == 3) && b.has(10) && b.has(20) && b.has(30) && !b.has(99) && (a.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: Move assignment transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: Move assignment transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 78: operator== returns true for equal sets in same order */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: operator== returns true for equal sets in same order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: operator== returns true for equal sets in same order\033[0m\n");
        }
    }

    /* Test 79: operator== returns true for equal sets inserted in different order */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({3, 1, 2});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: operator== returns true for equal sets inserted in different order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: operator== returns true for equal sets inserted in different order\033[0m\n");
        }
    }

    /* Test 80: operator== returns false for sets with different elements */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 4});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: operator== returns false for sets with different elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: operator== returns false for sets with different elements\033[0m\n");
        }
    }

    /* Test 81: operator== returns false for sets with different sizes */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({1, 2, 3});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: operator== returns false for sets with different sizes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: operator== returns false for sets with different sizes\033[0m\n");
        }
    }

    /* Test 82: operator== returns true for two empty sets */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: operator== returns true for two empty sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: operator== returns true for two empty sets\033[0m\n");
        }
    }

    /* Test 83: operator!= returns true for sets with different elements */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 4});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: operator!= returns true for sets with different elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: operator!= returns true for sets with different elements\033[0m\n");
        }
    }

    /* Test 84: operator!= returns true for sets with different sizes */
    {
        report.total++;
        stimela::set<int> a({1, 2});
        stimela::set<int> b({1, 2, 3});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: operator!= returns true for sets with different sizes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: operator!= returns true for sets with different sizes\033[0m\n");
        }
    }

    /* Test 85: operator!= returns false for equal sets */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({1, 2, 3});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: operator!= returns false for equal sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: operator!= returns false for equal sets\033[0m\n");
        }
    }

    /* Test 86: operator!= returns false for equal sets in different order */
    {
        report.total++;
        stimela::set<int> a({1, 2, 3});
        stimela::set<int> b({2, 3, 1});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: operator!= returns false for equal sets in different order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: operator!= returns false for equal sets in different order\033[0m\n");
        }
    }

    /* Test 87: operator!= returns false for two empty sets */
    {
        report.total++;
        stimela::set<int> a;
        stimela::set<int> b;
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: operator!= returns false for two empty sets\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: operator!= returns false for two empty sets\033[0m\n");
        }
    }

    /* Test 88: Template instantiation works with char type */
    {
        report.total++;
        stimela::set<char> s({'a', 'b', 'a', 'c'});
        bool ok = (s.size() == 3) && s.has('a') && s.has('b') && s.has('c') && !s.has('d');
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: Template instantiation works with char type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: Template instantiation works with char type\033[0m\n");
        }
    }

    /* Test 89: Template instantiation works with uint64_t type */
    {
        report.total++;
        stimela::set<uint64_t> s({0ULL, 42ULL, UINT64_MAX});
        bool ok = (s.size() == 3) && s.has(0ULL) && s.has(42ULL) && s.has(UINT64_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: Template instantiation works with uint64_t type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: Template instantiation works with uint64_t type\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}