#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* ==================== stimela::json::value ==================== */

    /* Test 01: value() default constructor creates null value */
    {
        report.total++;
        stimela::json::value v;
        bool ok = v.is_null() && !v.is_boolean() && !v.is_number() && !v.is_string() && !v.is_array() && !v.is_object();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: value() default constructor creates null value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: value() default constructor creates null value\033[0m\n");
        }
    }

    /* Test 02: value(bool) constructor with true */
    {
        report.total++;
        stimela::json::value v(true);
        bool ok = v.is_boolean() && !v.is_null() && (v.as_boolean() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: value(bool) constructor with true\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: value(bool) constructor with true\033[0m\n");
        }
    }

    /* Test 03: value(bool) constructor with false */
    {
        report.total++;
        stimela::json::value v(false);
        bool ok = v.is_boolean() && (v.as_boolean() == false);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: value(bool) constructor with false\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: value(bool) constructor with false\033[0m\n");
        }
    }

    /* Test 04: value(int) constructor with positive integer */
    {
        report.total++;
        stimela::json::value v(42);
        bool ok = v.is_number() && (fabs(v.as_number() - 42.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: value(int) constructor with positive integer\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: value(int) constructor with positive integer\033[0m\n");
        }
    }

    /* Test 05: value(int) constructor with negative integer */
    {
        report.total++;
        stimela::json::value v(-123);
        bool ok = v.is_number() && (fabs(v.as_number() - (-123.0)) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: value(int) constructor with negative integer\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: value(int) constructor with negative integer\033[0m\n");
        }
    }

    /* Test 06: value(int64_t) constructor */
    {
        report.total++;
        stimela::json::value v(static_cast<int64_t>(-1000000000LL));
        bool ok = v.is_number() && (fabs(v.as_number() - (-1000000000.0)) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: value(int64_t) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: value(int64_t) constructor\033[0m\n");
        }
    }

    /* Test 07: value(uint64_t) constructor */
    {
        report.total++;
        stimela::json::value v(static_cast<uint64_t>(1000000000ULL));
        bool ok = v.is_number() && (fabs(v.as_number() - 1000000000.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: value(uint64_t) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: value(uint64_t) constructor\033[0m\n");
        }
    }

    /* Test 08: value(double) constructor */
    {
        report.total++;
        stimela::json::value v(3.14159);
        bool ok = v.is_number() && (fabs(v.as_number() - 3.14159) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: value(double) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: value(double) constructor\033[0m\n");
        }
    }

    /* Test 09: value(const char*) constructor */
    {
        report.total++;
        stimela::json::value v("hello");
        bool ok = v.is_string() && (strcmp(v.as_string().data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: value(const char*) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: value(const char*) constructor\033[0m\n");
        }
    }

    /* Test 10: value(const char*) constructor with empty string */
    {
        report.total++;
        stimela::json::value v("");
        bool ok = v.is_string() && (v.as_string().size() == 0) && (strcmp(v.as_string().data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: value(const char*) constructor with empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: value(const char*) constructor with empty string\033[0m\n");
        }
    }

    /* Test 11: value(stimela::string) constructor */
    {
        report.total++;
        stimela::string s("stimela");
        stimela::json::value v(s);
        bool ok = v.is_string() && (strcmp(v.as_string().data(), "stimela") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: value(stimela::string) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: value(stimela::string) constructor\033[0m\n");
        }
    }

    /* Test 12: value(stimela::array<value>) constructor */
    {
        report.total++;
        stimela::array<stimela::json::value> arr({stimela::json::value(1), stimela::json::value(2)});
        stimela::json::value v(arr);
        stimela::json::array wrapped(v.as_array());
        bool ok = v.is_array() && (wrapped.length() == 2) && (fabs(wrapped.at(0).as_number() - 1.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: value(stimela::array<value>) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: value(stimela::array<value>) constructor\033[0m\n");
        }
    }

    /* Test 13: value(stimela::map<stimela::string, value>) constructor */
    {
        report.total++;
        stimela::map<stimela::string, stimela::json::value> m({
            {stimela::string("k"), stimela::json::value(99)}
        });
        stimela::json::value v(m);
        stimela::json::object wrapped(v.as_object());
        bool ok = v.is_object() && (wrapped.size() == 1) && (fabs(wrapped.get(stimela::string("k")).as_number() - 99.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: value(stimela::map<stimela::string, value>) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: value(stimela::map<stimela::string, value>) constructor\033[0m\n");
        }
    }

    /* Test 14: value copy constructor duplicates string value */
    {
        report.total++;
        stimela::json::value orig("copied");
        stimela::json::value copy(orig);
        bool ok = copy.is_string() && (strcmp(copy.as_string().data(), "copied") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: value copy constructor duplicates string value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: value copy constructor duplicates string value\033[0m\n");
        }
    }

    /* Test 15: value copy constructor deep-copies array */
    {
        report.total++;
        stimela::array<stimela::json::value> a({stimela::json::value(1)});
        stimela::json::value orig(a);
        stimela::json::value copy(orig);
        orig.as_array()[0] = stimela::json::value(99);
        bool ok = (fabs(orig.as_array().at(0).as_number() - 99.0) < 1e-9)
            && (fabs(copy.as_array().at(0).as_number() - 1.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: value copy constructor deep-copies array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: value copy constructor deep-copies array\033[0m\n");
        }
    }

    /* Test 16: value move constructor transfers state */
    {
        report.total++;
        stimela::json::value src("moved");
        stimela::json::value dst(static_cast<stimela::json::value&&>(src));
        bool ok = dst.is_string() && (strcmp(dst.as_string().data(), "moved") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: value move constructor transfers state\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: value move constructor transfers state\033[0m\n");
        }
    }

    /* Test 17: value::as_boolean() throws on non-boolean type */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v(123);
        try {
            (void)v.as_boolean();
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: value::as_boolean() throws on non-boolean type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: value::as_boolean() throws on non-boolean type\033[0m\n");
        }
    }

    /* Test 18: value::as_number() throws on non-number type */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v("not a number");
        try {
            (void)v.as_number();
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: value::as_number() throws on non-number type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: value::as_number() throws on non-number type\033[0m\n");
        }
    }

    /* Test 19: value::as_string() throws on non-string type */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v(true);
        try {
            (void)v.as_string();
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: value::as_string() throws on non-string type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: value::as_string() throws on non-string type\033[0m\n");
        }
    }

    /* Test 20: value::as_array() throws on non-array type */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v;
        try {
            (void)v.as_array();
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: value::as_array() throws on non-array type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: value::as_array() throws on non-array type\033[0m\n");
        }
    }

    /* Test 21: value::as_object() throws on non-object type */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v(10);
        try {
            (void)v.as_object();
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: value::as_object() throws on non-object type\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: value::as_object() throws on non-object type\033[0m\n");
        }
    }

    /* Test 22: value::stringify(0) serializes null */
    {
        report.total++;
        stimela::json::value v;
        stimela::string s = v.stringify(0);
        bool ok = (strcmp(s.data(), "null") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: value::stringify(0) serializes null\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: value::stringify(0) serializes null\033[0m\n");
        }
    }

    /* Test 23: value::stringify(0) serializes boolean true */
    {
        report.total++;
        stimela::json::value v(true);
        stimela::string s = v.stringify(0);
        bool ok = (strcmp(s.data(), "true") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: value::stringify(0) serializes boolean true\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: value::stringify(0) serializes boolean true\033[0m\n");
        }
    }

    /* Test 24: value::stringify(0) serializes boolean false */
    {
        report.total++;
        stimela::json::value v(false);
        stimela::string s = v.stringify(0);
        bool ok = (strcmp(s.data(), "false") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: value::stringify(0) serializes boolean false\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: value::stringify(0) serializes boolean false\033[0m\n");
        }
    }

    /* Test 25: value::stringify(0) serializes string with quotes */
    {
        report.total++;
        stimela::json::value v("hello");
        stimela::string s = v.stringify(0);
        bool ok = (strcmp(s.data(), "\"hello\"") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: value::stringify(0) serializes string with quotes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: value::stringify(0) serializes string with quotes\033[0m\n");
        }
    }

    /* Test 26: value copy assignment replaces type and data */
    {
        report.total++;
        stimela::json::value a(10);
        stimela::json::value b("text");
        a = b;
        bool ok = a.is_string() && (strcmp(a.as_string().data(), "text") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: value copy assignment replaces type and data\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: value copy assignment replaces type and data\033[0m\n");
        }
    }

    /* Test 27: value copy self-assignment is safe */
    {
        report.total++;
        stimela::json::value a("keep");
        stimela::json::value* alias = &a;
        a = *alias;
        bool ok = a.is_string() && (strcmp(a.as_string().data(), "keep") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: value copy self-assignment is safe\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: value copy self-assignment is safe\033[0m\n");
        }
    }

    /* Test 28: value move assignment transfers data */
    {
        report.total++;
        stimela::json::value a(true);
        stimela::json::value b(77);
        a = static_cast<stimela::json::value&&>(b);
        bool ok = a.is_number() && (fabs(a.as_number() - 77.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: value move assignment transfers data\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: value move assignment transfers data\033[0m\n");
        }
    }

    /* Test 29: value operator== returns true for equal values */
    {
        report.total++;
        stimela::json::value a(42);
        stimela::json::value b(42.0);
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: value operator== returns true for equal values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: value operator== returns true for equal values\033[0m\n");
        }
    }

    /* Test 30: value operator== returns false for different types */
    {
        report.total++;
        stimela::json::value a(1);
        stimela::json::value b(true);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: value operator== returns false for different types\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: value operator== returns false for different types\033[0m\n");
        }
    }

    /* Test 31: value operator!= returns true for unequal values */
    {
        report.total++;
        stimela::json::value a("abc");
        stimela::json::value b("def");
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: value operator!= returns true for unequal values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: value operator!= returns true for unequal values\033[0m\n");
        }
    }

    /* Test 32: value operator!= returns false for equal values */
    {
        report.total++;
        stimela::json::value a("same");
        stimela::json::value b("same");
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: value operator!= returns false for equal values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: value operator!= returns false for equal values\033[0m\n");
        }
    }

    /* ==================== stimela::json::null ==================== */

    /* Test 33: null() default constructor is_null() */
    {
        report.total++;
        stimela::json::null n;
        bool ok = n.is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: null() default constructor is_null()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: null() default constructor is_null()\033[0m\n");
        }
    }

    /* Test 34: null(const value&) succeeds for null value */
    {
        report.total++;
        stimela::json::value v;
        stimela::json::null n(v);
        bool ok = n.is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: null(const value&) succeeds for null value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: null(const value&) succeeds for null value\033[0m\n");
        }
    }

    /* Test 35: null(const value&) throws for non-null value */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v(5);
        try {
            stimela::json::null n(v);
            (void)n;
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: null(const value&) throws for non-null value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: null(const value&) throws for non-null value\033[0m\n");
        }
    }

    /* Test 36: null copy constructor */
    {
        report.total++;
        stimela::json::null a;
        stimela::json::null b(a);
        bool ok = b.is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: null copy constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: null copy constructor\033[0m\n");
        }
    }

    /* Test 37: null move constructor */
    {
        report.total++;
        stimela::json::null a;
        stimela::json::null b(static_cast<stimela::json::null&&>(a));
        bool ok = b.is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: null move constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: null move constructor\033[0m\n");
        }
    }

    /* Test 38: null::stringify(0) returns "null" */
    {
        report.total++;
        stimela::json::null n;
        stimela::string s = n.stringify(0);
        bool ok = (strcmp(s.data(), "null") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: null::stringify(0) returns \"null\"\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: null::stringify(0) returns \"null\"\033[0m\n");
        }
    }

    /* Test 39: null copy and move assignment operators */
    {
        report.total++;
        stimela::json::null a;
        stimela::json::null b;
        stimela::json::null c;
        b = a;
        c = static_cast<stimela::json::null&&>(b);
        bool ok = c.is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: null copy and move assignment operators\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: null copy and move assignment operators\033[0m\n");
        }
    }

    /* Test 40: null operator== returns true and operator!= returns false */
    {
        report.total++;
        stimela::json::null a;
        stimela::json::null b;
        bool ok = (a == b) && !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: null operator== returns true and operator!= returns false\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: null operator== returns true and operator!= returns false\033[0m\n");
        }
    }

    /* ==================== stimela::json::boolean ==================== */

    /* Test 41: boolean() default constructor initializes to false */
    {
        report.total++;
        stimela::json::boolean b;
        bool ok = b.is_boolean() && (b.get() == false);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: boolean() default constructor initializes to false\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: boolean() default constructor initializes to false\033[0m\n");
        }
    }

    /* Test 42: boolean(bool) constructor with true */
    {
        report.total++;
        stimela::json::boolean b(true);
        bool ok = b.is_boolean() && (b.get() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: boolean(bool) constructor with true\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: boolean(bool) constructor with true\033[0m\n");
        }
    }

    /* Test 43: boolean(const value&) succeeds for boolean value */
    {
        report.total++;
        stimela::json::value v(true);
        stimela::json::boolean b(v);
        bool ok = (b.get() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: boolean(const value&) succeeds for boolean value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: boolean(const value&) succeeds for boolean value\033[0m\n");
        }
    }

    /* Test 44: boolean(const value&) throws for non-boolean value */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v("true");
        try {
            stimela::json::boolean b(v);
            (void)b;
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: boolean(const value&) throws for non-boolean value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: boolean(const value&) throws for non-boolean value\033[0m\n");
        }
    }

    /* Test 45: boolean copy constructor */
    {
        report.total++;
        stimela::json::boolean a(true);
        stimela::json::boolean b(a);
        bool ok = (b.get() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: boolean copy constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: boolean copy constructor\033[0m\n");
        }
    }

    /* Test 46: boolean move constructor */
    {
        report.total++;
        stimela::json::boolean a(true);
        stimela::json::boolean b(static_cast<stimela::json::boolean&&>(a));
        bool ok = (b.get() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: boolean move constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: boolean move constructor\033[0m\n");
        }
    }

    /* Test 47: boolean::set() updates value */
    {
        report.total++;
        stimela::json::boolean b(false);
        b.set(true);
        bool ok = (b.get() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: boolean::set() updates value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: boolean::set() updates value\033[0m\n");
        }
    }

    /* Test 48: boolean operator bool() converts to native bool */
    {
        report.total++;
        stimela::json::boolean b_true(true);
        stimela::json::boolean b_false(false);
        bool native_t = static_cast<bool>(b_true);
        bool native_f = static_cast<bool>(b_false);
        bool ok = (native_t == true) && (native_f == false);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: boolean operator bool() converts to native bool\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: boolean operator bool() converts to native bool\033[0m\n");
        }
    }

    /* Test 49: boolean::stringify(0) for true and false */
    {
        report.total++;
        stimela::json::boolean t(true);
        stimela::json::boolean f(false);
        bool ok = (strcmp(t.stringify(0).data(), "true") == 0) && (strcmp(f.stringify(0).data(), "false") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: boolean::stringify(0) for true and false\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: boolean::stringify(0) for true and false\033[0m\n");
        }
    }

    /* Test 50: boolean copy and move assignment */
    {
        report.total++;
        stimela::json::boolean a(true);
        stimela::json::boolean b(false);
        stimela::json::boolean c(false);
        b = a;
        c = static_cast<stimela::json::boolean&&>(b);
        bool ok = (c.get() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: boolean copy and move assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: boolean copy and move assignment\033[0m\n");
        }
    }

    /* Test 51: boolean operator== and operator!= */
    {
        report.total++;
        stimela::json::boolean t1(true);
        stimela::json::boolean t2(true);
        stimela::json::boolean f1(false);
        bool ok = (t1 == t2) && !(t1 == f1) && (t1 != f1) && !(t1 != t2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: boolean operator== and operator!=\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: boolean operator== and operator!=\033[0m\n");
        }
    }

    /* ==================== stimela::json::number ==================== */

    /* Test 52: number() default constructor initializes to 0.0 */
    {
        report.total++;
        stimela::json::number n;
        bool ok = n.is_number() && (fabs(n.get() - 0.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: number() default constructor initializes to 0.0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: number() default constructor initializes to 0.0\033[0m\n");
        }
    }

    /* Test 53: number(int) constructor */
    {
        report.total++;
        stimela::json::number n(-7);
        bool ok = (fabs(n.get() - (-7.0)) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: number(int) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: number(int) constructor\033[0m\n");
        }
    }

    /* Test 54: number(int64_t) constructor */
    {
        report.total++;
        stimela::json::number n(static_cast<int64_t>(987654321LL));
        bool ok = (fabs(n.get() - 987654321.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: number(int64_t) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: number(int64_t) constructor\033[0m\n");
        }
    }

    /* Test 55: number(uint64_t) constructor */
    {
        report.total++;
        stimela::json::number n(static_cast<uint64_t>(123456789ULL));
        bool ok = (fabs(n.get() - 123456789.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: number(uint64_t) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: number(uint64_t) constructor\033[0m\n");
        }
    }

    /* Test 56: number(double) constructor */
    {
        report.total++;
        stimela::json::number n(2.71828);
        bool ok = (fabs(n.get() - 2.71828) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: number(double) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: number(double) constructor\033[0m\n");
        }
    }

    /* Test 57: number(const value&) succeeds for number value */
    {
        report.total++;
        stimela::json::value v(55.5);
        stimela::json::number n(v);
        bool ok = (fabs(n.get() - 55.5) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: number(const value&) succeeds for number value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: number(const value&) succeeds for number value\033[0m\n");
        }
    }

    /* Test 58: number(const value&) throws for non-number value */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v("42");
        try {
            stimela::json::number n(v);
            (void)n;
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: number(const value&) throws for non-number value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: number(const value&) throws for non-number value\033[0m\n");
        }
    }

    /* Test 59: number copy and move constructors */
    {
        report.total++;
        stimela::json::number a(19.25);
        stimela::json::number b(a);
        stimela::json::number c(static_cast<stimela::json::number&&>(b));
        bool ok = (fabs(c.get() - 19.25) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: number copy and move constructors\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: number copy and move constructors\033[0m\n");
        }
    }

    /* Test 60: number::set() updates numeric value */
    {
        report.total++;
        stimela::json::number n(1.0);
        n.set(-99.5);
        bool ok = (fabs(n.get() - (-99.5)) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: number::set() updates numeric value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: number::set() updates numeric value\033[0m\n");
        }
    }

    /* Test 61: number operator double() converts to native double */
    {
        report.total++;
        stimela::json::number n(8.5);
        double d = static_cast<double>(n);
        bool ok = (fabs(d - 8.5) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: number operator double() converts to native double\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: number operator double() converts to native double\033[0m\n");
        }
    }

    /* Test 62: number::stringify(0) formats integer without trailing fraction */
    {
        report.total++;
        stimela::json::number n(42);
        stimela::string s = n.stringify(0);
        bool ok = (strcmp(s.data(), "42") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: number::stringify(0) formats integer without trailing fraction\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: number::stringify(0) formats integer without trailing fraction\033[0m\n");
        }
    }

    /* Test 63: number::stringify(0) formats floating-point value */
    {
        report.total++;
        stimela::json::number n(3.5);
        stimela::string s = n.stringify(0);
        bool ok = (strcmp(s.data(), "3.5") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: number::stringify(0) formats floating-point value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: number::stringify(0) formats floating-point value\033[0m\n");
        }
    }

    /* Test 64: number copy and move assignment */
    {
        report.total++;
        stimela::json::number a(12.5);
        stimela::json::number b(0.0);
        stimela::json::number c(0.0);
        b = a;
        c = static_cast<stimela::json::number&&>(b);
        bool ok = (fabs(c.get() - 12.5) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: number copy and move assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: number copy and move assignment\033[0m\n");
        }
    }

    /* Test 65: number operator== and operator!= */
    {
        report.total++;
        stimela::json::number a(10);
        stimela::json::number b(10.0);
        stimela::json::number c(20.0);
        bool ok = (a == b) && !(a == c) && (a != c) && !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: number operator== and operator!=\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: number operator== and operator!=\033[0m\n");
        }
    }

    /* ==================== stimela::json::string ==================== */

    /* Test 66: json::string() default constructor creates empty string */
    {
        report.total++;
        stimela::json::string s;
        bool ok = s.is_string() && (s.size() == 0) && (strcmp(s.get().data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: json::string() default constructor creates empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: json::string() default constructor creates empty string\033[0m\n");
        }
    }

    /* Test 67: json::string(const char*) constructor */
    {
        report.total++;
        stimela::json::string s("hello");
        bool ok = (s.size() == 5) && (strcmp(s.get().data(), "hello") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: json::string(const char*) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: json::string(const char*) constructor\033[0m\n");
        }
    }

    /* Test 68: json::string(const stimela::string&) constructor */
    {
        report.total++;
        stimela::string raw("world");
        stimela::json::string s(raw);
        bool ok = (s.size() == 5) && (strcmp(s.get().data(), "world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: json::string(const stimela::string&) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: json::string(const stimela::string&) constructor\033[0m\n");
        }
    }

    /* Test 69: json::string(const value&) succeeds for string value */
    {
        report.total++;
        stimela::json::value v("ok");
        stimela::json::string s(v);
        bool ok = (strcmp(s.get().data(), "ok") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: json::string(const value&) succeeds for string value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: json::string(const value&) succeeds for string value\033[0m\n");
        }
    }

    /* Test 70: json::string(const value&) throws for non-string value */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v(123);
        try {
            stimela::json::string s(v);
            (void)s;
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: json::string(const value&) throws for non-string value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: json::string(const value&) throws for non-string value\033[0m\n");
        }
    }

    /* Test 71: json::string copy and move constructors */
    {
        report.total++;
        stimela::json::string a("alpha");
        stimela::json::string b(a);
        stimela::json::string c(static_cast<stimela::json::string&&>(b));
        bool ok = (strcmp(c.get().data(), "alpha") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: json::string copy and move constructors\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: json::string copy and move constructors\033[0m\n");
        }
    }

    /* Test 72: json::string::set() updates stored string and size */
    {
        report.total++;
        stimela::json::string s("old");
        s.set(stimela::string("new value"));
        bool ok = (s.size() == 9) && (strcmp(s.get().data(), "new value") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: json::string::set() updates stored string and size\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: json::string::set() updates stored string and size\033[0m\n");
        }
    }

    /* Test 73: json::string operator stimela::string() converts properly */
    {
        report.total++;
        stimela::json::string s("convert");
        stimela::string out = static_cast<stimela::string>(s);
        bool ok = (strcmp(out.data(), "convert") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: json::string operator stimela::string() converts properly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: json::string operator stimela::string() converts properly\033[0m\n");
        }
    }

    /* Test 74: json::string::stringify(0) escapes special characters */
    {
        report.total++;
        stimela::json::string s("a\"b\\c\nd\te");
        stimela::string out = s.stringify(0);
        bool ok = (strcmp(out.data(), "\"a\\\"b\\\\c\\nd\\te\"") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: json::string::stringify(0) escapes special characters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: json::string::stringify(0) escapes special characters\033[0m\n");
        }
    }

    /* Test 75: json::string copy and move assignment */
    {
        report.total++;
        stimela::json::string a("assign");
        stimela::json::string b;
        stimela::json::string c;
        b = a;
        c = static_cast<stimela::json::string&&>(b);
        bool ok = (strcmp(c.get().data(), "assign") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: json::string copy and move assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: json::string copy and move assignment\033[0m\n");
        }
    }

    /* Test 76: json::string operator== and operator!= */
    {
        report.total++;
        stimela::json::string a("foo");
        stimela::json::string b("foo");
        stimela::json::string c("bar");
        bool ok = (a == b) && !(a == c) && (a != c) && !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: json::string operator== and operator!=\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: json::string operator== and operator!=\033[0m\n");
        }
    }

    /* ==================== stimela::json::array ==================== */

    /* Test 77: json::array() default constructor creates empty array */
    {
        report.total++;
        stimela::json::array arr;
        bool ok = arr.is_array() && (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: json::array() default constructor creates empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: json::array() default constructor creates empty array\033[0m\n");
        }
    }

    /* Test 78: json::array(initializer_list) populates elements in order */
    {
        report.total++;
        stimela::json::array arr({
            stimela::json::value(1),
            stimela::json::value("two"),
            stimela::json::value(true)
        });
        bool ok = (arr.length() == 3)
            && (fabs(arr.at(0).as_number() - 1.0) < 1e-9)
            && (strcmp(arr.at(1).as_string().data(), "two") == 0)
            && (arr.at(2).as_boolean() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 78: json::array(initializer_list) populates elements in order\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 78: json::array(initializer_list) populates elements in order\033[0m\n");
        }
    }

    /* Test 79: json::array(const stimela::array<value>&) constructor */
    {
        report.total++;
        stimela::array<stimela::json::value> raw({stimela::json::value(10), stimela::json::value(20)});
        stimela::json::array arr(raw);
        bool ok = (arr.length() == 2) && (fabs(arr.at(1).as_number() - 20.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 79: json::array(const stimela::array<value>&) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 79: json::array(const stimela::array<value>&) constructor\033[0m\n");
        }
    }

    /* Test 80: json::array(const value&) succeeds for array value */
    {
        report.total++;
        stimela::json::array src({stimela::json::value(7)});
        stimela::json::value v(src.get());
        stimela::json::array dst(v);
        bool ok = (dst.length() == 1) && (fabs(dst.at(0).as_number() - 7.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 80: json::array(const value&) succeeds for array value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 80: json::array(const value&) succeeds for array value\033[0m\n");
        }
    }

    /* Test 81: json::array(const value&) throws for non-array value */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v(99);
        try {
            stimela::json::array arr(v);
            (void)arr;
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 81: json::array(const value&) throws for non-array value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 81: json::array(const value&) throws for non-array value\033[0m\n");
        }
    }

    /* Test 82: json::array copy constructor performs deep copy */
    {
        report.total++;
        stimela::json::array a({stimela::json::value(1)});
        stimela::json::array b(a);
        a.push(stimela::json::value(2));
        bool ok = (a.length() == 2) && (b.length() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 82: json::array copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 82: json::array copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 83: json::array move constructor transfers elements */
    {
        report.total++;
        stimela::json::array a({stimela::json::value(3), stimela::json::value(4)});
        stimela::json::array b(static_cast<stimela::json::array&&>(a));
        bool ok = (b.length() == 2) && (fabs(b.at(0).as_number() - 3.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 83: json::array move constructor transfers elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 83: json::array move constructor transfers elements\033[0m\n");
        }
    }

    /* Test 84: json::array::push() appends elements */
    {
        report.total++;
        stimela::json::array arr;
        arr.push(stimela::json::value("first"));
        arr.push(stimela::json::value("second"));
        bool ok = (arr.length() == 2) && (strcmp(arr.at(1).as_string().data(), "second") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 84: json::array::push() appends elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 84: json::array::push() appends elements\033[0m\n");
        }
    }

    /* Test 85: json::array::pop() removes and returns last element */
    {
        report.total++;
        stimela::json::array arr({stimela::json::value(10), stimela::json::value(20)});
        stimela::json::value last = arr.pop();
        bool ok = (arr.length() == 1) && (fabs(last.as_number() - 20.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 85: json::array::pop() removes and returns last element\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 85: json::array::pop() removes and returns last element\033[0m\n");
        }
    }

    /* Test 86: json::array::clear() empties all elements */
    {
        report.total++;
        stimela::json::array arr({stimela::json::value(1), stimela::json::value(2), stimela::json::value(3)});
        arr.clear();
        bool ok = (arr.length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 86: json::array::clear() empties all elements\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 86: json::array::clear() empties all elements\033[0m\n");
        }
    }

    /* Test 87: json::array::operator[] reads and mutates element in place */
    {
        report.total++;
        stimela::json::array arr({stimela::json::value(1), stimela::json::value(2)});
        arr[0] = stimela::json::value(99);
        bool ok = (fabs(arr[0].as_number() - 99.0) < 1e-9) && (fabs(arr[1].as_number() - 2.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 87: json::array::operator[] reads and mutates element in place\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 87: json::array::operator[] reads and mutates element in place\033[0m\n");
        }
    }

    /* Test 88: json::array::stringify(0) serializes empty array */
    {
        report.total++;
        stimela::json::array arr;
        stimela::string s = arr.stringify(0);
        bool ok = (strcmp(s.data(), "[]") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 88: json::array::stringify(0) serializes empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 88: json::array::stringify(0) serializes empty array\033[0m\n");
        }
    }

    /* Test 89: json::array::stringify(0) serializes populated array */
    {
        report.total++;
        stimela::json::array arr({
            stimela::json::value(1),
            stimela::json::value("a"),
            stimela::json::value(true)
        });
        stimela::string s = arr.stringify(0);
        bool ok = (strcmp(s.data(), "[1,\"a\",true]") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 89: json::array::stringify(0) serializes populated array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 89: json::array::stringify(0) serializes populated array\033[0m\n");
        }
    }

    /* Test 90: json::array::stringify(2) formats with indentation and newlines */
    {
        report.total++;
        stimela::json::array arr({stimela::json::value(1), stimela::json::value(2)});
        stimela::string s = arr.stringify(2);
        bool ok = (strcmp(s.data(), "[\n  1,\n  2\n]") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 90: json::array::stringify(2) formats with indentation and newlines\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 90: json::array::stringify(2) formats with indentation and newlines\033[0m\n");
        }
    }

    /* Test 91: json::array copy and move assignment */
    {
        report.total++;
        stimela::json::array a({stimela::json::value(5)});
        stimela::json::array b;
        stimela::json::array c;
        b = a;
        c = static_cast<stimela::json::array&&>(b);
        bool ok = (c.length() == 1) && (fabs(c.at(0).as_number() - 5.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 91: json::array copy and move assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 91: json::array copy and move assignment\033[0m\n");
        }
    }

    /* Test 92: json::array operator== and operator!= */
    {
        report.total++;
        stimela::json::array a({stimela::json::value(1), stimela::json::value(2)});
        stimela::json::array b({stimela::json::value(1), stimela::json::value(2)});
        stimela::json::array c({stimela::json::value(1), stimela::json::value(3)});
        bool ok = (a == b) && !(a == c) && (a != c) && !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 92: json::array operator== and operator!=\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 92: json::array operator== and operator!=\033[0m\n");
        }
    }

    /* ==================== stimela::json::object ==================== */

    /* Test 93: json::object() default constructor creates empty object */
    {
        report.total++;
        stimela::json::object obj;
        bool ok = obj.is_object() && (obj.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 93: json::object() default constructor creates empty object\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 93: json::object() default constructor creates empty object\033[0m\n");
        }
    }

    /* Test 94: json::object(initializer_list) populates entries */
    {
        report.total++;
        stimela::json::object obj({
            {stimela::string("name"), stimela::json::value("stimela")},
            {stimela::string("version"), stimela::json::value(1)}
        });
        bool ok = (obj.size() == 2)
            && (strcmp(obj.get(stimela::string("name")).as_string().data(), "stimela") == 0)
            && (fabs(obj.get(stimela::string("version")).as_number() - 1.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 94: json::object(initializer_list) populates entries\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 94: json::object(initializer_list) populates entries\033[0m\n");
        }
    }

    /* Test 95: json::object(const stimela::map&) constructor */
    {
        report.total++;
        stimela::map<stimela::string, stimela::json::value> m({
            {stimela::string("active"), stimela::json::value(true)}
        });
        stimela::json::object obj(m);
        bool ok = (obj.size() == 1) && (obj.get(stimela::string("active")).as_boolean() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 95: json::object(const stimela::map&) constructor\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 95: json::object(const stimela::map&) constructor\033[0m\n");
        }
    }

    /* Test 96: json::object(const value&) succeeds for object value */
    {
        report.total++;
        stimela::json::object src({{stimela::string("x"), stimela::json::value(42)}});
        stimela::json::value v(src.as_object());
        stimela::json::object dst(v);
        bool ok = (dst.size() == 1) && (fabs(dst.get(stimela::string("x")).as_number() - 42.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 96: json::object(const value&) succeeds for object value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 96: json::object(const value&) succeeds for object value\033[0m\n");
        }
    }

    /* Test 97: json::object(const value&) throws for non-object value */
    {
        report.total++;
        bool threw = false;
        stimela::json::value v("not an object");
        try {
            stimela::json::object obj(v);
            (void)obj;
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 97: json::object(const value&) throws for non-object value\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 97: json::object(const value&) throws for non-object value\033[0m\n");
        }
    }

    /* Test 98: json::object copy constructor performs deep copy */
    {
        report.total++;
        stimela::json::object a({{stimela::string("k"), stimela::json::value(1)}});
        stimela::json::object b(a);
        a.set(stimela::string("k2"), stimela::json::value(2));
        bool ok = (a.size() == 2) && (b.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 98: json::object copy constructor performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 98: json::object copy constructor performs deep copy\033[0m\n");
        }
    }

    /* Test 99: json::object move constructor transfers entries */
    {
        report.total++;
        stimela::json::object a({{stimela::string("k"), stimela::json::value("v")}});
        stimela::json::object b(static_cast<stimela::json::object&&>(a));
        bool ok = (b.size() == 1) && (strcmp(b.get(stimela::string("k")).as_string().data(), "v") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 99: json::object move constructor transfers entries\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 99: json::object move constructor transfers entries\033[0m\n");
        }
    }

    /* Test 100: json::object::has() returns true for present key and false for missing key */
    {
        report.total++;
        stimela::json::object obj({{stimela::string("exists"), stimela::json::value(1)}});
        bool ok = obj.has(stimela::string("exists")) && !obj.has(stimela::string("missing"));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 100: json::object::has() returns true for present key and false for missing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 100: json::object::has() returns true for present key and false for missing key\033[0m\n");
        }
    }

    /* Test 101: json::object::set() inserts new key and overwrites existing key */
    {
        report.total++;
        stimela::json::object obj;
        obj.set(stimela::string("count"), stimela::json::value(1));
        obj.set(stimela::string("count"), stimela::json::value(2));
        bool ok = (obj.size() == 1) && (fabs(obj.get(stimela::string("count")).as_number() - 2.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 101: json::object::set() inserts new key and overwrites existing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 101: json::object::set() inserts new key and overwrites existing key\033[0m\n");
        }
    }

    /* Test 102: json::object::remove() deletes existing key and returns true */
    {
        report.total++;
        stimela::json::object obj({{stimela::string("a"), stimela::json::value(1)}});
        bool removed = obj.remove(stimela::string("a"));
        bool ok = removed && (obj.size() == 0) && !obj.has(stimela::string("a"));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 102: json::object::remove() deletes existing key and returns true\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 102: json::object::remove() deletes existing key and returns true\033[0m\n");
        }
    }

    /* Test 103: json::object::remove() returns false for missing key */
    {
        report.total++;
        stimela::json::object obj({{stimela::string("a"), stimela::json::value(1)}});
        bool removed = obj.remove(stimela::string("nonexistent"));
        bool ok = !removed && (obj.size() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 103: json::object::remove() returns false for missing key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 103: json::object::remove() returns false for missing key\033[0m\n");
        }
    }

    /* Test 104: json::object::clear() empties object */
    {
        report.total++;
        stimela::json::object obj({
            {stimela::string("a"), stimela::json::value(1)},
            {stimela::string("b"), stimela::json::value(2)}
        });
        obj.clear();
        bool ok = (obj.size() == 0) && !obj.has(stimela::string("a"));
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 104: json::object::clear() empties object\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 104: json::object::clear() empties object\033[0m\n");
        }
    }

    /* Test 105: json::object::keys() returns all keys */
    {
        report.total++;
        stimela::json::object obj({
            {stimela::string("k1"), stimela::json::value(1)},
            {stimela::string("k2"), stimela::json::value(2)}
        });
        stimela::array<stimela::string> ks = obj.keys();
        bool ok = (ks.length() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 105: json::object::keys() returns all keys\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 105: json::object::keys() returns all keys\033[0m\n");
        }
    }

    /* Test 106: json::object::values() returns all values */
    {
        report.total++;
        stimela::json::object obj({
            {stimela::string("k1"), stimela::json::value(10)},
            {stimela::string("k2"), stimela::json::value(20)}
        });
        stimela::json::array vals(obj.values());
        bool ok = (vals.length() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 106: json::object::values() returns all values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 106: json::object::values() returns all values\033[0m\n");
        }
    }

    /* Test 107: json::object::entries() returns all key-value pairs */
    {
        report.total++;
        stimela::json::object obj({
            {stimela::string("k1"), stimela::json::value(10)},
            {stimela::string("k2"), stimela::json::value(20)}
        });
        stimela::array<stimela::pair<stimela::string, stimela::json::value>> es = obj.entries();
        bool ok = (es.length() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 107: json::object::entries() returns all key-value pairs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 107: json::object::entries() returns all key-value pairs\033[0m\n");
        }
    }

    /* Test 108: json::object::operator[] retrieves value by key */
    {
        report.total++;
        stimela::json::object obj({{stimela::string("lang"), stimela::json::value("C++")}});
        stimela::json::value v = obj[stimela::string("lang")];
        bool ok = v.is_string() && (strcmp(v.as_string().data(), "C++") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 108: json::object::operator[] retrieves value by key\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 108: json::object::operator[] retrieves value by key\033[0m\n");
        }
    }

    /* Test 109: json::object::stringify(0) serializes empty object */
    {
        report.total++;
        stimela::json::object obj;
        stimela::string s = obj.stringify(0);
        bool ok = (strcmp(s.data(), "{}") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 109: json::object::stringify(0) serializes empty object\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 109: json::object::stringify(0) serializes empty object\033[0m\n");
        }
    }

    /* Test 110: json::object::stringify(0) serializes single key-value pair */
    {
        report.total++;
        stimela::json::object obj({{stimela::string("a"), stimela::json::value(1)}});
        stimela::string s = obj.stringify(0);
        bool ok = (strcmp(s.data(), "{\"a\":1}") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 110: json::object::stringify(0) serializes single key-value pair\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 110: json::object::stringify(0) serializes single key-value pair\033[0m\n");
        }
    }

    /* Test 111: json::object::stringify(2) formats with indentation */
    {
        report.total++;
        stimela::json::object obj({{stimela::string("a"), stimela::json::value(1)}});
        stimela::string s = obj.stringify(2);
        bool ok = (strcmp(s.data(), "{\n  \"a\": 1\n}") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 111: json::object::stringify(2) formats with indentation\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 111: json::object::stringify(2) formats with indentation\033[0m\n");
        }
    }

    /* Test 112: json::object copy and move assignment */
    {
        report.total++;
        stimela::json::object a({{stimela::string("k"), stimela::json::value(7)}});
        stimela::json::object b;
        stimela::json::object c;
        b = a;
        c = static_cast<stimela::json::object&&>(b);
        bool ok = (c.size() == 1) && (fabs(c.get(stimela::string("k")).as_number() - 7.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 112: json::object copy and move assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 112: json::object copy and move assignment\033[0m\n");
        }
    }

    /* Test 113: json::object operator== and operator!= */
    {
        report.total++;
        stimela::json::object a({{stimela::string("k"), stimela::json::value(1)}});
        stimela::json::object b({{stimela::string("k"), stimela::json::value(1)}});
        stimela::json::object c({{stimela::string("k"), stimela::json::value(2)}});
        bool ok = (a == b) && !(a == c) && (a != c) && !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 113: json::object operator== and operator!=\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 113: json::object operator== and operator!=\033[0m\n");
        }
    }

    /* ==================== stimela::json::parse ==================== */

    /* Test 114: parse() parses null literal */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("null"));
        bool ok = v.is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 114: parse() parses null literal\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 114: parse() parses null literal\033[0m\n");
        }
    }

    /* Test 115: parse() parses true literal */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("true"));
        bool ok = v.is_boolean() && (v.as_boolean() == true);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 115: parse() parses true literal\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 115: parse() parses true literal\033[0m\n");
        }
    }

    /* Test 116: parse() parses false literal */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("false"));
        bool ok = v.is_boolean() && (v.as_boolean() == false);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 116: parse() parses false literal\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 116: parse() parses false literal\033[0m\n");
        }
    }

    /* Test 117: parse() parses positive integer */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("42"));
        bool ok = v.is_number() && (fabs(v.as_number() - 42.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 117: parse() parses positive integer\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 117: parse() parses positive integer\033[0m\n");
        }
    }

    /* Test 118: parse() parses negative floating-point number */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("-3.14"));
        bool ok = v.is_number() && (fabs(v.as_number() - (-3.14)) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 118: parse() parses negative floating-point number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 118: parse() parses negative floating-point number\033[0m\n");
        }
    }

    /* Test 119: parse() parses scientific notation number */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("1.5e2"));
        bool ok = v.is_number() && (fabs(v.as_number() - 150.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 119: parse() parses scientific notation number\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 119: parse() parses scientific notation number\033[0m\n");
        }
    }

    /* Test 120: parse() parses basic string */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("\"hello world\""));
        bool ok = v.is_string() && (strcmp(v.as_string().data(), "hello world") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 120: parse() parses basic string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 120: parse() parses basic string\033[0m\n");
        }
    }

    /* Test 121: parse() parses string with escape sequences */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("\"a\\nb\\tc\\\"d\\\\e\""));
        bool ok = v.is_string() && (strcmp(v.as_string().data(), "a\nb\tc\"d\\e") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 121: parse() parses string with escape sequences\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 121: parse() parses string with escape sequences\033[0m\n");
        }
    }

    /* Test 122: parse() parses empty array */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("[]"));
        bool ok = v.is_array() && (stimela::json::array(v).length() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 122: parse() parses empty array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 122: parse() parses empty array\033[0m\n");
        }
    }

    /* Test 123: parse() parses mixed-type array */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("[1, \"two\", true, null]"));
        stimela::json::array arr(v);
        bool ok = (arr.length() == 4)
            && (fabs(arr.at(0).as_number() - 1.0) < 1e-9)
            && (strcmp(arr.at(1).as_string().data(), "two") == 0)
            && (arr.at(2).as_boolean() == true)
            && arr.at(3).is_null();
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 123: parse() parses mixed-type array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 123: parse() parses mixed-type array\033[0m\n");
        }
    }

    /* Test 124: parse() parses nested arrays */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("[[1, 2], [3, 4]]"));
        stimela::json::array outer(v);
        stimela::json::array inner0(outer.at(0));
        stimela::json::array inner1(outer.at(1));
        bool ok = (outer.length() == 2)
            && (fabs(inner0.at(0).as_number() - 1.0) < 1e-9)
            && (fabs(inner1.at(1).as_number() - 4.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 124: parse() parses nested arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 124: parse() parses nested arrays\033[0m\n");
        }
    }

    /* Test 125: parse() parses empty object */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("{}"));
        bool ok = v.is_object() && (stimela::json::object(v).size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 125: parse() parses empty object\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 125: parse() parses empty object\033[0m\n");
        }
    }

    /* Test 126: parse() parses object with multiple key-value pairs */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("{\"a\": 1, \"b\": \"two\", \"c\": false}"));
        stimela::json::object obj(v);
        bool ok = (obj.size() == 3)
            && (fabs(obj.get(stimela::string("a")).as_number() - 1.0) < 1e-9)
            && (strcmp(obj.get(stimela::string("b")).as_string().data(), "two") == 0)
            && (obj.get(stimela::string("c")).as_boolean() == false);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 126: parse() parses object with multiple key-value pairs\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 126: parse() parses object with multiple key-value pairs\033[0m\n");
        }
    }

    /* Test 127: parse() parses nested objects and arrays */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string("{\"user\": {\"name\": \"ada\", \"scores\": [10, 20]}}"));
        stimela::json::object root(v);
        stimela::json::object user(root.get(stimela::string("user")));
        stimela::json::array scores(user.get(stimela::string("scores")));
        bool ok = (strcmp(user.get(stimela::string("name")).as_string().data(), "ada") == 0)
            && (scores.length() == 2)
            && (fabs(scores.at(1).as_number() - 20.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 127: parse() parses nested objects and arrays\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 127: parse() parses nested objects and arrays\033[0m\n");
        }
    }

    /* Test 128: parse() ignores surrounding and internal whitespace */
    {
        report.total++;
        stimela::json::value v = stimela::json::parse(stimela::string(" \t\n\r { \"k\" \t:\n [ 1 , 2 ] } \r\n "));
        stimela::json::object obj(v);
        stimela::json::array arr(obj.get(stimela::string("k")));
        bool ok = (arr.length() == 2) && (fabs(arr.at(0).as_number() - 1.0) < 1e-9);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 128: parse() ignores surrounding and internal whitespace\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 128: parse() ignores surrounding and internal whitespace\033[0m\n");
        }
    }

    /* Test 129: parse() throws on empty input */
    {
        report.total++;
        bool threw = false;
        try {
            (void)stimela::json::parse(stimela::string(""));
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 129: parse() throws on empty input\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 129: parse() throws on empty input\033[0m\n");
        }
    }

    /* Test 130: parse() throws on trailing garbage */
    {
        report.total++;
        bool threw = false;
        try {
            (void)stimela::json::parse(stimela::string("123 extra"));
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 130: parse() throws on trailing garbage\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 130: parse() throws on trailing garbage\033[0m\n");
        }
    }

    /* Test 131: parse() throws on unclosed array */
    {
        report.total++;
        bool threw = false;
        try {
            (void)stimela::json::parse(stimela::string("[1, 2"));
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 131: parse() throws on unclosed array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 131: parse() throws on unclosed array\033[0m\n");
        }
    }

    /* Test 132: parse() throws on unclosed object */
    {
        report.total++;
        bool threw = false;
        try {
            (void)stimela::json::parse(stimela::string("{\"a\": 1"));
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 132: parse() throws on unclosed object\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 132: parse() throws on unclosed object\033[0m\n");
        }
    }

    /* Test 133: parse() throws on malformed literal */
    {
        report.total++;
        bool threw = false;
        try {
            (void)stimela::json::parse(stimela::string("tru"));
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 133: parse() throws on malformed literal\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 133: parse() throws on malformed literal\033[0m\n");
        }
    }

    /* Test 134: parse() throws on trailing comma in array */
    {
        report.total++;
        bool threw = false;
        try {
            (void)stimela::json::parse(stimela::string("[1, 2,]"));
        } catch (...) {
            threw = true;
        }
        if (threw) {
            report.passed++;
            printf("\033[32m[PASS] Test 134: parse() throws on trailing comma in array\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 134: parse() throws on trailing comma in array\033[0m\n");
        }
    }

    /* Test 135: stringify() and parse() round-trip preserves structure and values */
    {
        report.total++;
        stimela::json::object orig({
            {stimela::string("id"), stimela::json::value(7)},
            {stimela::string("active"), stimela::json::value(true)},
            {stimela::string("tags"), stimela::json::array({stimela::json::value("c++"), stimela::json::value("json")})}
        });
        stimela::string serialized = orig.stringify(0);
        stimela::json::value parsed = stimela::json::parse(serialized);
        bool ok = (parsed == orig);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 135: stringify() and parse() round-trip preserves structure and values\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 135: stringify() and parse() round-trip preserves structure and values\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}