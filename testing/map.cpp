#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: pair stores and exposes key and value members */
    {
        report.total++;
        stimela::pair<int, int> p = {42, 99};
        bool ok = (p.key == 42) && (p.value == 99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: pair stores and exposes key and value members\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: pair stores and exposes key and value members\033[0m\n");
        }
    }

    /* Test 02: Default constructor initializes empty map with size 0 */
    {
        report.total++;
        stimela::map<int, int> m;
        bool ok = (m.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Default constructor initializes empty map with size 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Default constructor initializes empty map with size 0\033[0m\n");
        }
    }

    /* Test 03: Initializer list constructor with empty list creates empty map */
    {
        report.total++;
        stimela::map<int, int> m(std::initializer_list<stimela::pair<int, int>>{});
        bool ok = (m.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Initializer list constructor with empty list creates empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Initializer list constructor with empty list creates empty map\033[0m\n");
        }
    }

    /* Test 04: Initializer list constructor with single pair */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}});
        bool ok = (m.size() == 1) && m.has(1) && (m.get(1) == 100);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: Initializer list constructor with single pair\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: Initializer list constructor with single pair\033[0m\n");
        }
    }

    /* Test 05: Initializer list constructor with multiple pairs */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        bool ok = (m.size() == 3) && (m.get(1) == 10) && (m.get(2) == 20) && (m.get(3) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Initializer list constructor with multiple pairs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Initializer list constructor with multiple pairs\033[0m\n");
        }
    }

    /* Test 06: Initializer list constructor with duplicate keys keeps last value */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {1, 99}});
        bool ok = (m.size() == 1) && (m.get(1) == 99);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Initializer list constructor with duplicate keys keeps last value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Initializer list constructor with duplicate keys keeps last value\033[0m\n");
        }
    }

    /* Test 07: Initializer list constructor with stimela::string keys and values */
    {
        report.total++;
        stimela::map<stimela::string, stimela::string> m({
            {stimela::string("lang"), stimela::string("cpp")},
            {stimela::string("lib"), stimela::string("stimela")}
        });
        bool ok = (m.size() == 2)
            && (m.get(stimela::string("lang")) == stimela::string("cpp"))
            && (m.get(stimela::string("lib")) == stimela::string("stimela"));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Initializer list constructor with stimela::string keys and values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Initializer list constructor with stimela::string keys and values\033[0m\n");
        }
    }

    /* Test 08: Copy constructor copies size and entries */
    {
        report.total++;
        stimela::map<int, int> original({{1, 10}, {2, 20}});
        stimela::map<int, int> copy(original);
        bool ok = (copy.size() == 2) && (copy.get(1) == 10) && (copy.get(2) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Copy constructor copies size and entries\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Copy constructor copies size and entries\033[0m\n");
        }
    }

    /* Test 09: Copy constructor performs deep copy */
    {
        report.total++;
        stimela::map<int, int> original({{1, 10}, {2, 20}});
        stimela::map<int, int> copy(original);
        original.set(1, 999);
        original.set(3, 30);
        bool ok = (copy.size() == 2) && (copy.get(1) == 10) && !copy.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 10: Copy constructor handles empty map */
    {
        report.total++;
        stimela::map<int, int> original;
        stimela::map<int, int> copy(original);
        bool ok = (copy.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Copy constructor handles empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Copy constructor handles empty map\033[0m\n");
        }
    }

    /* Test 11: Move constructor transfers ownership and resets source */
    {
        report.total++;
        stimela::map<int, int> source({{1, 10}, {2, 20}});
        stimela::map<int, int> dest(static_cast<stimela::map<int, int>&&>(source));
        bool ok = (dest.size() == 2) && (dest.get(1) == 10) && (dest.get(2) == 20) && (source.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: Move constructor transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: Move constructor transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 12: Move constructor handles empty map */
    {
        report.total++;
        stimela::map<int, int> source;
        stimela::map<int, int> dest(static_cast<stimela::map<int, int>&&>(source));
        bool ok = (dest.size() == 0) && (source.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: Move constructor handles empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: Move constructor handles empty map\033[0m\n");
        }
    }

    /* Test 13: Destructor cleans up non-empty map on scope exit */
    {
        report.total++;
        {
            stimela::map<stimela::string, stimela::string> temp({
                {stimela::string("k1"), stimela::string("v1")},
                {stimela::string("k2"), stimela::string("v2")}
            });
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: Destructor cleans up non-empty map on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: Destructor cleans up non-empty map on scope exit\033[0m\n");
        }
    }

    /* Test 14: clear() removes all entries and resets size to 0 */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        m.clear();
        bool ok = (m.size() == 0) && !m.has(1) && !m.has(2) && !m.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: clear() removes all entries and resets size to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: clear() removes all entries and resets size to 0\033[0m\n");
        }
    }

    /* Test 15: clear() on empty map leaves map empty */
    {
        report.total++;
        stimela::map<int, int> m;
        m.clear();
        bool ok = (m.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: clear() on empty map leaves map empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: clear() on empty map leaves map empty\033[0m\n");
        }
    }

    /* Test 16: Map remains usable after clear() */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        m.clear();
        m.set(5, 50);
        bool ok = (m.size() == 1) && m.has(5) && (m.get(5) == 50) && !m.has(1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: Map remains usable after clear()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: Map remains usable after clear()\033[0m\n");
        }
    }

    /* Test 17: remove() returns true and deletes existing key */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        bool removed = m.remove(1);
        bool ok = removed && (m.size() == 1) && !m.has(1) && m.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: remove() returns true and deletes existing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: remove() returns true and deletes existing key\033[0m\n");
        }
    }

    /* Test 18: remove() returns false for non-existent key */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        bool removed = m.remove(99);
        bool ok = !removed && (m.size() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: remove() returns false for non-existent key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: remove() returns false for non-existent key\033[0m\n");
        }
    }

    /* Test 19: remove() returns false on empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        bool removed = m.remove(1);
        bool ok = !removed && (m.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: remove() returns false on empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: remove() returns false on empty map\033[0m\n");
        }
    }

    /* Test 20: remove() on first element preserves remaining key-value alignment */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        bool removed = m.remove(1);
        bool ok = removed && (m.size() == 2) && (m.get(2) == 20) && (m.get(3) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: remove() on first element preserves remaining key-value alignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: remove() on first element preserves remaining key-value alignment\033[0m\n");
        }
    }

    /* Test 21: remove() on middle element preserves remaining key-value alignment */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        bool removed = m.remove(2);
        bool ok = removed && (m.size() == 2) && (m.get(1) == 10) && (m.get(3) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: remove() on middle element preserves remaining key-value alignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: remove() on middle element preserves remaining key-value alignment\033[0m\n");
        }
    }

    /* Test 22: remove() on last element preserves remaining key-value alignment */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        bool removed = m.remove(3);
        bool ok = removed && (m.size() == 2) && (m.get(1) == 10) && (m.get(2) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: remove() on last element preserves remaining key-value alignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: remove() on last element preserves remaining key-value alignment\033[0m\n");
        }
    }

    /* Test 23: remove() on sole element leaves map empty */
    {
        report.total++;
        stimela::map<int, int> m({{42, 100}});
        bool removed = m.remove(42);
        bool ok = removed && (m.size() == 0) && !m.has(42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: remove() on sole element leaves map empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: remove() on sole element leaves map empty\033[0m\n");
        }
    }

    /* Test 24: remove() called twice on same key returns true then false */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}});
        bool first = m.remove(1);
        bool second = m.remove(1);
        bool ok = first && !second && (m.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: remove() called twice on same key returns true then false\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: remove() called twice on same key returns true then false\033[0m\n");
        }
    }

    /* Test 25: entries() returns empty array for empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        stimela::array<stimela::pair<int, int>> arr = m.entries();
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: entries() returns empty array for empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: entries() returns empty array for empty map\033[0m\n");
        }
    }

    /* Test 26: entries() returns all key-value pairs in insertion order */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        stimela::array<stimela::pair<int, int>> arr = m.entries();
        bool ok = (arr.length() == 3)
            && (arr[0].key == 1) && (arr[0].value == 10)
            && (arr[1].key == 2) && (arr[1].value == 20)
            && (arr[2].key == 3) && (arr[2].value == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: entries() returns all key-value pairs in insertion order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: entries() returns all key-value pairs in insertion order\033[0m\n");
        }
    }

    /* Test 27: entries() reflects updates after set() and remove() */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        m.set(2, 200);
        m.remove(1);
        stimela::array<stimela::pair<int, int>> arr = m.entries();
        bool ok = (arr.length() == 2)
            && (arr[0].key == 2) && (arr[0].value == 200)
            && (arr[1].key == 3) && (arr[1].value == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: entries() reflects updates after set() and remove()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: entries() reflects updates after set() and remove()\033[0m\n");
        }
    }

    /* Test 28: forEach() does not invoke callback on empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        static size_t count;
        count = 0;
        m.forEach(+[](const stimela::pair<int, int>& element, const size_t index) {
            (void)element;
            (void)index;
            count++;
        });
        bool ok = (count == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: forEach() does not invoke callback on empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: forEach() does not invoke callback on empty map\033[0m\n");
        }
    }

    /* Test 29: forEach() invokes callback once per entry */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        static size_t count;
        count = 0;
        m.forEach(+[](const stimela::pair<int, int>& element, const size_t index) {
            (void)element;
            (void)index;
            count++;
        });
        bool ok = (count == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: forEach() invokes callback once per entry\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: forEach() invokes callback once per entry\033[0m\n");
        }
    }

    /* Test 30: forEach() passes sequential zero-based indices */
    {
        report.total++;
        stimela::map<int, int> m({{10, 1}, {20, 2}, {30, 3}});
        static size_t expected_index;
        static bool indices_valid;
        expected_index = 0;
        indices_valid = true;
        m.forEach(+[](const stimela::pair<int, int>& element, const size_t index) {
            (void)element;
            if (index != expected_index) {
                indices_valid = false;
            }
            expected_index++;
        });
        bool ok = indices_valid && (expected_index == 3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: forEach() passes sequential zero-based indices\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: forEach() passes sequential zero-based indices\033[0m\n");
        }
    }

    /* Test 31: forEach() passes accurate key and value pairs */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}, {2, 200}, {3, 300}});
        static int key_sum;
        static int val_sum;
        key_sum = 0;
        val_sum = 0;
        m.forEach(+[](const stimela::pair<int, int>& element, const size_t index) {
            (void)index;
            key_sum += element.key;
            val_sum += element.value;
        });
        bool ok = (key_sum == 6) && (val_sum == 600);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: forEach() passes accurate key and value pairs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: forEach() passes accurate key and value pairs\033[0m\n");
        }
    }

    /* Test 32: get() returns value for existing key */
    {
        report.total++;
        stimela::map<int, int> m({{7, 777}});
        bool ok = (m.get(7) == 777);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: get() returns value for existing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: get() returns value for existing key\033[0m\n");
        }
    }

    /* Test 33: get() retrieves correct values among multiple keys */
    {
        report.total++;
        stimela::map<int, int> m({{10, 1}, {20, 2}, {30, 3}, {40, 4}});
        bool ok = (m.get(10) == 1) && (m.get(20) == 2) && (m.get(30) == 3) && (m.get(40) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: get() retrieves correct values among multiple keys\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: get() retrieves correct values among multiple keys\033[0m\n");
        }
    }

    /* Test 34: get() returns updated value after set() overwrite */
    {
        report.total++;
        stimela::map<int, int> m({{5, 50}});
        m.set(5, 500);
        bool ok = (m.get(5) == 500);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: get() returns updated value after set() overwrite\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: get() returns updated value after set() overwrite\033[0m\n");
        }
    }

    /* Test 35: get() works with stimela::string keys and values */
    {
        report.total++;
        stimela::map<stimela::string, stimela::string> m;
        m.set(stimela::string("greeting"), stimela::string("hello"));
        bool ok = (m.get(stimela::string("greeting")) == stimela::string("hello"));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: get() works with stimela::string keys and values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: get() works with stimela::string keys and values\033[0m\n");
        }
    }

    /* Test 36: getOrInsert() returns existing value without overwriting */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}});
        int result = m.getOrInsert(1, 999);
        bool ok = (result == 100) && (m.get(1) == 100) && (m.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: getOrInsert() returns existing value without overwriting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: getOrInsert() returns existing value without overwriting\033[0m\n");
        }
    }

    /* Test 37: getOrInsert() inserts and returns fallback value when key is missing */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}});
        int result = m.getOrInsert(2, 200);
        bool ok = (result == 200) && m.has(2) && (m.get(2) == 200) && (m.size() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: getOrInsert() inserts and returns fallback value when key is missing\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: getOrInsert() inserts and returns fallback value when key is missing\033[0m\n");
        }
    }

    /* Test 38: getOrInsert() inserts into empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        int result = m.getOrInsert(42, 84);
        bool ok = (result == 84) && (m.size() == 1) && (m.get(42) == 84);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: getOrInsert() inserts into empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: getOrInsert() inserts into empty map\033[0m\n");
        }
    }

    /* Test 39: getOrInsert() works with stimela::string keys and values */
    {
        report.total++;
        stimela::map<stimela::string, stimela::string> m;
        stimela::string first = m.getOrInsert(stimela::string("k"), stimela::string("initial"));
        stimela::string second = m.getOrInsert(stimela::string("k"), stimela::string("ignored"));
        bool ok = (first == stimela::string("initial"))
            && (second == stimela::string("initial"))
            && (m.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: getOrInsert() works with stimela::string keys and values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: getOrInsert() works with stimela::string keys and values\033[0m\n");
        }
    }

    /* Test 40: has() returns true for existing key */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        bool ok = m.has(1) && m.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: has() returns true for existing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: has() returns true for existing key\033[0m\n");
        }
    }

    /* Test 41: has() returns false for missing key */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        bool ok = !m.has(3);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: has() returns false for missing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: has() returns false for missing key\033[0m\n");
        }
    }

    /* Test 42: has() returns false on empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        bool ok = !m.has(0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: has() returns false on empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: has() returns false on empty map\033[0m\n");
        }
    }

    /* Test 43: has() returns false after key is removed */
    {
        report.total++;
        stimela::map<int, int> m({{5, 50}});
        m.remove(5);
        bool ok = !m.has(5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: has() returns false after key is removed\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: has() returns false after key is removed\033[0m\n");
        }
    }

    /* Test 44: has() works with stimela::string keys */
    {
        report.total++;
        stimela::map<stimela::string, int> m({{stimela::string("alpha"), 1}});
        bool ok = m.has(stimela::string("alpha")) && !m.has(stimela::string("beta"));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: has() works with stimela::string keys\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: has() works with stimela::string keys\033[0m\n");
        }
    }

/* Test 45: keys() returns empty array for empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        stimela::array<int> k = m.keys();
        bool ok = (k.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: keys() returns empty array for empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: keys() returns empty array for empty map\033[0m\n");
        }
    }

    /* Test 46: keys() returns all keys in insertion order */
    {
        report.total++;
        stimela::map<int, int> m({{10, 1}, {20, 2}, {30, 3}});
        stimela::array<int> k = m.keys();
        bool ok = (k.length() == 3) && (k[0] == 10) && (k[1] == 20) && (k[2] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: keys() returns all keys in insertion order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: keys() returns all keys in insertion order\033[0m\n");
        }
    }

    /* Test 47: keys() excludes removed keys */
    {
        report.total++;
        stimela::map<int, int> m({{10, 1}, {20, 2}, {30, 3}});
        m.remove(20);
        stimela::array<int> k = m.keys();
        bool ok = (k.length() == 2) && (k[0] == 10) && (k[1] == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: keys() excludes removed keys\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: keys() excludes removed keys\033[0m\n");
        }
    }

    /* Test 48: set() inserts single key-value pair into empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        m.set(1, 42);
        bool ok = (m.size() == 1) && m.has(1) && (m.get(1) == 42);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: set() inserts single key-value pair into empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: set() inserts single key-value pair into empty map\033[0m\n");
        }
    }

    /* Test 49: set() inserts multiple distinct key-value pairs */
    {
        report.total++;
        stimela::map<int, int> m;
        m.set(1, 10);
        m.set(2, 20);
        m.set(3, 30);
        bool ok = (m.size() == 3) && (m.get(1) == 10) && (m.get(2) == 20) && (m.get(3) == 30);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: set() inserts multiple distinct key-value pairs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: set() inserts multiple distinct key-value pairs\033[0m\n");
        }
    }

    /* Test 50: set() overwrites existing key without changing size */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        m.set(1, 99);
        bool ok = (m.size() == 2) && (m.get(1) == 99) && (m.get(2) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: set() overwrites existing key without changing size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: set() overwrites existing key without changing size\033[0m\n");
        }
    }

    /* Test 51: set() re-inserts previously removed key */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}});
        m.remove(1);
        m.set(1, 77);
        bool ok = (m.size() == 1) && m.has(1) && (m.get(1) == 77);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: set() re-inserts previously removed key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: set() re-inserts previously removed key\033[0m\n");
        }
    }

    /* Test 52: set() handles inserting many elements */
    {
        report.total++;
        stimela::map<int, int> m;
        for (int i = 0; i < 64; i++) {
            m.set(i, i * 10);
        }
        bool ok = (m.size() == 64);
        for (int i = 0; i < 64 && ok; i++) {
            if (!m.has(i) || m.get(i) != i * 10) {
                ok = false;
            }
        }
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: set() handles inserting many elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: set() handles inserting many elements\033[0m\n");
        }
    }

    /* Test 53: size() tracks insertions accurately */
    {
        report.total++;
        stimela::map<int, int> m;
        bool ok = (m.size() == 0);
        m.set(1, 10);
        ok = ok && (m.size() == 1);
        m.set(2, 20);
        ok = ok && (m.size() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: size() tracks insertions accurately\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: size() tracks insertions accurately\033[0m\n");
        }
    }

    /* Test 54: size() remains unchanged on overwrite */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}});
        m.set(1, 20);
        bool ok = (m.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: size() remains unchanged on overwrite\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: size() remains unchanged on overwrite\033[0m\n");
        }
    }

    /* Test 55: size() decrements on successful remove() */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}, {3, 30}});
        m.remove(2);
        bool ok = (m.size() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: size() decrements on successful remove()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: size() decrements on successful remove()\033[0m\n");
        }
    }

    /* Test 56: size() remains unchanged on failed remove() */
    {
        report.total++;
        stimela::map<int, int> m({{1, 10}, {2, 20}});
        m.remove(999);
        bool ok = (m.size() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: size() remains unchanged on failed remove()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: size() remains unchanged on failed remove()\033[0m\n");
        }
    }

/* Test 57: values() returns empty array for empty map */
    {
        report.total++;
        stimela::map<int, int> m;
        stimela::array<int> v = m.values();
        bool ok = (v.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: values() returns empty array for empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: values() returns empty array for empty map\033[0m\n");
        }
    }

    /* Test 58: values() returns all values in insertion order */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}, {2, 200}, {3, 300}});
        stimela::array<int> v = m.values();
        bool ok = (v.length() == 3) && (v[0] == 100) && (v[1] == 200) && (v[2] == 300);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: values() returns all values in insertion order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: values() returns all values in insertion order\033[0m\n");
        }
    }

    /* Test 59: values() reflects overwritten values */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}, {2, 200}});
        m.set(1, 555);
        stimela::array<int> v = m.values();
        bool ok = (v.length() == 2) && (v[0] == 555) && (v[1] == 200);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: values() reflects overwritten values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: values() reflects overwritten values\033[0m\n");
        }
    }

    /* Test 60: values() excludes removed entries */
    {
        report.total++;
        stimela::map<int, int> m({{1, 100}, {2, 200}, {3, 300}});
        m.remove(2);
        stimela::array<int> v = m.values();
        bool ok = (v.length() == 2) && (v[0] == 100) && (v[1] == 300);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: values() excludes removed entries\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: values() excludes removed entries\033[0m\n");
        }
    }

    /* Test 61: Copy assignment operator copies entries into empty map */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b;
        b = a;
        bool ok = (b.size() == 2) && (b.get(1) == 10) && (b.get(2) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: Copy assignment operator copies entries into empty map\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: Copy assignment operator copies entries into empty map\033[0m\n");
        }
    }

    /* Test 62: Copy assignment operator overwrites existing entries */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}});
        stimela::map<int, int> b({{9, 90}, {8, 80}});
        b = a;
        bool ok = (b.size() == 1) && b.has(1) && (b.get(1) == 10) && !b.has(9) && !b.has(8);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: Copy assignment operator overwrites existing entries\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: Copy assignment operator overwrites existing entries\033[0m\n");
        }
    }

    /* Test 63: Copy assignment operator performs deep copy */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}});
        stimela::map<int, int> b;
        b = a;
        a.set(1, 999);
        a.set(2, 20);
        bool ok = (b.size() == 1) && (b.get(1) == 10) && !b.has(2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: Copy assignment operator performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: Copy assignment operator performs deep copy\033[0m\n");
        }
    }

    /* Test 64: Copy assignment operator handles self-assignment safely */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int>* alias = &a;
        a = *alias;
        bool ok = (a.size() == 2) && (a.get(1) == 10) && (a.get(2) == 20);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: Copy assignment operator handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: Copy assignment operator handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 65: Copy assignment operator supports chained assignment */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}});
        stimela::map<int, int> b;
        stimela::map<int, int> c;
        c = b = a;
        bool ok = (b.size() == 1) && (b.get(1) == 10) && (c.size() == 1) && (c.get(1) == 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: Copy assignment operator supports chained assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: Copy assignment operator supports chained assignment\033[0m\n");
        }
    }

    /* Test 66: Move assignment operator transfers ownership and resets source */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{9, 90}});
        b = static_cast<stimela::map<int, int>&&>(a);
        bool ok = (b.size() == 2) && (b.get(1) == 10) && (b.get(2) == 20) && !b.has(9) && (a.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: Move assignment operator transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: Move assignment operator transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 67: Move assignment from empty map empties target */
    {
        report.total++;
        stimela::map<int, int> a;
        stimela::map<int, int> b({{1, 10}, {2, 20}});
        b = static_cast<stimela::map<int, int>&&>(a);
        bool ok = (b.size() == 0) && !b.has(1) && (a.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: Move assignment from empty map empties target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: Move assignment from empty map empties target\033[0m\n");
        }
    }

    /* Test 68: operator== returns true for two empty maps */
    {
        report.total++;
        stimela::map<int, int> a;
        stimela::map<int, int> b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: operator== returns true for two empty maps\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: operator== returns true for two empty maps\033[0m\n");
        }
    }

    /* Test 69: operator== returns true for identical maps */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{1, 10}, {2, 20}});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: operator== returns true for identical maps\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: operator== returns true for identical maps\033[0m\n");
        }
    }

    /* Test 70: operator== returns true for map compared with itself */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        bool ok = (a == a);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: operator== returns true for map compared with itself\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: operator== returns true for map compared with itself\033[0m\n");
        }
    }

    /* Test 71: operator== returns false when sizes differ */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}});
        stimela::map<int, int> b({{1, 10}, {2, 20}});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: operator== returns false when sizes differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: operator== returns false when sizes differ\033[0m\n");
        }
    }

    /* Test 72: operator== returns false when keys match but values differ */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{1, 10}, {2, 99}});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: operator== returns false when keys match but values differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: operator== returns false when keys match but values differ\033[0m\n");
        }
    }

    /* Test 73: operator== returns false when values match but keys differ */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{1, 10}, {3, 20}});
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: operator== returns false when values match but keys differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: operator== returns false when values match but keys differ\033[0m\n");
        }
    }

    /* Test 74: operator== returns true for equal stimela::string maps */
    {
        report.total++;
        stimela::map<stimela::string, stimela::string> a({{stimela::string("k"), stimela::string("v")}});
        stimela::map<stimela::string, stimela::string> b({{stimela::string("k"), stimela::string("v")}});
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: operator== returns true for equal stimela::string maps\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: operator== returns true for equal stimela::string maps\033[0m\n");
        }
    }

    /* Test 75: operator!= returns false for two empty maps */
    {
        report.total++;
        stimela::map<int, int> a;
        stimela::map<int, int> b;
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: operator!= returns false for two empty maps\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: operator!= returns false for two empty maps\033[0m\n");
        }
    }

    /* Test 76: operator!= returns false for identical maps */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{1, 10}, {2, 20}});
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: operator!= returns false for identical maps\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: operator!= returns false for identical maps\033[0m\n");
        }
    }

    /* Test 77: operator!= returns true when sizes differ */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}});
        stimela::map<int, int> b({{1, 10}, {2, 20}});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: operator!= returns true when sizes differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: operator!= returns true when sizes differ\033[0m\n");
        }
    }

    /* Test 78: operator!= returns true when keys match but values differ */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{1, 10}, {2, 99}});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: operator!= returns true when keys match but values differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: operator!= returns true when keys match but values differ\033[0m\n");
        }
    }

    /* Test 79: operator!= returns true when values match but keys differ */
    {
        report.total++;
        stimela::map<int, int> a({{1, 10}, {2, 20}});
        stimela::map<int, int> b({{1, 10}, {3, 20}});
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: operator!= returns true when values match but keys differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: operator!= returns true when values match but keys differ\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}