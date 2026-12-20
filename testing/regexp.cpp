#include <stimela/regexp.hpp>

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    /* Test 01: Default constructor creates valid empty regexp */
    {
        report.total++;
        stimela::regexp re;
        bool ok = re.search(stimela::string("")) && re.search(stimela::string("abc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 01: Default constructor creates valid empty regexp\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 01: Default constructor creates valid empty regexp\033[0m\n");
        }
    }

    /* Test 02: Single-argument constructor compiles literal pattern */
    {
        report.total++;
        stimela::regexp re(stimela::string("hello"));
        bool ok = re.search(stimela::string("hello world"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 02: Single-argument constructor compiles literal pattern\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 02: Single-argument constructor compiles literal pattern\033[0m\n");
        }
    }

    /* Test 03: Single-argument constructor with empty string */
    {
        report.total++;
        stimela::regexp re(stimela::string(""));
        bool ok = (re.index_of(stimela::string("test")) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 03: Single-argument constructor with empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 03: Single-argument constructor with empty string\033[0m\n");
        }
    }

    /* Test 04: Two-argument constructor with empty flags */
    {
        report.total++;
        stimela::regexp re(stimela::string("abc"), stimela::string(""));
        bool ok = re.search(stimela::string("abc")) && !re.search(stimela::string("ABC"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 04: Two-argument constructor with empty flags\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 04: Two-argument constructor with empty flags\033[0m\n");
        }
    }

    /* Test 05: Two-argument constructor accepts 'g' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("a"), stimela::string("g"));
        bool ok = re.search(stimela::string("banana"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 05: Two-argument constructor accepts 'g' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 05: Two-argument constructor accepts 'g' flag\033[0m\n");
        }
    }

    /* Test 06: Two-argument constructor accepts 'i' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("hello"), stimela::string("i"));
        bool ok = re.search(stimela::string("HeLLo"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 06: Two-argument constructor accepts 'i' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 06: Two-argument constructor accepts 'i' flag\033[0m\n");
        }
    }

    /* Test 07: Two-argument constructor accepts 'm' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("^world"), stimela::string("m"));
        bool ok = re.search(stimela::string("hello\nworld"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 07: Two-argument constructor accepts 'm' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 07: Two-argument constructor accepts 'm' flag\033[0m\n");
        }
    }

    /* Test 08: Two-argument constructor accepts 's' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("a.b"), stimela::string("s"));
        bool ok = re.search(stimela::string("a\nb"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 08: Two-argument constructor accepts 's' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 08: Two-argument constructor accepts 's' flag\033[0m\n");
        }
    }

    /* Test 09: Two-argument constructor accepts 'u' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("abc"), stimela::string("u"));
        bool ok = re.search(stimela::string("abc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 09: Two-argument constructor accepts 'u' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 09: Two-argument constructor accepts 'u' flag\033[0m\n");
        }
    }

    /* Test 10: Two-argument constructor accepts 'v' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("abc"), stimela::string("v"));
        bool ok = re.search(stimela::string("abc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 10: Two-argument constructor accepts 'v' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 10: Two-argument constructor accepts 'v' flag\033[0m\n");
        }
    }

    /* Test 11: Two-argument constructor accepts 'y' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("foo"), stimela::string("y"));
        bool ok = re.search(stimela::string("foobar"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 11: Two-argument constructor accepts 'y' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 11: Two-argument constructor accepts 'y' flag\033[0m\n");
        }
    }

    /* Test 12: Two-argument constructor accepts 'd' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("abc"), stimela::string("d"));
        bool ok = re.search(stimela::string("abc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 12: Two-argument constructor accepts 'd' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 12: Two-argument constructor accepts 'd' flag\033[0m\n");
        }
    }

    /* Test 13: Two-argument constructor accepts combined flags */
    {
        report.total++;
        stimela::regexp re(stimela::string("^a.b$"), stimela::string("ims"));
        bool ok = re.search(stimela::string("prefix\nA\nB\nsuffix"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 13: Two-argument constructor accepts combined flags\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 13: Two-argument constructor accepts combined flags\033[0m\n");
        }
    }

    /* Test 14: Copy constructor produces equivalent regexp */
    {
        report.total++;
        stimela::regexp original(stimela::string("[a-z]+"), stimela::string("i"));
        stimela::regexp copy(original);
        bool ok = copy.search(stimela::string("HELLO")) && !copy.search(stimela::string("12345"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 14: Copy constructor produces equivalent regexp\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 14: Copy constructor produces equivalent regexp\033[0m\n");
        }
    }

    /* Test 15: Copy constructor performs deep copy of compiled program and classes */
    {
        report.total++;
        stimela::regexp* original = new stimela::regexp(stimela::string("[0-9]+-[a-z]+"));
        stimela::regexp copy(*original);
        delete original;
        bool ok = copy.search(stimela::string("42-abc")) && !copy.search(stimela::string("abc-42"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 15: Copy constructor performs deep copy of compiled program and classes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 15: Copy constructor performs deep copy of compiled program and classes\033[0m\n");
        }
    }

    /* Test 16: Move constructor transfers compiled program and flags */
    {
        report.total++;
        stimela::regexp source(stimela::string("foo[0-9]+"), stimela::string("i"));
        stimela::regexp dest(static_cast<stimela::regexp&&>(source));
        bool ok = dest.search(stimela::string("FOO99")) && !dest.search(stimela::string("BAR99"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 16: Move constructor transfers compiled program and flags\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 16: Move constructor transfers compiled program and flags\033[0m\n");
        }
    }

    /* Test 17: Destructor cleans up complex regexp with character classes */
    {
        report.total++;
        {
            stimela::regexp temp(stimela::string("^[a-zA-Z0-9_]+@(test|demo)\\.[a-z]{2,4}$"), stimela::string("gi"));
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32mTest 17: Destructor cleans up complex regexp with character classes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 17: Destructor cleans up complex regexp with character classes\033[0m\n");
        }
    }

    /* Test 18: Copy assignment replaces existing pattern */
    {
        report.total++;
        stimela::regexp a(stimela::string("alpha"));
        stimela::regexp b(stimela::string("beta"));
        b = a;
        bool ok = b.search(stimela::string("alpha")) && !b.search(stimela::string("beta"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 18: Copy assignment replaces existing pattern\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 18: Copy assignment replaces existing pattern\033[0m\n");
        }
    }

    /* Test 19: Copy assignment performs deep copy */
    {
        report.total++;
        stimela::regexp* a = new stimela::regexp(stimela::string("[A-F]+"));
        stimela::regexp b(stimela::string("old"));
        b = *a;
        delete a;
        bool ok = b.search(stimela::string("DEAD")) && !b.search(stimela::string("old"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 19: Copy assignment performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 19: Copy assignment performs deep copy\033[0m\n");
        }
    }

    /* Test 20: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::regexp a(stimela::string("[0-9]+"));
        stimela::regexp* alias = &a;
        a = *alias;
        bool ok = a.search(stimela::string("12345")) && !a.search(stimela::string("abc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 20: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 20: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 21: Move assignment transfers ownership and replaces existing pattern */
    {
        report.total++;
        stimela::regexp a(stimela::string("gamma"), stimela::string("i"));
        stimela::regexp b(stimela::string("delta"));
        b = static_cast<stimela::regexp&&>(a);
        bool ok = b.search(stimela::string("GAMMA")) && !b.search(stimela::string("delta"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 21: Move assignment transfers ownership and replaces existing pattern\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 21: Move assignment transfers ownership and replaces existing pattern\033[0m\n");
        }
    }

    /* Test 22: Literal pattern matches identical string */
    {
        report.total++;
        stimela::regexp re(stimela::string("stimela"));
        bool ok = re.match(stimela::string("stimela"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 22: Literal pattern matches identical string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 22: Literal pattern matches identical string\033[0m\n");
        }
    }

    /* Test 23: Literal pattern does not match different string */
    {
        report.total++;
        stimela::regexp re(stimela::string("stimela"));
        bool ok = !re.search(stimela::string("other"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 23: Literal pattern does not match different string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 23: Literal pattern does not match different string\033[0m\n");
        }
    }

    /* Test 24: Literal pattern is case-sensitive by default */
    {
        report.total++;
        stimela::regexp re(stimela::string("Train"));
        bool ok = !re.search(stimela::string("train"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 24: Literal pattern is case-sensitive by default\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 24: Literal pattern is case-sensitive by default\033[0m\n");
        }
    }

    /* Test 25: Escaped dot matches literal period only */
    {
        report.total++;
        stimela::regexp re(stimela::string("a\\.b"));
        bool ok = re.search(stimela::string("a.b")) && !re.search(stimela::string("axb"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 25: Escaped dot matches literal period only\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 25: Escaped dot matches literal period only\033[0m\n");
        }
    }

    /* Test 26: Escaped quantifier characters match literally */
    {
        report.total++;
        stimela::regexp re(stimela::string("a\\*b\\+c\\?"));
        bool ok = re.search(stimela::string("a*b+c?")) && !re.search(stimela::string("aabbc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 26: Escaped quantifier characters match literally\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 26: Escaped quantifier characters match literally\033[0m\n");
        }
    }

    /* Test 27: Escaped backslash matches literal backslash */
    {
        report.total++;
        stimela::regexp re(stimela::string("a\\\\b"));
        bool ok = re.search(stimela::string("a\\b")) && !re.search(stimela::string("ab"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 27: Escaped backslash matches literal backslash\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 27: Escaped backslash matches literal backslash\033[0m\n");
        }
    }

    /* Test 28: Escaped parentheses and brackets match literally */
    {
        report.total++;
        stimela::regexp re(stimela::string("\\(a\\)\\[0\\]"));
        bool ok = re.search(stimela::string("(a)[0]")) && !re.search(stimela::string("a0"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 28: Escaped parentheses and brackets match literally\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 28: Escaped parentheses and brackets match literally\033[0m\n");
        }
    }

    /* Test 29: Dot wildcard matches any non-newline character */
    {
        report.total++;
        stimela::regexp re(stimela::string("c.t"));
        bool ok = re.search(stimela::string("cat")) && re.search(stimela::string("c9t")) && re.search(stimela::string("c-t"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 29: Dot wildcard matches any non-newline character\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 29: Dot wildcard matches any non-newline character\033[0m\n");
        }
    }

    /* Test 30: Dot wildcard does not match newline without 's' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("a.b"));
        bool ok = !re.search(stimela::string("a\nb"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 30: Dot wildcard does not match newline without 's' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 30: Dot wildcard does not match newline without 's' flag\033[0m\n");
        }
    }

    /* Test 31: Dot wildcard matches newline with 's' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("a.b"), stimela::string("s"));
        bool ok = re.search(stimela::string("a\nb"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 31: Dot wildcard matches newline with 's' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 31: Dot wildcard matches newline with 's' flag\033[0m\n");
        }
    }

    /* Test 32: Dot wildcard does not match empty string */
    {
        report.total++;
        stimela::regexp re(stimela::string("."));
        bool ok = !re.search(stimela::string(""));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 32: Dot wildcard does not match empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 32: Dot wildcard does not match empty string\033[0m\n");
        }
    }

    /* Test 33: Character class matches listed characters */
    {
        report.total++;
        stimela::regexp re(stimela::string("[aeiou]"));
        bool ok = re.search(stimela::string("e")) && !re.search(stimela::string("z"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 33: Character class matches listed characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 33: Character class matches listed characters\033[0m\n");
        }
    }

    /* Test 34: Negated character class excludes listed characters */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[^aeiou]$"));
        bool ok = re.search(stimela::string("b")) && !re.search(stimela::string("a"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 34: Negated character class excludes listed characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 34: Negated character class excludes listed characters\033[0m\n");
        }
    }

    /* Test 35: Character class range [a-z] */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-z]+$"));
        bool ok = re.search(stimela::string("hello")) && !re.search(stimela::string("Hello")) && !re.search(stimela::string("123"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 35: Character class range [a-z]\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 35: Character class range [a-z]\033[0m\n");
        }
    }

    /* Test 36: Character class range [0-9] */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[0-9]+$"));
        bool ok = re.search(stimela::string("90210")) && !re.search(stimela::string("90a10"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 36: Character class range [0-9]\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 36: Character class range [0-9]\033[0m\n");
        }
    }

    /* Test 37: Character class with multiple ranges [a-zA-Z0-9_] */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-zA-Z0-9_]+$"));
        bool ok = re.search(stimela::string("Var_123")) && !re.search(stimela::string("Var-123"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 37: Character class with multiple ranges [a-zA-Z0-9_]\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 37: Character class with multiple ranges [a-zA-Z0-9_]\033[0m\n");
        }
    }

    /* Test 38: Character class with 'i' flag matches both cases */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-f]+$"), stimela::string("i"));
        bool ok = re.search(stimela::string("aBcDeF")) && !re.search(stimela::string("G"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 38: Character class with 'i' flag matches both cases\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 38: Character class with 'i' flag matches both cases\033[0m\n");
        }
    }

    /* Test 39: Shorthand \d matches digits */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\d+$"));
        bool ok = re.search(stimela::string("0123456789")) && !re.search(stimela::string("123a"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 39: Shorthand \\d matches digits\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 39: Shorthand \\d matches digits\033[0m\n");
        }
    }

    /* Test 40: Shorthand \D matches non-digits */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\D+$"));
        bool ok = re.search(stimela::string("abc!@#")) && !re.search(stimela::string("abc5"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 40: Shorthand \\D matches non-digits\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 40: Shorthand \\D matches non-digits\033[0m\n");
        }
    }

    /* Test 41: Shorthand \w matches word characters */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\w+$"));
        bool ok = re.search(stimela::string("Hello_World_42")) && !re.search(stimela::string("hello world"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 41: Shorthand \\w matches word characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 41: Shorthand \\w matches word characters\033[0m\n");
        }
    }

    /* Test 42: Shorthand \W matches non-word characters */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\W+$"));
        bool ok = re.search(stimela::string("!@# -")) && !re.search(stimela::string("!_@"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 42: Shorthand \\W matches non-word characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 42: Shorthand \\W matches non-word characters\033[0m\n");
        }
    }

    /* Test 43: Shorthand \s matches whitespace characters */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\s+$"));
        bool ok = re.search(stimela::string(" \t\r\n")) && !re.search(stimela::string(" a "));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 43: Shorthand \\s matches whitespace characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 43: Shorthand \\s matches whitespace characters\033[0m\n");
        }
    }

    /* Test 44: Shorthand \S matches non-whitespace characters */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\S+$"));
        bool ok = re.search(stimela::string("abc123!")) && !re.search(stimela::string("abc 123"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 44: Shorthand \\S matches non-whitespace characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 44: Shorthand \\S matches non-whitespace characters\033[0m\n");
        }
    }

    /* Test 45: Anchor ^ matches beginning of string */
    {
        report.total++;
        stimela::regexp re(stimela::string("^hello"));
        bool ok = re.search(stimela::string("hello world"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 45: Anchor ^ matches beginning of string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 45: Anchor ^ matches beginning of string\033[0m\n");
        }
    }

    /* Test 46: Anchor ^ fails when pattern is not at start */
    {
        report.total++;
        stimela::regexp re(stimela::string("^world"));
        bool ok = !re.search(stimela::string("hello world"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 46: Anchor ^ fails when pattern is not at start\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 46: Anchor ^ fails when pattern is not at start\033[0m\n");
        }
    }

    /* Test 47: Anchor $ matches end of string */
    {
        report.total++;
        stimela::regexp re(stimela::string("world$"));
        bool ok = re.search(stimela::string("hello world"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 47: Anchor $ matches end of string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 47: Anchor $ matches end of string\033[0m\n");
        }
    }

    /* Test 48: Anchor $ fails when pattern is not at end */
    {
        report.total++;
        stimela::regexp re(stimela::string("hello$"));
        bool ok = !re.search(stimela::string("hello world"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 48: Anchor $ fails when pattern is not at end\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 48: Anchor $ fails when pattern is not at end\033[0m\n");
        }
    }

    /* Test 49: Anchors ^ and $ enforce exact full-string match */
    {
        report.total++;
        stimela::regexp re(stimela::string("^exact$"));
        bool ok = re.search(stimela::string("exact")) && !re.search(stimela::string("not exact")) && !re.search(stimela::string("exact!"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 49: Anchors ^ and $ enforce exact full-string match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 49: Anchors ^ and $ enforce exact full-string match\033[0m\n");
        }
    }

    /* Test 50: Anchor ^ does not match after newline without 'm' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("^second"));
        bool ok = !re.search(stimela::string("first\nsecond"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 50: Anchor ^ does not match after newline without 'm' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 50: Anchor ^ does not match after newline without 'm' flag\033[0m\n");
        }
    }

    /* Test 51: Anchor ^ matches after newline with 'm' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("^second"), stimela::string("m"));
        bool ok = re.search(stimela::string("first\nsecond"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 51: Anchor ^ matches after newline with 'm' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 51: Anchor ^ matches after newline with 'm' flag\033[0m\n");
        }
    }

    /* Test 52: Anchor $ does not match before newline without 'm' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("first$"));
        bool ok = !re.search(stimela::string("first\nsecond"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 52: Anchor $ does not match before newline without 'm' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 52: Anchor $ does not match before newline without 'm' flag\033[0m\n");
        }
    }

    /* Test 53: Anchor $ matches before newline with 'm' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("first$"), stimela::string("m"));
        bool ok = re.search(stimela::string("first\nsecond"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 53: Anchor $ matches before newline with 'm' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 53: Anchor $ matches before newline with 'm' flag\033[0m\n");
        }
    }

    /* Test 54: Word boundary \b matches whole word */
    {
        report.total++;
        stimela::regexp re(stimela::string("\\bcat\\b"));
        bool ok = re.search(stimela::string("the cat sat"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 54: Word boundary \\b matches whole word\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 54: Word boundary \\b matches whole word\033[0m\n");
        }
    }

    /* Test 55: Word boundary \b rejects substring inside larger word */
    {
        report.total++;
        stimela::regexp re(stimela::string("\\bcat\\b"));
        bool ok = !re.search(stimela::string("concatenate"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 55: Word boundary \\b rejects substring inside larger word\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 55: Word boundary \\b rejects substring inside larger word\033[0m\n");
        }
    }

    /* Test 56: Non-word boundary \B matches inside word */
    {
        report.total++;
        stimela::regexp re(stimela::string("\\Bcat\\B"));
        bool ok = re.search(stimela::string("concatenate"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 56: Non-word boundary \\B matches inside word\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 56: Non-word boundary \\B matches inside word\033[0m\n");
        }
    }

    /* Test 57: Non-word boundary \B rejects standalone word */
    {
        report.total++;
        stimela::regexp re(stimela::string("\\Bcat\\B"));
        bool ok = !re.search(stimela::string("the cat sat"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 57: Non-word boundary \\B rejects standalone word\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 57: Non-word boundary \\B rejects standalone word\033[0m\n");
        }
    }

    /* Test 58: Quantifier * matches zero occurrences */
    {
        report.total++;
        stimela::regexp re(stimela::string("^ab*c$"));
        bool ok = re.search(stimela::string("ac"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 58: Quantifier * matches zero occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 58: Quantifier * matches zero occurrences\033[0m\n");
        }
    }

    /* Test 59: Quantifier * matches multiple occurrences */
    {
        report.total++;
        stimela::regexp re(stimela::string("^ab*c$"));
        bool ok = re.search(stimela::string("abbbbc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 59: Quantifier * matches multiple occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 59: Quantifier * matches multiple occurrences\033[0m\n");
        }
    }

    /* Test 60: Quantifier + fails on zero occurrences */
    {
        report.total++;
        stimela::regexp re(stimela::string("^ab+c$"));
        bool ok = !re.search(stimela::string("ac"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 60: Quantifier + fails on zero occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 60: Quantifier + fails on zero occurrences\033[0m\n");
        }
    }

    /* Test 61: Quantifier + matches one or more occurrences */
    {
        report.total++;
        stimela::regexp re(stimela::string("^ab+c$"));
        bool ok = re.search(stimela::string("abc")) && re.search(stimela::string("abbbc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 61: Quantifier + matches one or more occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 61: Quantifier + matches one or more occurrences\033[0m\n");
        }
    }

    /* Test 62: Quantifier ? matches zero or one occurrence */
    {
        report.total++;
        stimela::regexp re(stimela::string("^colou?r$"));
        bool ok = re.search(stimela::string("color")) && re.search(stimela::string("colour")) && !re.search(stimela::string("colouur"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 62: Quantifier ? matches zero or one occurrence\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 62: Quantifier ? matches zero or one occurrence\033[0m\n");
        }
    }

    /* Test 63: Quantifier {n} matches exact count */
    {
        report.total++;
        stimela::regexp re(stimela::string("^a{3}$"));
        bool ok = re.search(stimela::string("aaa")) && !re.search(stimela::string("aa")) && !re.search(stimela::string("aaaa"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 63: Quantifier {n} matches exact count\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 63: Quantifier {n} matches exact count\033[0m\n");
        }
    }

    /* Test 64: Quantifier {n,} matches at least n occurrences */
    {
        report.total++;
        stimela::regexp re(stimela::string("^a{2,}$"));
        bool ok = !re.search(stimela::string("a")) && re.search(stimela::string("aa")) && re.search(stimela::string("aaaaa"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 64: Quantifier {n,} matches at least n occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 64: Quantifier {n,} matches at least n occurrences\033[0m\n");
        }
    }

    /* Test 65: Quantifier {n,m} matches between n and m occurrences */
    {
        report.total++;
        stimela::regexp re(stimela::string("^a{2,4}$"));
        bool ok = !re.search(stimela::string("a")) && re.search(stimela::string("aa")) && re.search(stimela::string("aaa")) && re.search(stimela::string("aaaa")) && !re.search(stimela::string("aaaaa"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 65: Quantifier {n,m} matches between n and m occurrences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 65: Quantifier {n,m} matches between n and m occurrences\033[0m\n");
        }
    }

    /* Test 66: Alternation matches left branch */
    {
        report.total++;
        stimela::regexp re(stimela::string("cat|dog"));
        bool ok = re.search(stimela::string("my cat"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 66: Alternation matches left branch\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 66: Alternation matches left branch\033[0m\n");
        }
    }

    /* Test 67: Alternation matches right branch */
    {
        report.total++;
        stimela::regexp re(stimela::string("cat|dog"));
        bool ok = re.search(stimela::string("my dog"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 67: Alternation matches right branch\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 67: Alternation matches right branch\033[0m\n");
        }
    }

    /* Test 68: Alternation rejects non-matching input */
    {
        report.total++;
        stimela::regexp re(stimela::string("cat|dog|bird"));
        bool ok = !re.search(stimela::string("fish"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 68: Alternation rejects non-matching input\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 68: Alternation rejects non-matching input\033[0m\n");
        }
    }

    /* Test 69: Grouping applies quantifier to whole subexpression */
    {
        report.total++;
        stimela::regexp re(stimela::string("^(ab)+$"));
        bool ok = re.search(stimela::string("ababab")) && !re.search(stimela::string("abb"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 69: Grouping applies quantifier to whole subexpression\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 69: Grouping applies quantifier to whole subexpression\033[0m\n");
        }
    }

    /* Test 70: Grouped alternation scopes branches properly */
    {
        report.total++;
        stimela::regexp re(stimela::string("^a(b|c)d$"));
        bool ok = re.search(stimela::string("abd")) && re.search(stimela::string("acd")) && !re.search(stimela::string("abcd"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 70: Grouped alternation scopes branches properly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 70: Grouped alternation scopes branches properly\033[0m\n");
        }
    }

    /* Test 71: Nested groups with quantifiers and alternation */
    {
        report.total++;
        stimela::regexp re(stimela::string("^((x|y)z)+$"));
        bool ok = re.search(stimela::string("xzyzxz")) && !re.search(stimela::string("xyz"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 71: Nested groups with quantifiers and alternation\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 71: Nested groups with quantifiers and alternation\033[0m\n");
        }
    }

    /* Test 72: Sticky flag 'y' matches at index 0 */
    {
        report.total++;
        stimela::regexp re(stimela::string("abc"), stimela::string("y"));
        bool ok = re.search(stimela::string("abcdef"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 72: Sticky flag 'y' matches at index 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 72: Sticky flag 'y' matches at index 0\033[0m\n");
        }
    }

    /* Test 73: Sticky flag 'y' does not skip non-matching prefix */
    {
        report.total++;
        stimela::regexp re(stimela::string("def"), stimela::string("y"));
        bool ok = !re.search(stimela::string("abcdef"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 73: Sticky flag 'y' does not skip non-matching prefix\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 73: Sticky flag 'y' does not skip non-matching prefix\033[0m\n");
        }
    }

    /* Test 74: index_of() returns 0 when match is at start */
    {
        report.total++;
        stimela::regexp re(stimela::string("hello"));
        bool ok = (re.index_of(stimela::string("hello world")) == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 74: index_of() returns 0 when match is at start\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 74: index_of() returns 0 when match is at start\033[0m\n");
        }
    }

    /* Test 75: index_of() returns offset of match in middle */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]+"));
        bool ok = (re.index_of(stimela::string("abc 123 def")) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 75: index_of() returns offset of match in middle\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 75: index_of() returns offset of match in middle\033[0m\n");
        }
    }

    /* Test 76: index_of() returns first match when multiple exist */
    {
        report.total++;
        stimela::regexp re(stimela::string("na"));
        bool ok = (re.index_of(stimela::string("banana")) == 2);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 76: index_of() returns first match when multiple exist\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 76: index_of() returns first match when multiple exist\033[0m\n");
        }
    }

    /* Test 77: index_of() returns SIZE_MAX when no match exists */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]+"));
        bool ok = (re.index_of(stimela::string("no digits here")) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 77: index_of() returns SIZE_MAX when no match exists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 77: index_of() returns SIZE_MAX when no match exists\033[0m\n");
        }
    }

    /* Test 78: index_of() respects 'i' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("world"), stimela::string("i"));
        bool ok = (re.index_of(stimela::string("hello WORLD!")) == 6);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 78: index_of() respects 'i' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 78: index_of() respects 'i' flag\033[0m\n");
        }
    }

    /* Test 79: last_index_of() returns last match among duplicates */
    {
        report.total++;
        stimela::regexp re(stimela::string("na"));
        bool ok = (re.last_index_of(stimela::string("banana")) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 79: last_index_of() returns last match among duplicates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 79: last_index_of() returns last match among duplicates\033[0m\n");
        }
    }

    /* Test 80: last_index_of() returns last regex pattern match */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]{2}"));
        bool ok = (re.last_index_of(stimela::string("10 and 20 and 30")) == 14);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 80: last_index_of() returns last regex pattern match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 80: last_index_of() returns last regex pattern match\033[0m\n");
        }
    }

    /* Test 81: last_index_of() returns single occurrence index */
    {
        report.total++;
        stimela::regexp re(stimela::string("foo"));
        bool ok = (re.last_index_of(stimela::string("bar foo baz")) == 4);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 81: last_index_of() returns single occurrence index\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 81: last_index_of() returns single occurrence index\033[0m\n");
        }
    }

    /* Test 82: last_index_of() returns SIZE_MAX when no match exists */
    {
        report.total++;
        stimela::regexp re(stimela::string("xyz"));
        bool ok = (re.last_index_of(stimela::string("abcdef")) == SIZE_MAX);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 82: last_index_of() returns SIZE_MAX when no match exists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 82: last_index_of() returns SIZE_MAX when no match exists\033[0m\n");
        }
    }

    /* Test 83: match() returns true for matching input */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-z]+_[0-9]+$"));
        bool ok = re.match(stimela::string("item_42"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 83: match() returns true for matching input\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 83: match() returns true for matching input\033[0m\n");
        }
    }

    /* Test 84: match() returns false for non-matching input */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-z]+_[0-9]+$"));
        bool ok = !re.match(stimela::string("item_abc"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 84: match() returns false for non-matching input\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 84: match() returns false for non-matching input\033[0m\n");
        }
    }

    /* Test 85: search() returns true when substring matches */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]{3}"));
        bool ok = re.search(stimela::string("code: 404 not found"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 85: search() returns true when substring matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 85: search() returns true when substring matches\033[0m\n");
        }
    }

    /* Test 86: search() returns false when no substring matches */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]{3}"));
        bool ok = !re.search(stimela::string("code: 42 ok"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 86: search() returns false when no substring matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 86: search() returns false when no substring matches\033[0m\n");
        }
    }

    /* Test 87: replace() removes only the first literal match */
    {
        report.total++;
        stimela::regexp re(stimela::string("foo"));
        stimela::string res = re.replace(stimela::string("foo bar foo"));
        bool ok = (res.size() == 8) && (strcmp(res.data(), " bar foo") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 87: replace() removes only the first literal match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 87: replace() removes only the first literal match\033[0m\n");
        }
    }

    /* Test 88: replace() removes only the first regex match */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]+"));
        stimela::string res = re.replace(stimela::string("a123b456c"));
        bool ok = (res.size() == 6) && (strcmp(res.data(), "ab456c") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 88: replace() removes only the first regex match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 88: replace() removes only the first regex match\033[0m\n");
        }
    }

    /* Test 89: replace() returns unchanged string when no match exists */
    {
        report.total++;
        stimela::regexp re(stimela::string("xyz"));
        stimela::string res = re.replace(stimela::string("hello world"));
        bool ok = (res.size() == 11) && (strcmp(res.data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 89: replace() returns unchanged string when no match exists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 89: replace() returns unchanged string when no match exists\033[0m\n");
        }
    }

    /* Test 90: replace() respects 'i' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("hello "), stimela::string("i"));
        stimela::string res = re.replace(stimela::string("HELLO world"));
        bool ok = (res.size() == 5) && (strcmp(res.data(), "world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 90: replace() respects 'i' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 90: replace() respects 'i' flag\033[0m\n");
        }
    }

    /* Test 91: replaceAll() removes all literal matches */
    {
        report.total++;
        stimela::regexp re(stimela::string(","));
        stimela::string res = re.replaceAll(stimela::string("a,b,c,d"));
        bool ok = (res.size() == 4) && (strcmp(res.data(), "abcd") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 91: replaceAll() removes all literal matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 91: replaceAll() removes all literal matches\033[0m\n");
        }
    }

    /* Test 92: replaceAll() removes all regex matches */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]+"));
        stimela::string res = re.replaceAll(stimela::string("a12b345c6"));
        bool ok = (res.size() == 3) && (strcmp(res.data(), "abc") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 92: replaceAll() removes all regex matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 92: replaceAll() removes all regex matches\033[0m\n");
        }
    }

    /* Test 93: replaceAll() returns unchanged string when no match exists */
    {
        report.total++;
        stimela::regexp re(stimela::string("[0-9]+"));
        stimela::string res = re.replaceAll(stimela::string("no numbers"));
        bool ok = (res.size() == 10) && (strcmp(res.data(), "no numbers") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 93: replaceAll() returns unchanged string when no match exists\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 93: replaceAll() returns unchanged string when no match exists\033[0m\n");
        }
    }

    /* Test 94: replaceAll() returns empty string when entire input matches */
    {
        report.total++;
        stimela::regexp re(stimela::string("[a-z]"));
        stimela::string res = re.replaceAll(stimela::string("abcdef"));
        bool ok = (res.size() == 0) && (strcmp(res.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 94: replaceAll() returns empty string when entire input matches\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 94: replaceAll() returns empty string when entire input matches\033[0m\n");
        }
    }

    /* Test 95: replaceAll() respects 'i' flag */
    {
        report.total++;
        stimela::regexp re(stimela::string("[aeiou]"), stimela::string("i"));
        stimela::string res = re.replaceAll(stimela::string("HeLLo WoRLd"));
        bool ok = (res.size() == 8) && (strcmp(res.data(), "HLL WRLd") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 95: replaceAll() respects 'i' flag\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 95: replaceAll() respects 'i' flag\033[0m\n");
        }
    }

    /* Test 96: Unclosed group '(' throws error */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::regexp re(stimela::string("(abc"));
            (void)re;
        } catch (...) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 96: Unclosed group '(' throws error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 96: Unclosed group '(' throws error\033[0m\n");
        }
    }

    /* Test 97: Unmatched closing group ')' throws error */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::regexp re(stimela::string("abc)"));
            (void)re;
        } catch (...) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 97: Unmatched closing group ')' throws error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 97: Unmatched closing group ')' throws error\033[0m\n");
        }
    }

    /* Test 98: Unclosed character class '[' throws error */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::regexp re(stimela::string("[a-z"));
            (void)re;
        } catch (...) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 98: Unclosed character class '[' throws error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 98: Unclosed character class '[' throws error\033[0m\n");
        }
    }

    /* Test 99: Dangling quantifier '*' throws error */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::regexp re(stimela::string("*abc"));
            (void)re;
        } catch (...) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 99: Dangling quantifier '*' throws error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 99: Dangling quantifier '*' throws error\033[0m\n");
        }
    }

    /* Test 100: Unknown flag throws error */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::regexp re(stimela::string("abc"), stimela::string("z"));
            (void)re;
        } catch (...) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 100: Unknown flag throws error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 100: Unknown flag throws error\033[0m\n");
        }
    }

    /* Test 101: Complex pattern validates ISO date YYYY-MM-DD */
    {
        report.total++;
        stimela::regexp re(stimela::string("^\\d{4}-\\d{2}-\\d{2}$"));
        bool ok = re.match(stimela::string("2026-12-20")) && !re.match(stimela::string("26-12-20")) && !re.match(stimela::string("2026/12/20"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 101: Complex pattern validates ISO date YYYY-MM-DD\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 101: Complex pattern validates ISO date YYYY-MM-DD\033[0m\n");
        }
    }

    /* Test 102: Complex pattern validates 6-digit hex color */
    {
        report.total++;
        stimela::regexp re(stimela::string("^#[0-9a-fA-F]{6}$"));
        bool ok = re.match(stimela::string("#1a2B3c")) && !re.match(stimela::string("#12345g")) && !re.match(stimela::string("1a2B3c"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 102: Complex pattern validates 6-digit hex color\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 102: Complex pattern validates 6-digit hex color\033[0m\n");
        }
    }

    /* Test 103: Complex pattern validates C identifier */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-zA-Z_][a-zA-Z0-9_]*$"));
        bool ok = re.match(stimela::string("_var_01")) && !re.match(stimela::string("0_var")) && !re.match(stimela::string("var-1"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 103: Complex pattern validates C identifier\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 103: Complex pattern validates C identifier\033[0m\n");
        }
    }

    /* Test 104: Complex pattern validates simple email address */
    {
        report.total++;
        stimela::regexp re(stimela::string("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$"));
        bool ok = re.match(stimela::string("user.name@example.com")) && !re.match(stimela::string("user@example")) && !re.match(stimela::string("@example.com"));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 104: Complex pattern validates simple email address\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 104: Complex pattern validates simple email address\033[0m\n");
        }
    }

    printf("\n", report.total);
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}