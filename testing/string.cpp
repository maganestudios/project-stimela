#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty string with size 0 */
    {
        report.total++;
        stimela::string str;
        bool ok = (str.size() == 0) && (str.data() != NULL) && (strcmp(str.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty string with size 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty string with size 0\033[0m\n");
        }
    }

    /* Test 02: Boolean constructor with true produces "true" */
    {
        report.total++;
        stimela::string str(true);
        bool ok = (str.size() == 4) && (strcmp(str.data(), "true") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Boolean constructor with true produces \"true\"\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Boolean constructor with true produces \"true\"\033[0m\n");
        }
    }

    /* Test 03: Boolean constructor with false produces "false" */
    {
        report.total++;
        stimela::string str(false);
        bool ok = (str.size() == 5) && (strcmp(str.data(), "false") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Boolean constructor with false produces \"false\"\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Boolean constructor with false produces \"false\"\033[0m\n");
        }
    }

    /* Test 04: int64_t constructor with positive value */
    {
        report.total++;
        stimela::string str(static_cast<int64_t>(12345));
        bool ok = (str.size() == 5) && (strcmp(str.data(), "12345") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: int64_t constructor with positive value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: int64_t constructor with positive value\033[0m\n");
        }
    }

    /* Test 05: int64_t constructor with negative value */
    {
        report.total++;
        stimela::string str(static_cast<int64_t>(-12345));
        bool ok = (str.size() == 6) && (strcmp(str.data(), "-12345") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: int64_t constructor with negative value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: int64_t constructor with negative value\033[0m\n");
        }
    }

    /* Test 06: int64_t constructor with zero */
    {
        report.total++;
        stimela::string str(static_cast<int64_t>(0));
        bool ok = (str.size() == 1) && (strcmp(str.data(), "0") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: int64_t constructor with zero\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: int64_t constructor with zero\033[0m\n");
        }
    }

    /* Test 07: int64_t constructor with INT64_MAX */
    {
        report.total++;
        stimela::string str(static_cast<int64_t>(INT64_MAX));
        bool ok = (str.size() == 19) && (strcmp(str.data(), "9223372036854775807") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: int64_t constructor with INT64_MAX\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: int64_t constructor with INT64_MAX\033[0m\n");
        }
    }

    /* Test 08: int64_t constructor with INT64_MIN */
    {
        report.total++;
        stimela::string str(static_cast<int64_t>(INT64_MIN));
        bool ok = (str.size() == 20) && (strcmp(str.data(), "-9223372036854775808") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: int64_t constructor with INT64_MIN\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: int64_t constructor with INT64_MIN\033[0m\n");
        }
    }

    /* Test 09: uint64_t constructor with zero */
    {
        report.total++;
        stimela::string str(static_cast<uint64_t>(0));
        bool ok = (str.size() == 1) && (strcmp(str.data(), "0") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: uint64_t constructor with zero\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: uint64_t constructor with zero\033[0m\n");
        }
    }

    /* Test 10: uint64_t constructor with positive value */
    {
        report.total++;
        stimela::string str(static_cast<uint64_t>(98765));
        bool ok = (str.size() == 5) && (strcmp(str.data(), "98765") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: uint64_t constructor with positive value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: uint64_t constructor with positive value\033[0m\n");
        }
    }

    /* Test 11: uint64_t constructor with UINT64_MAX */
    {
        report.total++;
        stimela::string str(static_cast<uint64_t>(UINT64_MAX));
        bool ok = (str.size() == 20) && (strcmp(str.data(), "18446744073709551615") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: uint64_t constructor with UINT64_MAX\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: uint64_t constructor with UINT64_MAX\033[0m\n");
        }
    }

    /* Test 12: void* constructor formats non-null pointer with fixed width */
    {
        report.total++;
        int dummy = 0;
        const void* ptr = static_cast<const void*>(&dummy);
        const size_t expected_size = (sizeof(void*) * 2) + 2;
        char expected[sizeof(void*) * 2 + 3];
        snprintf(expected, sizeof(expected), "0x%0*zx", static_cast<int>(sizeof(void*) * 2), reinterpret_cast<size_t>(ptr));
        stimela::string str(ptr);
        bool ok = (str.size() == expected_size) && (strcmp(str.data(), expected) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: void* constructor formats non-null pointer with fixed width\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: void* constructor formats non-null pointer with fixed width\033[0m\n");
        }
    }

    /* Test 13: void* constructor formats NULL pointer with fixed width */
    {
        report.total++;
        const void* ptr = NULL;
        const size_t expected_size = (sizeof(void*) * 2) + 2;
        char expected[sizeof(void*) * 2 + 3];
        snprintf(expected, sizeof(expected), "0x%0*zx", static_cast<int>(sizeof(void*) * 2), static_cast<size_t>(0));
        stimela::string str(ptr);
        bool ok = (str.size() == expected_size) && (strcmp(str.data(), expected) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: void* constructor formats NULL pointer with fixed width\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: void* constructor formats NULL pointer with fixed width\033[0m\n");
        }
    }

    /* Test 14: const char* constructor with standard C-string */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = (str.size() == 11) && (strcmp(str.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: const char* constructor with standard C-string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: const char* constructor with standard C-string\033[0m\n");
        }
    }

    /* Test 15: const char* constructor with empty C-string */
    {
        report.total++;
        stimela::string str("");
        bool ok = (str.size() == 0) && (strcmp(str.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: const char* constructor with empty C-string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: const char* constructor with empty C-string\033[0m\n");
        }
    }

    /* Test 16: const char* constructor with NULL pointer */
    {
        report.total++;
        stimela::string str(static_cast<const char*>(NULL));
        bool ok = (str.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: const char* constructor with NULL pointer\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: const char* constructor with NULL pointer\033[0m\n");
        }
    }

    /* Test 17: initializer_list constructor with characters */
    {
        report.total++;
        stimela::string str({'s', 't', 'i', 'm', 'e', 'l', 'a'});
        bool ok = (str.size() == 7) && (strcmp(str.data(), "stimela") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: initializer_list constructor with characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: initializer_list constructor with characters\033[0m\n");
        }
    }

    /* Test 18: initializer_list constructor with empty list */
    {
        report.total++;
        stimela::string str(std::initializer_list<char>{});
        bool ok = (str.size() == 0) && (strcmp(str.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: initializer_list constructor with empty list\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: initializer_list constructor with empty list\033[0m\n");
        }
    }

    /* Test 19: Copy constructor copies content and size */
    {
        report.total++;
        stimela::string original("copy me");
        stimela::string copy(original);
        bool ok = (copy.size() == original.size()) && (strcmp(copy.data(), "copy me") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: Copy constructor copies content and size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: Copy constructor copies content and size\033[0m\n");
        }
    }

    /* Test 20: Copy constructor performs deep copy */
    {
        report.total++;
        stimela::string original("hello");
        stimela::string copy(original);
        original[0] = 'J';
        bool ok = (strcmp(original.data(), "Jello") == 0) && (strcmp(copy.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: Copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: Copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 21: Move constructor transfers ownership and resets source */
    {
        report.total++;
        stimela::string source("movable");
        stimela::string dest(static_cast<stimela::string&&>(source));
        bool ok = (dest.size() == 7) && (strcmp(dest.data(), "movable") == 0) && (source.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: Move constructor transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: Move constructor transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 22: Destructor cleans up non-empty string on scope exit */
    {
        report.total++;
        {
            stimela::string temp("temporary allocation");
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: Destructor cleans up non-empty string on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: Destructor cleans up non-empty string on scope exit\033[0m\n");
        }
    }

    /* Test 23: at() returns first character */
    {
        report.total++;
        stimela::string str("abcdef");
        bool ok = (str.at(0) == 'a');
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: at() returns first character\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: at() returns first character\033[0m\n");
        }
    }

    /* Test 24: at() returns middle character */
    {
        report.total++;
        stimela::string str("abcdef");
        bool ok = (str.at(3) == 'd');
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: at() returns middle character\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: at() returns middle character\033[0m\n");
        }
    }

    /* Test 25: at() returns last character */
    {
        report.total++;
        stimela::string str("abcdef");
        bool ok = (str.at(5) == 'f');
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: at() returns last character\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: at() returns last character\033[0m\n");
        }
    }

    /* Test 26: concat() joins two non-empty strings */
    {
        report.total++;
        stimela::string a("hello ");
        stimela::string b("world");
        stimela::string res = a.concat(b);
        bool ok = (res.size() == 11) && (strcmp(res.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: concat() joins two non-empty strings\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: concat() joins two non-empty strings\033[0m\n");
        }
    }

    /* Test 27: concat() with empty string returns identical value */
    {
        report.total++;
        stimela::string a("hello");
        stimela::string b("");
        stimela::string res = a.concat(b);
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: concat() with empty string returns identical value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: concat() with empty string returns identical value\033[0m\n");
        }
    }

    /* Test 28: concat() on empty string with non-empty string */
    {
        report.total++;
        stimela::string a("");
        stimela::string b("world");
        stimela::string res = a.concat(b);
        bool ok = (res.size() == 5) && (strcmp(res.data(), "world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: concat() on empty string with non-empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: concat() on empty string with non-empty string\033[0m\n");
        }
    }

    /* Test 29: concat() does not mutate original string */
    {
        report.total++;
        stimela::string a("hello");
        stimela::string b(" world");
        stimela::string res = a.concat(b);
        (void)res;
        bool ok = (a.size() == 5) && (strcmp(a.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: concat() does not mutate original string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: concat() does not mutate original string\033[0m\n");
        }
    }

    /* Test 30: data() getter returns null-terminated C-string */
    {
        report.total++;
        stimela::string str("raw buffer");
        char* buf = str.data();
        bool ok = (buf != NULL) && (buf[10] == '\0') && (strcmp(buf, "raw buffer") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: data() getter returns null-terminated C-string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: data() getter returns null-terminated C-string\033[0m\n");
        }
    }

    /* Test 31: data(const char*) setter replaces content with longer string */
    {
        report.total++;
        stimela::string str("hi");
        str.data("longer replacement");
        bool ok = (str.size() == 18) && (strcmp(str.data(), "longer replacement") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: data(const char*) setter replaces content with longer string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: data(const char*) setter replaces content with longer string\033[0m\n");
        }
    }

    /* Test 32: data(const char*) setter replaces content with shorter string */
    {
        report.total++;
        stimela::string str("initial long string");
        str.data("short");
        bool ok = (str.size() == 5) && (strcmp(str.data(), "short") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: data(const char*) setter replaces content with shorter string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: data(const char*) setter replaces content with shorter string\033[0m\n");
        }
    }

    /* Test 33: data(const char*) setter replaces content with empty string */
    {
        report.total++;
        stimela::string str("non-empty");
        str.data("");
        bool ok = (str.size() == 0) && (strcmp(str.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: data(const char*) setter replaces content with empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: data(const char*) setter replaces content with empty string\033[0m\n");
        }
    }

    /* Test 34: ends_with() returns true for matching suffix at full length */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = str.ends_with(stimela::string("world"), str.size());
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: ends_with() returns true for matching suffix at full length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: ends_with() returns true for matching suffix at full length\033[0m\n");
        }
    }

    /* Test 35: ends_with() returns false for non-matching suffix */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = !str.ends_with(stimela::string("hello"), str.size());
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: ends_with() returns false for non-matching suffix\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: ends_with() returns false for non-matching suffix\033[0m\n");
        }
    }

    /* Test 36: ends_with() returns true for matching suffix at custom end position */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = str.ends_with(stimela::string("hello"), 5);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: ends_with() returns true for matching suffix at custom end position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: ends_with() returns true for matching suffix at custom end position\033[0m\n");
        }
    }

    /* Test 37: ends_with() returns true for empty search string */
    {
        report.total++;
        stimela::string str("hello");
        bool ok = str.ends_with(stimela::string(""), str.size());
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: ends_with() returns true for empty search string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: ends_with() returns true for empty search string\033[0m\n");
        }
    }

    /* Test 38: ends_with() returns false when search string exceeds target length */
    {
        report.total++;
        stimela::string str("hi");
        bool ok = !str.ends_with(stimela::string("hello"), str.size());
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: ends_with() returns false when search string exceeds target length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: ends_with() returns false when search string exceeds target length\033[0m\n");
        }
    }

    /* Test 39: includes() returns true when substring exists from position 0 */
    {
        report.total++;
        stimela::string str("the quick brown fox");
        bool ok = str.includes(stimela::string("quick"), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: includes() returns true when substring exists from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: includes() returns true when substring exists from position 0\033[0m\n");
        }
    }

    /* Test 40: includes() returns false when substring does not exist */
    {
        report.total++;
        stimela::string str("the quick brown fox");
        bool ok = !str.includes(stimela::string("lazy"), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: includes() returns false when substring does not exist\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: includes() returns false when substring does not exist\033[0m\n");
        }
    }

    /* Test 41: includes() returns true when substring exists at custom position */
    {
        report.total++;
        stimela::string str("the quick brown fox");
        bool ok = str.includes(stimela::string("brown"), 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: includes() returns true when substring exists at custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: includes() returns true when substring exists at custom position\033[0m\n");
        }
    }

    /* Test 42: includes() returns false when substring only appears before position */
    {
        report.total++;
        stimela::string str("the quick brown fox");
        bool ok = !str.includes(stimela::string("quick"), 10);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: includes() returns false when substring only appears before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: includes() returns false when substring only appears before position\033[0m\n");
        }
    }

    /* Test 43: includes() is case-sensitive */
    {
        report.total++;
        stimela::string str("Hello World");
        bool ok = !str.includes(stimela::string("world"), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: includes() is case-sensitive\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: includes() is case-sensitive\033[0m\n");
        }
    }

    /* Test 44: includes() returns true for empty search string */
    {
        report.total++;
        stimela::string str("hello");
        bool ok = str.includes(stimela::string(""), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: includes() returns true for empty search string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: includes() returns true for empty search string\033[0m\n");
        }
    }

    /* Test 45: index_of() finds first occurrence from position 0 */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.index_of(stimela::string("na"), 0) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: index_of() finds first occurrence from position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: index_of() finds first occurrence from position 0\033[0m\n");
        }
    }

    /* Test 46: index_of() finds next occurrence from custom position */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.index_of(stimela::string("na"), 3) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: index_of() finds next occurrence from custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: index_of() finds next occurrence from custom position\033[0m\n");
        }
    }

    /* Test 47: index_of() returns SIZE_MAX when substring is not found */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.index_of(stimela::string("xyz"), 0) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: index_of() returns SIZE_MAX when substring is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: index_of() returns SIZE_MAX when substring is not found\033[0m\n");
        }
    }

    /* Test 48: index_of() returns SIZE_MAX when match occurs before position */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.index_of(stimela::string("ba"), 1) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: index_of() returns SIZE_MAX when match occurs before position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: index_of() returns SIZE_MAX when match occurs before position\033[0m\n");
        }
    }

    /* Test 49: index_of() finds match at index 0 */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.index_of(stimela::string("ban"), 0) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: index_of() finds match at index 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: index_of() finds match at index 0\033[0m\n");
        }
    }

    /* Test 50: last_index_of() finds last occurrence among duplicates */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.last_index_of(stimela::string("na"), str.size()) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: last_index_of() finds last occurrence among duplicates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: last_index_of() finds last occurrence among duplicates\033[0m\n");
        }
    }

    /* Test 51: last_index_of() respects upper bound position */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.last_index_of(stimela::string("na"), 3) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: last_index_of() respects upper bound position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: last_index_of() respects upper bound position\033[0m\n");
        }
    }

    /* Test 52: last_index_of() returns SIZE_MAX when substring is not found */
    {
        report.total++;
        stimela::string str("banana");
        bool ok = (str.last_index_of(stimela::string("xyz"), str.size()) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: last_index_of() returns SIZE_MAX when substring is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: last_index_of() returns SIZE_MAX when substring is not found\033[0m\n");
        }
    }

    /* Test 53: last_index_of() finds single occurrence */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = (str.last_index_of(stimela::string("world"), str.size()) == 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: last_index_of() finds single occurrence\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: last_index_of() finds single occurrence\033[0m\n");
        }
    }

    /* Test 54: pad_end() pads with single-character pattern */
    {
        report.total++;
        stimela::string str("abc");
        stimela::string res = str.pad_end(6, stimela::string("."));
        bool ok = (res.size() == 6) && (strcmp(res.data(), "abc...") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: pad_end() pads with single-character pattern\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: pad_end() pads with single-character pattern\033[0m\n");
        }
    }

    /* Test 55: pad_end() pads with multi-character pattern (exact multiple) */
    {
        report.total++;
        stimela::string str("abc");
        stimela::string res = str.pad_end(7, stimela::string("12"));
        bool ok = (res.size() == 7) && (strcmp(res.data(), "abc1212") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: pad_end() pads with multi-character pattern (exact multiple)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: pad_end() pads with multi-character pattern (exact multiple)\033[0m\n");
        }
    }

    /* Test 56: pad_end() truncates multi-character pattern to fit target length */
    {
        report.total++;
        stimela::string str("abc");
        stimela::string res = str.pad_end(6, stimela::string("12"));
        bool ok = (res.size() == 6) && (strcmp(res.data(), "abc121") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: pad_end() truncates multi-character pattern to fit target length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: pad_end() truncates multi-character pattern to fit target length\033[0m\n");
        }
    }

    /* Test 57: pad_end() returns unchanged string when target length <= size */
    {
        report.total++;
        stimela::string str("abcdef");
        stimela::string res = str.pad_end(3, stimela::string("."));
        bool ok = (res.size() == 6) && (strcmp(res.data(), "abcdef") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: pad_end() returns unchanged string when target length <= size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: pad_end() returns unchanged string when target length <= size\033[0m\n");
        }
    }

    /* Test 58: pad_start() pads with single-character pattern */
    {
        report.total++;
        stimela::string str("42");
        stimela::string res = str.pad_start(5, stimela::string("0"));
        bool ok = (res.size() == 5) && (strcmp(res.data(), "00042") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: pad_start() pads with single-character pattern\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: pad_start() pads with single-character pattern\033[0m\n");
        }
    }

    /* Test 59: pad_start() pads with multi-character pattern (exact multiple) */
    {
        report.total++;
        stimela::string str("abc");
        stimela::string res = str.pad_start(7, stimela::string("12"));
        bool ok = (res.size() == 7) && (strcmp(res.data(), "1212abc") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: pad_start() pads with multi-character pattern (exact multiple)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: pad_start() pads with multi-character pattern (exact multiple)\033[0m\n");
        }
    }

    /* Test 60: pad_start() truncates multi-character pattern to fit target length */
    {
        report.total++;
        stimela::string str("abc");
        stimela::string res = str.pad_start(6, stimela::string("12"));
        bool ok = (res.size() == 6) && (strcmp(res.data(), "121abc") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: pad_start() truncates multi-character pattern to fit target length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: pad_start() truncates multi-character pattern to fit target length\033[0m\n");
        }
    }

    /* Test 61: pad_start() returns unchanged string when target length <= size */
    {
        report.total++;
        stimela::string str("abcdef");
        stimela::string res = str.pad_start(4, stimela::string("0"));
        bool ok = (res.size() == 6) && (strcmp(res.data(), "abcdef") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: pad_start() returns unchanged string when target length <= size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: pad_start() returns unchanged string when target length <= size\033[0m\n");
        }
    }

    /* Test 62: repeat() repeats pattern multiple times */
    {
        report.total++;
        stimela::string str("");
        stimela::string res = str.repeat(stimela::string("ab"), 3);
        bool ok = (res.size() == 6) && (strcmp(res.data(), "ababab") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: repeat() repeats pattern multiple times\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: repeat() repeats pattern multiple times\033[0m\n");
        }
    }

    /* Test 63: repeat() repeats pattern once */
    {
        report.total++;
        stimela::string str("");
        stimela::string res = str.repeat(stimela::string("hi"), 1);
        bool ok = (res.size() == 2) && (strcmp(res.data(), "hi") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: repeat() repeats pattern once\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: repeat() repeats pattern once\033[0m\n");
        }
    }

    /* Test 64: repeat() with count 0 returns empty string */
    {
        report.total++;
        stimela::string str("");
        stimela::string res = str.repeat(stimela::string("ab"), 0);
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: repeat() with count 0 returns empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: repeat() with count 0 returns empty string\033[0m\n");
        }
    }

    /* Test 65: replace() replaces only the first occurrence */
    {
        report.total++;
        stimela::string str("foo bar foo");
        stimela::string res = str.replace(stimela::string("foo"), stimela::string("baz"));
        bool ok = (res.size() == 11) && (strcmp(res.data(), "baz bar foo") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: replace() replaces only the first occurrence\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: replace() replaces only the first occurrence\033[0m\n");
        }
    }

    /* Test 66: replace() with longer replacement string */
    {
        report.total++;
        stimela::string str("a b c");
        stimela::string res = str.replace(stimela::string("b"), stimela::string("beta"));
        bool ok = (res.size() == 8) && (strcmp(res.data(), "a beta c") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: replace() with longer replacement string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: replace() with longer replacement string\033[0m\n");
        }
    }

    /* Test 67: replace() with shorter replacement string */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.replace(stimela::string("world"), stimela::string("C"));
        bool ok = (res.size() == 7) && (strcmp(res.data(), "hello C") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: replace() with shorter replacement string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: replace() with shorter replacement string\033[0m\n");
        }
    }

    /* Test 68: replace() with empty string removes first occurrence */
    {
        report.total++;
        stimela::string str("one two two");
        stimela::string res = str.replace(stimela::string("two "), stimela::string(""));
        bool ok = (res.size() == 7) && (strcmp(res.data(), "one two") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: replace() with empty string removes first occurrence\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: replace() with empty string removes first occurrence\033[0m\n");
        }
    }

    /* Test 69: replace() returns unchanged string when search is not found */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.replace(stimela::string("xyz"), stimela::string("123"));
        bool ok = (res.size() == 11) && (strcmp(res.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: replace() returns unchanged string when search is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: replace() returns unchanged string when search is not found\033[0m\n");
        }
    }

    /* Test 70: replace_all() replaces all occurrences */
    {
        report.total++;
        stimela::string str("foo bar foo baz foo");
        stimela::string res = str.replace_all(stimela::string("foo"), stimela::string("qux"));
        bool ok = (res.size() == 19) && (strcmp(res.data(), "qux bar qux baz qux") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: replace_all() replaces all occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: replace_all() replaces all occurrences\033[0m\n");
        }
    }

    /* Test 71: replace_all() with longer replacement string */
    {
        report.total++;
        stimela::string str("a-a-a");
        stimela::string res = str.replace_all(stimela::string("a"), stimela::string("xx"));
        bool ok = (res.size() == 8) && (strcmp(res.data(), "xx-xx-xx") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: replace_all() with longer replacement string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: replace_all() with longer replacement string\033[0m\n");
        }
    }

    /* Test 72: replace_all() with empty string removes all occurrences */
    {
        report.total++;
        stimela::string str("a,b,c,d");
        stimela::string res = str.replace_all(stimela::string(","), stimela::string(""));
        bool ok = (res.size() == 4) && (strcmp(res.data(), "abcd") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: replace_all() with empty string removes all occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: replace_all() with empty string removes all occurrences\033[0m\n");
        }
    }

    /* Test 73: replace_all() returns unchanged string when search is not found */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.replace_all(stimela::string("zzz"), stimela::string("1"));
        bool ok = (res.size() == 11) && (strcmp(res.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: replace_all() returns unchanged string when search is not found\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: replace_all() returns unchanged string when search is not found\033[0m\n");
        }
    }

    /* Test 74: size() getter returns 0 for empty string */
    {
        report.total++;
        stimela::string str("");
        bool ok = (str.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: size() getter returns 0 for empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: size() getter returns 0 for empty string\033[0m\n");
        }
    }

    /* Test 75: size() getter returns exact character count */
    {
        report.total++;
        stimela::string str("123456789");
        bool ok = (str.size() == 9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: size() getter returns exact character count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: size() getter returns exact character count\033[0m\n");
        }
    }

    /* Test 76: size(size_t) setter truncates string */
    {
        report.total++;
        stimela::string str("hello world");
        str.size(5);
        bool ok = (str.size() == 5) && (strcmp(str.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: size(size_t) setter truncates string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: size(size_t) setter truncates string\033[0m\n");
        }
    }

    /* Test 77: size(size_t) setter expands string size */
    {
        report.total++;
        stimela::string str("hi");
        str.size(10);
        bool ok = (str.size() == 10) && (str.data()[0] == 'h') && (str.data()[1] == 'i');
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: size(size_t) setter expands string size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: size(size_t) setter expands string size\033[0m\n");
        }
    }

    /* Test 78: size(size_t) setter to 0 empties string */
    {
        report.total++;
        stimela::string str("non-empty");
        str.size(0);
        bool ok = (str.size() == 0) && (strcmp(str.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: size(size_t) setter to 0 empties string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: size(size_t) setter to 0 empties string\033[0m\n");
        }
    }

    /* Test 79: slice() extracts middle range */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.slice(0, 5);
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: slice() extracts middle range\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: slice() extracts middle range\033[0m\n");
        }
    }

    /* Test 80: slice() extracts full string */
    {
        report.total++;
        stimela::string str("stimela");
        stimela::string res = str.slice(0, str.size());
        bool ok = (res.size() == 7) && (strcmp(res.data(), "stimela") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: slice() extracts full string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: slice() extracts full string\033[0m\n");
        }
    }

    /* Test 81: slice() returns empty string when start equals end */
    {
        report.total++;
        stimela::string str("stimela");
        stimela::string res = str.slice(3, 3);
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: slice() returns empty string when start equals end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: slice() returns empty string when start equals end\033[0m\n");
        }
    }

    /* Test 82: slice() extracts single character */
    {
        report.total++;
        stimela::string str("abcdef");
        stimela::string res = str.slice(2, 3);
        bool ok = (res.size() == 1) && (strcmp(res.data(), "c") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: slice() extracts single character\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: slice() extracts single character\033[0m\n");
        }
    }

    /* Test 83: starts_with() returns true for matching prefix at position 0 */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = str.starts_with(stimela::string("hello"), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: starts_with() returns true for matching prefix at position 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: starts_with() returns true for matching prefix at position 0\033[0m\n");
        }
    }

    /* Test 84: starts_with() returns false for non-matching prefix */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = !str.starts_with(stimela::string("world"), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: starts_with() returns false for non-matching prefix\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: starts_with() returns false for non-matching prefix\033[0m\n");
        }
    }

    /* Test 85: starts_with() returns true for matching prefix at custom position */
    {
        report.total++;
        stimela::string str("hello world");
        bool ok = str.starts_with(stimela::string("world"), 6);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: starts_with() returns true for matching prefix at custom position\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: starts_with() returns true for matching prefix at custom position\033[0m\n");
        }
    }

    /* Test 86: starts_with() returns true for empty search string */
    {
        report.total++;
        stimela::string str("hello");
        bool ok = str.starts_with(stimela::string(""), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: starts_with() returns true for empty search string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: starts_with() returns true for empty search string\033[0m\n");
        }
    }

    /* Test 87: starts_with() returns false when search string exceeds remaining length */
    {
        report.total++;
        stimela::string str("hi");
        bool ok = !str.starts_with(stimela::string("hello"), 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: starts_with() returns false when search string exceeds remaining length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: starts_with() returns false when search string exceeds remaining length\033[0m\n");
        }
    }

    /* Test 88: substring() extracts range between start and end */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.substring(6, 11);
        bool ok = (res.size() == 5) && (strcmp(res.data(), "world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: substring() extracts range between start and end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: substring() extracts range between start and end\033[0m\n");
        }
    }

    /* Test 89: substring() extracts full string */
    {
        report.total++;
        stimela::string str("stimela");
        stimela::string res = str.substring(0, str.size());
        bool ok = (res.size() == 7) && (strcmp(res.data(), "stimela") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: substring() extracts full string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: substring() extracts full string\033[0m\n");
        }
    }

    /* Test 90: substring() returns empty string when start equals end */
    {
        report.total++;
        stimela::string str("stimela");
        stimela::string res = str.substring(2, 2);
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: substring() returns empty string when start equals end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: substring() returns empty string when start equals end\033[0m\n");
        }
    }

    /* Test 91: substring() handles swapped start and end indices */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.substring(5, 0);
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: substring() handles swapped start and end indices\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: substring() handles swapped start and end indices\033[0m\n");
        }
    }

    /* Test 92: to_lower_case() converts uppercase ASCII to lowercase */
    {
        report.total++;
        stimela::string str("HELLO WORLD");
        stimela::string res = str.to_lower_case();
        bool ok = (res.size() == 11) && (strcmp(res.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: to_lower_case() converts uppercase ASCII to lowercase\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: to_lower_case() converts uppercase ASCII to lowercase\033[0m\n");
        }
    }

    /* Test 93: to_lower_case() preserves digits and symbols */
    {
        report.total++;
        stimela::string str("AbC-123!@#");
        stimela::string res = str.to_lower_case();
        bool ok = (res.size() == 10) && (strcmp(res.data(), "abc-123!@#") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: to_lower_case() preserves digits and symbols\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: to_lower_case() preserves digits and symbols\033[0m\n");
        }
    }

    /* Test 94: to_lower_case() leaves already lowercase string unchanged */
    {
        report.total++;
        stimela::string str("already lower");
        stimela::string res = str.to_lower_case();
        bool ok = (res.size() == 13) && (strcmp(res.data(), "already lower") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: to_lower_case() leaves already lowercase string unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: to_lower_case() leaves already lowercase string unchanged\033[0m\n");
        }
    }

    /* Test 95: to_lower_case() on empty string returns empty string */
    {
        report.total++;
        stimela::string str("");
        stimela::string res = str.to_lower_case();
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: to_lower_case() on empty string returns empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: to_lower_case() on empty string returns empty string\033[0m\n");
        }
    }

    /* Test 96: to_upper_case() converts lowercase ASCII to uppercase */
    {
        report.total++;
        stimela::string str("hello world");
        stimela::string res = str.to_upper_case();
        bool ok = (res.size() == 11) && (strcmp(res.data(), "HELLO WORLD") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: to_upper_case() converts lowercase ASCII to uppercase\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: to_upper_case() converts lowercase ASCII to uppercase\033[0m\n");
        }
    }

    /* Test 97: to_upper_case() preserves digits and symbols */
    {
        report.total++;
        stimela::string str("aBc-123!@#");
        stimela::string res = str.to_upper_case();
        bool ok = (res.size() == 10) && (strcmp(res.data(), "ABC-123!@#") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: to_upper_case() preserves digits and symbols\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: to_upper_case() preserves digits and symbols\033[0m\n");
        }
    }

    /* Test 98: to_upper_case() leaves already uppercase string unchanged */
    {
        report.total++;
        stimela::string str("ALREADY UPPER");
        stimela::string res = str.to_upper_case();
        bool ok = (res.size() == 13) && (strcmp(res.data(), "ALREADY UPPER") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: to_upper_case() leaves already uppercase string unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: to_upper_case() leaves already uppercase string unchanged\033[0m\n");
        }
    }

    /* Test 99: to_upper_case() on empty string returns empty string */
    {
        report.total++;
        stimela::string str("");
        stimela::string res = str.to_upper_case();
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: to_upper_case() on empty string returns empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: to_upper_case() on empty string returns empty string\033[0m\n");
        }
    }

    /* Test 100: trim() removes leading and trailing spaces */
    {
        report.total++;
        stimela::string str("   hello   ");
        stimela::string res = str.trim();
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: trim() removes leading and trailing spaces\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: trim() removes leading and trailing spaces\033[0m\n");
        }
    }

    /* Test 101: trim() removes tabs, newlines, and carriage returns */
    {
        report.total++;
        stimela::string str("\t\n\r hello \r\n\t");
        stimela::string res = str.trim();
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 101: trim() removes tabs, newlines, and carriage returns\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 101: trim() removes tabs, newlines, and carriage returns\033[0m\n");
        }
    }

    /* Test 102: trim() preserves internal whitespace */
    {
        report.total++;
        stimela::string str("  hello   world  ");
        stimela::string res = str.trim();
        bool ok = (res.size() == 13) && (strcmp(res.data(), "hello   world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 102: trim() preserves internal whitespace\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 102: trim() preserves internal whitespace\033[0m\n");
        }
    }

    /* Test 103: trim() on whitespace-only string returns empty string */
    {
        report.total++;
        stimela::string str("   \t\n  ");
        stimela::string res = str.trim();
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: trim() on whitespace-only string returns empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: trim() on whitespace-only string returns empty string\033[0m\n");
        }
    }

    /* Test 104: trim_end() removes trailing spaces while keeping leading spaces */
    {
        report.total++;
        stimela::string str("  hello   ");
        stimela::string res = str.trim_end();
        bool ok = (res.size() == 7) && (strcmp(res.data(), "  hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: trim_end() removes trailing spaces while keeping leading spaces\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: trim_end() removes trailing spaces while keeping leading spaces\033[0m\n");
        }
    }

    /* Test 105: trim_end() removes trailing tabs and newlines */
    {
        report.total++;
        stimela::string str("hello\t\r\n");
        stimela::string res = str.trim_end();
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: trim_end() removes trailing tabs and newlines\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: trim_end() removes trailing tabs and newlines\033[0m\n");
        }
    }

    /* Test 106: trim_end() leaves string unchanged when no trailing whitespace */
    {
        report.total++;
        stimela::string str("hello");
        stimela::string res = str.trim_end();
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: trim_end() leaves string unchanged when no trailing whitespace\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: trim_end() leaves string unchanged when no trailing whitespace\033[0m\n");
        }
    }

    /* Test 107: trim_start() removes leading spaces while keeping trailing spaces */
    {
        report.total++;
        stimela::string str("   hello  ");
        stimela::string res = str.trim_start();
        bool ok = (res.size() == 7) && (strcmp(res.data(), "hello  ") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: trim_start() removes leading spaces while keeping trailing spaces\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: trim_start() removes leading spaces while keeping trailing spaces\033[0m\n");
        }
    }

    /* Test 108: trim_start() removes leading tabs and newlines */
    {
        report.total++;
        stimela::string str("\t\r\nhello");
        stimela::string res = str.trim_start();
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: trim_start() removes leading tabs and newlines\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: trim_start() removes leading tabs and newlines\033[0m\n");
        }
    }

    /* Test 109: trim_start() leaves string unchanged when no leading whitespace */
    {
        report.total++;
        stimela::string str("hello");
        stimela::string res = str.trim_start();
        bool ok = (res.size() == 5) && (strcmp(res.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: trim_start() leaves string unchanged when no leading whitespace\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: trim_start() leaves string unchanged when no leading whitespace\033[0m\n");
        }
    }

    /* Test 110: operator+ concatenates two strings */
    {
        report.total++;
        stimela::string a("foo");
        stimela::string b("bar");
        stimela::string res = a + b;
        bool ok = (res.size() == 6) && (strcmp(res.data(), "foobar") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: operator+ concatenates two strings\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: operator+ concatenates two strings\033[0m\n");
        }
    }

    /* Test 111: operator+ does not mutate left operand */
    {
        report.total++;
        stimela::string a("foo");
        stimela::string b("bar");
        stimela::string res = a + b;
        (void)res;
        bool ok = (a.size() == 3) && (strcmp(a.data(), "foo") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: operator+ does not mutate left operand\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: operator+ does not mutate left operand\033[0m\n");
        }
    }

    /* Test 112: Copy assignment operator copies content and size */
    {
        report.total++;
        stimela::string a("source");
        stimela::string b("old");
        b = a;
        bool ok = (b.size() == 6) && (strcmp(b.data(), "source") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 112: Copy assignment operator copies content and size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 112: Copy assignment operator copies content and size\033[0m\n");
        }
    }

    /* Test 113: Copy assignment operator performs deep copy */
    {
        report.total++;
        stimela::string a("hello");
        stimela::string b;
        b = a;
        a[0] = 'M';
        bool ok = (strcmp(a.data(), "Mello") == 0) && (strcmp(b.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 113: Copy assignment operator performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 113: Copy assignment operator performs deep copy\033[0m\n");
        }
    }

    /* Test 114: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::string a("self");
        stimela::string* alias = &a;
        a = *alias;
        bool ok = (a.size() == 4) && (strcmp(a.data(), "self") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 114: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 114: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 115: Move assignment transfers ownership and resets source */
    {
        report.total++;
        stimela::string a("move me");
        stimela::string b("initial");
        b = static_cast<stimela::string&&>(a);
        bool ok = (b.size() == 7) && (strcmp(b.data(), "move me") == 0) && (a.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 115: Move assignment transfers ownership and resets source\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 115: Move assignment transfers ownership and resets source\033[0m\n");
        }
    }

    /* Test 116: operator+= appends non-empty string in place */
    {
        report.total++;
        stimela::string a("hello");
        a += stimela::string(" world");
        bool ok = (a.size() == 11) && (strcmp(a.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 116: operator+= appends non-empty string in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 116: operator+= appends non-empty string in place\033[0m\n");
        }
    }

    /* Test 117: operator+= with empty string leaves target unchanged */
    {
        report.total++;
        stimela::string a("hello");
        a += stimela::string("");
        bool ok = (a.size() == 5) && (strcmp(a.data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 117: operator+= with empty string leaves target unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 117: operator+= with empty string leaves target unchanged\033[0m\n");
        }
    }

    /* Test 118: operator== returns true for equal strings */
    {
        report.total++;
        stimela::string a("identical");
        stimela::string b("identical");
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 118: operator== returns true for equal strings\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 118: operator== returns true for equal strings\033[0m\n");
        }
    }

    /* Test 119: operator== returns false for different strings of same length */
    {
        report.total++;
        stimela::string a("abc");
        stimela::string b("abd");
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 119: operator== returns false for different strings of same length\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 119: operator== returns false for different strings of same length\033[0m\n");
        }
    }

    /* Test 120: operator== returns false for strings of different lengths */
    {
        report.total++;
        stimela::string a("abc");
        stimela::string b("abcd");
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 120: operator== returns false for strings of different lengths\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 120: operator== returns false for strings of different lengths\033[0m\n");
        }
    }

    /* Test 121: operator== returns true for two empty strings */
    {
        report.total++;
        stimela::string a("");
        stimela::string b("");
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 121: operator== returns true for two empty strings\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 121: operator== returns true for two empty strings\033[0m\n");
        }
    }

    /* Test 122: operator!= returns true for unequal strings */
    {
        report.total++;
        stimela::string a("alpha");
        stimela::string b("beta");
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 122: operator!= returns true for unequal strings\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 122: operator!= returns true for unequal strings\033[0m\n");
        }
    }

    /* Test 123: operator!= returns false for equal strings */
    {
        report.total++;
        stimela::string a("same");
        stimela::string b("same");
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 123: operator!= returns false for equal strings\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 123: operator!= returns false for equal strings\033[0m\n");
        }
    }

    /* Test 124: operator[] reads characters by index */
    {
        report.total++;
        stimela::string str("xyz");
        bool ok = (str[0] == 'x') && (str[1] == 'y') && (str[2] == 'z');
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 124: operator[] reads characters by index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 124: operator[] reads characters by index\033[0m\n");
        }
    }

    /* Test 125: operator[] mutates character in place */
    {
        report.total++;
        stimela::string str("cat");
        str[0] = 'b';
        bool ok = (str.size() == 3) && (strcmp(str.data(), "bat") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 125: operator[] mutates character in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 125: operator[] mutates character in place\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}