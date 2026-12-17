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
        stimela::map<int, int> m;
        bool ok = (m.size() == 0 && m.entries().length() == 0 &&
                   m.keys().length() == 0 && m.values().length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty map with size 0" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty map with size 0" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(1, 100);
        m.set(2, 200);
        m.set(3, 300);
        bool ok = (m.size() == 3 &&
                   m.has(1) && m.has(2) && m.has(3) && !m.has(4) &&
                   m.get(1) == 100 && m.get(2) == 200 && m.get(3) == 300 &&
                   m.get(99) == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: set(), has(), and get() insert entries and retrieve values or default U()" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: set(), has(), and get() insert entries and retrieve values or default U()" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(1, 10);
        m.set(2, 20);
        m.set(1, 99);
        bool ok = (m.size() == 2 && m.get(1) == 99 && m.get(2) == 20);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: set() updates existing key value without increasing map size" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: set() updates existing key value without increasing map size" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(1, 10);
        int existing = m.getOrSet(1, 500);
        int inserted = m.getOrSet(2, 200);
        bool ok = (existing == 10 && inserted == 200 &&
                   m.size() == 2 && m.get(1) == 10 && m.get(2) == 200);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: getOrSet() returns existing value or inserts and returns default" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: getOrSet() returns existing value or inserts and returns default" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(1, 10);
        m.set(2, 20);
        m.set(3, 30);
        bool r_missing = m.remove(99);
        bool r_mid = m.remove(2);
        bool r_first = m.remove(1);
        bool r_last = m.remove(3);
        bool r_empty = m.remove(3);
        bool ok = (!r_missing && r_mid && r_first && r_last && !r_empty &&
                   m.size() == 0 && !m.has(1) && !m.has(2) && !m.has(3));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: remove() deletes existing keys and returns false when absent" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: remove() deletes existing keys and returns false when absent" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(1, 10);
        m.set(2, 20);
        m.clear();
        bool ok = (m.size() == 0 && !m.has(1) && !m.has(2));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: clear() removes all entries and resets size to 0" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: clear() removes all entries and resets size to 0" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(1, 10);
        m.set(2, 20);
        stimela::array<struct stimela::pair<int, int>> e = m.entries();
        struct stimela::pair<int, int> extra{3, 30};
        e = e.splice(e.length(), 0, extra); // mutate returned copy
        bool ok = (e.length() == 3 && m.size() == 2 && !m.has(3) &&
                   e.at(0).key == 1 && e.at(0).value == 10 &&
                   e.at(1).key == 2 && e.at(1).value == 20);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: entries() returns independent array copy of key-value pairs" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: entries() returns independent array copy of key-value pairs" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> m;
        m.set(10, 100);
        m.set(20, 200);
        m.set(30, 300);
        stimela::array<int> k = m.keys();
        stimela::array<int> v = m.values();
        bool ok = (k.length() == 3 && v.length() == 3 &&
                   k.at(0) == 10 && k.at(1) == 20 && k.at(2) == 30 &&
                   v.at(0) == 100 && v.at(1) == 200 && v.at(2) == 300);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: keys() and values() return matching arrays in insertion order" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: keys() and values() return matching arrays in insertion order" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> orig;
        orig.set(1, 10);
        orig.set(2, 20);
        stimela::map<int, int> copy(orig);
        copy.set(1, 99);
        copy.set(3, 30);
        bool ok = (orig.size() == 2 && orig.get(1) == 10 && !orig.has(3) &&
                   copy.size() == 3 && copy.get(1) == 99 && copy.get(3) == 30);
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
        stimela::map<int, int> src;
        src.set(1, 10);
        src.set(2, 20);
        stimela::map<int, int> moved((stimela::map<int, int>&&)(src));
        bool ok = (moved.size() == 2 && moved.get(1) == 10 && moved.get(2) == 20 &&
                   src.size() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and empties moved-from map" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and empties moved-from map" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<int, int> a;
        a.set(1, 10);
        a.set(2, 20);
        stimela::map<int, int> b;
        b.set(99, 999);
        b = a;
        b = b;
        bool ok = (b.size() == 2 && b.get(1) == 10 && b.get(2) == 20 && !b.has(99) &&
                   a.size() == 2);

        stimela::map<int, int> c;
        c = (stimela::map<int, int>&&)(a);
        c = (stimela::map<int, int>&&)(c);
        ok = ok && (c.size() == 2 && c.get(1) == 10 && c.get(2) == 20 && a.size() == 0);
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
        stimela::map<int, int> target;
        target.set(1, 10);
        target.set(2, 20);
        stimela::map<int, int> source;
        source.set(2, 200);
        source.set(3, 300);
        stimela::map<int, int> merged = stimela::map<int, int>::assign(target, source);
        bool ok = (merged.size() == 3 &&
                   merged.get(1) == 10 && merged.get(2) == 200 && merged.get(3) == 300 &&
                   target.size() == 2 && target.get(2) == 20 &&
                   source.size() == 2);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: assign() merges source into copy of target and overwrites duplicates" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: assign() merges source into copy of target and overwrites duplicates" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<struct stimela::pair<int, int>> arr;
        struct stimela::pair<int, int> p1{1, 10};
        struct stimela::pair<int, int> p2{2, 20};
        struct stimela::pair<int, int> p3{1, 99}; // overwrites key 1
        arr = arr.splice(arr.length(), 0, p1);
        arr = arr.splice(arr.length(), 0, p2);
        arr = arr.splice(arr.length(), 0, p3);
        stimela::map<int, int> m = stimela::map<int, int>::fromEntries(arr);
        bool ok = (m.size() == 2 && m.get(1) == 99 && m.get(2) == 20);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: fromEntries() builds map from pair array and overwrites duplicates" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: fromEntries() builds map from pair array and overwrites duplicates" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::array<int> items = {1, 2, 3, 4, 5, 6};
        const int (*parity)(const int&, size_t) = [](const int& el, size_t idx) -> const int {
            (void)idx;
            return el % 2;
        };
        stimela::map<int, stimela::array<int>> grouped = stimela::map<int, int>::groupBy(items, parity);
        stimela::map<int, stimela::array<int>> empty = stimela::map<int, int>::groupBy(items, nullptr);
        stimela::array<int> evens = grouped.get(0);
        stimela::array<int> odds = grouped.get(1);
        bool ok = (grouped.size() == 2 &&
                   evens.length() == 3 && evens.at(0) == 2 && evens.at(1) == 4 && evens.at(2) == 6 &&
                   odds.length() == 3 && odds.at(0) == 1 && odds.at(1) == 3 && odds.at(2) == 5 &&
                   empty.size() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: groupBy() groups elements by callback key and handles nullptr" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: groupBy() groups elements by callback key and handles nullptr" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::map<stimela::string, stimela::string> m;
        m.set("lang", "C++");
        m.set("lib", "stimela");
        m.set("lang", "C++11");
        bool removed = m.remove("lib");
        bool ok = (removed && m.size() == 1 &&
                   m.has("lang") && !m.has("lib") &&
                   m.get("lang") == stimela::string("C++11") &&
                   m.get("missing") == stimela::string(""));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Map works cleanly with stimela::string keys and values" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Map works cleanly with stimela::string keys and values" COLOR_RESET "\n", test_num);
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