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

    {
        stimela::set<int> s;
        bool ok = (s.size() == 0 && s.entries().length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty set with size 0" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty set with size 0" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> arr = {1, 2, 2, 3, 1, 4, 3};
        stimela::set<int> s(arr);
        bool ok = (s.size() == 4 && s.has(1) && s.has(2) && s.has(3) && s.has(4) && !s.has(5));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Array constructor inserts unique elements and drops duplicates" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Array constructor inserts unique elements and drops duplicates" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> orig;
        orig.add(1);
        orig.add(2);
        stimela::set<int> copy(orig);
        copy.add(3);
        bool ok = (orig.size() == 2 && !orig.has(3) && copy.size() == 3 && copy.has(3));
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
        stimela::set<int> src;
        src.add(10);
        src.add(20);
        stimela::set<int> moved((stimela::set<int>&&)(src));
        bool ok = (moved.size() == 2 && moved.has(10) && moved.has(20) && src.size() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and empties moved-from set" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and empties moved-from set" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> s;
        s.add(5);
        s.add(10);
        s.add(5); // duplicate
        bool ok = (s.size() == 2 && s.has(5) && s.has(10) && !s.has(99));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: add() ignores duplicates and has() accurately reports membership" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: add() ignores duplicates and has() accurately reports membership" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> s;
        s.add(1);
        s.add(2);
        s.add(3);
        bool r_missing = s.remove(99);
        bool r_mid = s.remove(2);
        bool r_first = s.remove(1);
        bool r_last = s.remove(3);
        bool r_empty = s.remove(3);
        bool ok = (!r_missing && r_mid && r_first && r_last && !r_empty && s.size() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: remove() deletes existing elements and returns false when absent" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: remove() deletes existing elements and returns false when absent" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> s;
        s.add(1);
        s.add(2);
        s.add(3);
        s.clear();
        bool ok = (s.size() == 0 && !s.has(1) && !s.has(2) && !s.has(3));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: clear() removes all elements and resets size to 0" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: clear() removes all elements and resets size to 0" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> s;
        s.add(10);
        s.add(20);
        s.add(30);
        stimela::array<int> e = s.entries();
        e = e.splice(e.length(), 0, 40); // mutate returned copy
        bool ok = (e.length() == 4 && s.size() == 3 && !s.has(40) &&
                   e.includes(10, 0) && e.includes(20, 0) && e.includes(30, 0));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: entries() returns independent array copy of set elements" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: entries() returns independent array copy of set elements" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2); a.add(3); a.add(4);
        stimela::set<int> b;
        b.add(3); b.add(4); b.add(5);
        stimela::set<int> d = a.difference(b);
        bool ok = (d.size() == 2 && d.has(1) && d.has(2) && !d.has(3) && !d.has(4) && !d.has(5) &&
                   a.size() == 4);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: difference() returns elements in receiver absent from other" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: difference() returns elements in receiver absent from other" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2); a.add(3);
        stimela::set<int> b;
        b.add(2); b.add(3); b.add(4);
        stimela::set<int> inter = a.intersection(b);
        bool ok = (inter.size() == 2 && inter.has(2) && inter.has(3) &&
                   !inter.has(1) && !inter.has(4));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: intersection() returns common elements without mutating inputs" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: intersection() returns common elements without mutating inputs" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2); a.add(3);
        stimela::set<int> b;
        b.add(2); b.add(3); b.add(4);
        stimela::set<int> sym = a.symmetricDifference(b);
        bool ok = (sym.size() == 2 && sym.has(1) && sym.has(4) && !sym.has(2) && !sym.has(3));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: symmetricDifference() returns elements unique to either set" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: symmetricDifference() returns elements unique to either set" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2);
        stimela::set<int> b;
        b.add(2); b.add(3);
        stimela::set<int> u = a.setUnion(b);
        bool ok = (u.size() == 3 && u.has(1) && u.has(2) && u.has(3) && a.size() == 2 && b.size() == 2);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: setUnion() merges both sets with duplicates removed" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: setUnion() merges both sets with duplicates removed" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2);
        stimela::set<int> b;
        b.add(3); b.add(4);
        stimela::set<int> c;
        c.add(2); c.add(5);
        stimela::set<int> empty;
        bool ok = (a.isDisjointFrom(b) && !a.isDisjointFrom(c) && a.isDisjointFrom(empty));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: isDisjointFrom() correctly identifies non-overlapping sets" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: isDisjointFrom() correctly identifies non-overlapping sets" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> sub;
        sub.add(1); sub.add(2);
        stimela::set<int> sup;
        sup.add(1); sup.add(2); sup.add(3);
        stimela::set<int> other;
        other.add(1); other.add(4);
        stimela::set<int> empty;
        bool ok = (sub.isSubsetOf(sup) && !sup.isSubsetOf(sub) && !other.isSubsetOf(sup) &&
                   empty.isSubsetOf(sub) && sub.isSubsetOf(sub) &&
                   sup.isSupersetOf(sub) && !sub.isSupersetOf(sup) && !sup.isSupersetOf(other) &&
                   sub.isSupersetOf(empty) && sub.isSupersetOf(sub));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: isSubsetOf() and isSupersetOf() handle proper, equal, and empty sets" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: isSubsetOf() and isSupersetOf() handle proper, equal, and empty sets" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2);
        stimela::set<int> b;
        b.add(99);
        b = a;
        b = b;
        bool ok = (b.size() == 2 && b.has(1) && b.has(2) && !b.has(99) && a.size() == 2);

        stimela::set<int> c;
        c = (stimela::set<int>&&)(a);
        c = (stimela::set<int>&&)(c);
        ok = ok && (c.size() == 2 && c.has(1) && c.has(2) && a.size() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy and move assignment operators handle normal and self-assignment" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy and move assignment operators handle normal and self-assignment" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<int> a;
        a.add(1); a.add(2); a.add(3);
        stimela::set<int> b;
        b.add(3); b.add(1); b.add(2);
        stimela::set<int> c;
        c.add(1); c.add(2); c.add(4);
        stimela::set<int> d;
        d.add(1); d.add(2);
        bool ok = ((a == b) && !(a != b) && !(a == c) && (a != c) && !(a == d) && (a != d));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: operator== and operator!= compare membership independent of order" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: operator== and operator!= compare membership independent of order" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::set<stimela::string> s;
        s.add("alpha");
        s.add("beta");
        s.add("alpha");
        bool removed = s.remove("beta");
        bool ok = (removed && s.size() == 1 && s.has("alpha") && !s.has("beta"));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Set works cleanly with stimela::string elements" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Set works cleanly with stimela::string elements" COLOR_RESET "\n", test_num);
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