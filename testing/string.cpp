#include <stimela/stimela.hpp>
#include <stdio.h>
#include <string.h>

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
        stimela::string s;
        bool ok = (s.size() == 0 && s.length() == 0 && s.data() != nullptr && strcmp(s.data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty null-terminated string" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty null-terminated string" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s((size_t)5);
        bool ok = (s.size() == 5 && s.length() == 5 && s.data() != nullptr);
        for (size_t i = 0; i <= 5 && ok; ++i) {
            if (s.data()[i] != '\0') {
                ok = false;
            }
        }
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Size constructor allocates zero-filled buffer of given size" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Size constructor allocates zero-filled buffer of given size" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("hello stimela");
        bool ok = (s.size() == 13 && s.length() == 13 && s.data() != nullptr && strcmp(s.data(), "hello stimela") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: C-string constructor copies characters and length" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: C-string constructor copies characters and length" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s((const char*)nullptr);
        bool ok = (s.size() == 0 && s.length() == 0 && s.data() != nullptr && strcmp(s.data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Nullptr C-string constructor safely creates empty string" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Nullptr C-string constructor safely creates empty string" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string orig("copy me");
        stimela::string copy(orig);
        copy.data("modified");
        bool ok = (orig.data() != nullptr && strcmp(orig.data(), "copy me") == 0 &&
                   copy.data() != nullptr && strcmp(copy.data(), "modified") == 0);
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
        stimela::string src("move me");
        stimela::string moved((stimela::string&&)(src));
        bool ok = (moved.data() != nullptr && strcmp(moved.data(), "move me") == 0 &&
                   moved.size() == 7 && src.size() == 0 && src.data() == nullptr);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and resets moved-from object" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and resets moved-from object" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("abcdef");
        bool ok = (s.at(0) == 'a' && s.at(5) == 'f' && s.at(6) == '\0' && s.at(999) == '\0');
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: at() returns character at valid index and '\\0' when out of bounds" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: at() returns character at valid index and '\\0' when out of bounds" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("abcdef");
        bool ok = (s[0] == 'a' && s[3] == 'd' && s[6] == '\0' && s[100] == '\0');
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: operator[] returns character at valid index and '\\0' when out of bounds" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: operator[] returns character at valid index and '\\0' when out of bounds" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("initial");
        s.data("updated");
        bool ok = (s.data() != nullptr && strcmp(s.data(), "updated") == 0 && s.size() == 7 && s.length() == 7);
        s.data(nullptr);
        ok = ok && (s.data() != nullptr && strcmp(s.data(), "") == 0 && s.size() == 0 && s.length() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: data(const char*) replaces contents and handles nullptr safely" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: data(const char*) replaces contents and handles nullptr safely" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("abcdef");
        s.size(3);
        bool ok = (s.size() == 3 && s.length() == 3 && s.data() != nullptr && strcmp(s.data(), "abc") == 0);
        s.size(6);
        ok = ok && (s.size() == 6 && s.data() != nullptr &&
                    s.data()[0] == 'a' && s.data()[1] == 'b' && s.data()[2] == 'c' &&
                    s.data()[3] == '\0' && s.data()[4] == '\0' && s.data()[5] == '\0' && s.data()[6] == '\0');
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: size(const size_t) truncates and expands with null bytes" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: size(const size_t) truncates and expands with null bytes" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string a("foo");
        stimela::string b("bar");
        stimela::string c = a.concat(b);
        bool ok = (c.data() != nullptr && strcmp(c.data(), "foobar") == 0 && c.size() == 6 &&
                   a.data() != nullptr && strcmp(a.data(), "foo") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: concat() joins two strings without mutating receiver" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: concat() joins two strings without mutating receiver" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string rep;
        stimela::string r3 = rep.repeat("ha", 3);
        stimela::string r0 = rep.repeat("ha", 0);
        stimela::string re = rep.repeat("", 5);
        bool ok = (r3.data() != nullptr && strcmp(r3.data(), "hahaha") == 0 &&
                   r0.data() != nullptr && strcmp(r0.data(), "") == 0 &&
                   re.data() != nullptr && strcmp(re.data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: repeat() repeats pattern count times and handles 0 count or empty pattern" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: repeat() repeats pattern count times and handles 0 count or empty pattern" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("abcdefgh");
        bool ok = (strcmp(s.slice(2, 5).data(), "cde") == 0 &&
                   strcmp(s.slice(5, 2).data(), "") == 0 &&
                   strcmp(s.slice(4, 4).data(), "") == 0 &&
                   strcmp(s.slice(6, 99).data(), "gh") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: slice() extracts half-open range and handles reversed or clamped bounds" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: slice() extracts half-open range and handles reversed or clamped bounds" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("abcdefgh");
        bool ok = (strcmp(s.substring(2, 5).data(), "cde") == 0 &&
                   strcmp(s.substring(5, 2).data(), "cde") == 0 &&
                   strcmp(s.substring(6, 99).data(), "gh") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: substring() extracts range and swaps start/end when start > end" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: substring() extracts range and swaps start/end when start > end" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("stimela framework");
        bool ok = (s.startsWith("stimela", 0) &&
                   s.startsWith("frame", 8) &&
                   !s.startsWith("frame", 0) &&
                   !s.startsWith("stimela", 1) &&
                   !s.startsWith("framework", 50));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: startsWith() checks prefix at given position and rejects out-of-range offsets" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: startsWith() checks prefix at given position and rejects out-of-range offsets" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("stimela framework");
        bool ok = (s.endsWith("framework", s.length()) &&
                   s.endsWith("stimela", 7) &&
                   !s.endsWith("framework", 7) &&
                   !s.endsWith("too_long_prefix", 5) &&
                   s.endsWith("", 4));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: endsWith() checks suffix up to given end position" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: endsWith() checks suffix up to given end position" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("banana bandit");
        bool ok = (s.includes("nan", 0) &&
                   s.includes("nan", 2) &&
                   !s.includes("nan", 3) &&
                   s.includes("", 100) &&
                   !s.includes("xyz", 0));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: includes() finds substring from position and handles empty or missing needles" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: includes() finds substring from position and handles empty or missing needles" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("ababa");
        bool ok = (s.indexOf("aba", 0) == 0 &&
                   s.indexOf("aba", 1) == 2 &&
                   s.indexOf("aba", 3) == npos &&
                   s.indexOf("", 2) == 2 &&
                   s.indexOf("zzz", 0) == npos);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: indexOf() returns first match index or npos when not found" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: indexOf() returns first match index or npos when not found" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("ababa");
        bool ok = (s.lastIndexOf("aba", 10) == 2 &&
                   s.lastIndexOf("aba", 1) == 0 &&
                   s.lastIndexOf("notfound", 10) == npos &&
                   s.lastIndexOf("", 2) == 2);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: lastIndexOf() searches backward up to position and returns npos on miss" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: lastIndexOf() searches backward up to position and returns npos on miss" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("42");
        bool ok = (strcmp(s.padStart(5, "0").data(), "00042") == 0 &&
                   strcmp(s.padStart(6, "ab").data(), "abab42") == 0 &&
                   strcmp(s.padStart(5, "ab").data(), "aba42") == 0 &&
                   strcmp(s.padStart(2, "0").data(), "42") == 0 &&
                   strcmp(s.padStart(5, "").data(), "42") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: padStart() prepends repeating/partial pattern up to target length" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: padStart() prepends repeating/partial pattern up to target length" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("42");
        bool ok = (strcmp(s.padEnd(5, "0").data(), "42000") == 0 &&
                   strcmp(s.padEnd(6, "ab").data(), "42abab") == 0 &&
                   strcmp(s.padEnd(5, "ab").data(), "42aba") == 0 &&
                   strcmp(s.padEnd(2, "0").data(), "42") == 0 &&
                   strcmp(s.padEnd(5, "").data(), "42") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: padEnd() appends repeating/partial pattern up to target length" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: padEnd() appends repeating/partial pattern up to target length" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("foo bar foo");
        bool ok = (strcmp(s.replace("foo", "baz").data(), "baz bar foo") == 0 &&
                   strcmp(s.replace("missing", "baz").data(), "foo bar foo") == 0 &&
                   strcmp(s.replace("", "X").data(), "Xfoo bar foo") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: replace() replaces only the first occurrence or prepends on empty search" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: replace() replaces only the first occurrence or prepends on empty search" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("foo bar foo baz foo");
        bool ok = (strcmp(s.replaceAll("foo", "qux").data(), "qux bar qux baz qux") == 0 &&
                   strcmp(s.replaceAll("none", "qux").data(), "foo bar foo baz foo") == 0 &&
                   strcmp(s.replaceAll("", "-").data(), "-f-o-o- -b-a-r- -f-o-o- -b-a-z- -f-o-o-") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: replaceAll() replaces every occurrence across the string" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: replaceAll() replaces every occurrence across the string" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s("Hello, World! 123");
        bool ok = (strcmp(s.toLowerCase().data(), "hello, world! 123") == 0 &&
                   strcmp(s.toUpperCase().data(), "HELLO, WORLD! 123") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: toLowerCase() and toUpperCase() convert ASCII letters and preserve others" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: toLowerCase() and toUpperCase() convert ASCII letters and preserve others" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string s(" \t\n\r\v\fhello world \t\n\r\v\f");
        bool ok = (strcmp(s.trimStart().data(), "hello world \t\n\r\v\f") == 0 &&
                   strcmp(s.trimEnd().data(), " \t\n\r\v\fhello world") == 0 &&
                   strcmp(s.trim().data(), "hello world") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: trimStart(), trimEnd(), and trim() strip all standard whitespace characters" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: trimStart(), trimEnd(), and trim() strip all standard whitespace characters" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string a("first");
        stimela::string b("second");
        b = a;
        b = b;
        bool ok = (b.data() != nullptr && strcmp(b.data(), "first") == 0 &&
                   a.data() != nullptr && strcmp(a.data(), "first") == 0);

        stimela::string c("temp");
        c = (stimela::string&&)(a);
        c = (stimela::string&&)(c);
        ok = ok && (c.data() != nullptr && strcmp(c.data(), "first") == 0 &&
                    a.size() == 0 && a.data() == nullptr);

        c = "direct cstr";
        ok = ok && (c.data() != nullptr && strcmp(c.data(), "direct cstr") == 0);

        c = (const char*)nullptr;
        ok = ok && (c.data() != nullptr && strcmp(c.data(), "") == 0 && c.size() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy, move, and C-string assignment operators (including self & nullptr)" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy, move, and C-string assignment operators (including self & nullptr)" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string a("Hello");
        stimela::string b(", C++");
        stimela::string sum = a + b;
        bool ok = (sum.data() != nullptr && strcmp(sum.data(), "Hello, C++") == 0 &&
                   a.data() != nullptr && strcmp(a.data(), "Hello") == 0);

        a += b;
        ok = ok && (a.data() != nullptr && strcmp(a.data(), "Hello, C++") == 0 && a.size() == 10);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: operator+ and operator+= concatenate strings as expected" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: operator+ and operator+= concatenate strings as expected" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::string a("abc");
        stimela::string b("abc");
        stimela::string c("abd");
        stimela::string d("abcd");
        bool ok = ((a == b) && !(a == c) && !(a == d) &&
                   (a != c) && (a != d) && !(a != b));
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: operator== and operator!= accurately compare string equality" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: operator== and operator!= accurately compare string equality" COLOR_RESET "\n", test_num);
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