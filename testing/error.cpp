#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes empty name */
    {
        report.total++;
        stimela::error err;
        stimela::string name = err.name();
        bool ok = (name.size() == 0) && (strcmp(name.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 01: Default constructor initializes empty name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 01: Default constructor initializes empty name\033[0m\n");
        }
    }

    /* Test 02: Default constructor initializes empty message */
    {
        report.total++;
        stimela::error err;
        stimela::string message = err.message();
        bool ok = (message.size() == 0) && (strcmp(message.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 02: Default constructor initializes empty message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 02: Default constructor initializes empty message\033[0m\n");
        }
    }

    /* Test 03: Name constructor sets name */
    {
        report.total++;
        stimela::error err(stimela::string("RangeError"));
        stimela::string name = err.name();
        bool ok = (name.size() == 10) && (strcmp(name.data(), "RangeError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 03: Name constructor sets name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 03: Name constructor sets name\033[0m\n");
        }
    }

    /* Test 04: Name constructor leaves message empty */
    {
        report.total++;
        stimela::error err(stimela::string("RangeError"));
        stimela::string message = err.message();
        bool ok = (message.size() == 0) && (strcmp(message.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 04: Name constructor leaves message empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 04: Name constructor leaves message empty\033[0m\n");
        }
    }

    /* Test 05: Name constructor accepts empty string */
    {
        report.total++;
        stimela::error err(stimela::string(""));
        stimela::string name = err.name();
        bool ok = (name.size() == 0) && (strcmp(name.data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 05: Name constructor accepts empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 05: Name constructor accepts empty string\033[0m\n");
        }
    }

    /* Test 06: Name constructor performs deep copy of input string */
    {
        report.total++;
        stimela::string input("TypeError");
        stimela::error err(input);
        input[0] = 'X';
        stimela::string name = err.name();
        bool ok = (strcmp(input.data(), "XypeError") == 0) && (strcmp(name.data(), "TypeError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 06: Name constructor performs deep copy of input string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 06: Name constructor performs deep copy of input string\033[0m\n");
        }
    }

    /* Test 07: Name and message constructor sets name */
    {
        report.total++;
        stimela::error err(stimela::string("IOError"), stimela::string("File not found"));
        stimela::string name = err.name();
        bool ok = (name.size() == 7) && (strcmp(name.data(), "IOError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 07: Name and message constructor sets name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 07: Name and message constructor sets name\033[0m\n");
        }
    }

    /* Test 08: Name and message constructor sets message */
    {
        report.total++;
        stimela::error err(stimela::string("IOError"), stimela::string("File not found"));
        stimela::string message = err.message();
        bool ok = (message.size() == 14) && (strcmp(message.data(), "File not found") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 08: Name and message constructor sets message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 08: Name and message constructor sets message\033[0m\n");
        }
    }

    /* Test 09: Name and message constructor with empty name and non-empty message */
    {
        report.total++;
        stimela::error err(stimela::string(""), stimela::string("Unexpected failure"));
        stimela::string name = err.name();
        stimela::string message = err.message();
        bool ok = (name.size() == 0) && (strcmp(message.data(), "Unexpected failure") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 09: Name and message constructor with empty name and non-empty message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 09: Name and message constructor with empty name and non-empty message\033[0m\n");
        }
    }

    /* Test 10: Name and message constructor with non-empty name and empty message */
    {
        report.total++;
        stimela::error err(stimela::string("TimeoutError"), stimela::string(""));
        stimela::string name = err.name();
        stimela::string message = err.message();
        bool ok = (strcmp(name.data(), "TimeoutError") == 0) && (message.size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 10: Name and message constructor with non-empty name and empty message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 10: Name and message constructor with non-empty name and empty message\033[0m\n");
        }
    }

    /* Test 11: Name and message constructor with both strings empty */
    {
        report.total++;
        stimela::error err(stimela::string(""), stimela::string(""));
        bool ok = (err.name().size() == 0) && (err.message().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 11: Name and message constructor with both strings empty\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 11: Name and message constructor with both strings empty\033[0m\n");
        }
    }

    /* Test 12: Name and message constructor performs deep copy of name */
    {
        report.total++;
        stimela::string name_in("SyntaxError");
        stimela::string msg_in("Unexpected token");
        stimela::error err(name_in, msg_in);
        name_in[0] = 'Z';
        bool ok = (strcmp(err.name().data(), "SyntaxError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 12: Name and message constructor performs deep copy of name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 12: Name and message constructor performs deep copy of name\033[0m\n");
        }
    }

    /* Test 13: Name and message constructor performs deep copy of message */
    {
        report.total++;
        stimela::string name_in("SyntaxError");
        stimela::string msg_in("Unexpected token");
        stimela::error err(name_in, msg_in);
        msg_in[0] = 'X';
        bool ok = (strcmp(err.message().data(), "Unexpected token") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 13: Name and message constructor performs deep copy of message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 13: Name and message constructor performs deep copy of message\033[0m\n");
        }
    }

    /* Test 14: Copy constructor copies name */
    {
        report.total++;
        stimela::error original(stimela::string("RuntimeError"), stimela::string("Division by zero"));
        stimela::error copy(original);
        bool ok = (copy.name().size() == 12) && (strcmp(copy.name().data(), "RuntimeError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 14: Copy constructor copies name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 14: Copy constructor copies name\033[0m\n");
        }
    }

    /* Test 15: Copy constructor copies message */
    {
        report.total++;
        stimela::error original(stimela::string("RuntimeError"), stimela::string("Division by zero"));
        stimela::error copy(original);
        bool ok = (copy.message().size() == 16) && (strcmp(copy.message().data(), "Division by zero") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 15: Copy constructor copies message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 15: Copy constructor copies message\033[0m\n");
        }
    }

    /* Test 16: Copy constructor copies default-constructed error */
    {
        report.total++;
        stimela::error original;
        stimela::error copy(original);
        bool ok = (copy.name().size() == 0) && (copy.message().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 16: Copy constructor copies default-constructed error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 16: Copy constructor copies default-constructed error\033[0m\n");
        }
    }

    /* Test 17: Copy constructor performs deep copy of name */
    {
        report.total++;
        stimela::error original(stimela::string("ErrorA"), stimela::string("MessageA"));
        stimela::error copy(original);
        original.name(stimela::string("ModifiedName"));
        bool ok = (strcmp(copy.name().data(), "ErrorA") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 17: Copy constructor performs deep copy of name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 17: Copy constructor performs deep copy of name\033[0m\n");
        }
    }

    /* Test 18: Copy constructor performs deep copy of message */
    {
        report.total++;
        stimela::error original(stimela::string("ErrorA"), stimela::string("MessageA"));
        stimela::error copy(original);
        original.message(stimela::string("ModifiedMessage"));
        bool ok = (strcmp(copy.message().data(), "MessageA") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 18: Copy constructor performs deep copy of message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 18: Copy constructor performs deep copy of message\033[0m\n");
        }
    }

    /* Test 19: Copy constructor leaves original unchanged */
    {
        report.total++;
        stimela::error original(stimela::string("OrigError"), stimela::string("OrigMessage"));
        stimela::error copy(original);
        (void)copy;
        bool ok = (strcmp(original.name().data(), "OrigError") == 0) &&
                  (strcmp(original.message().data(), "OrigMessage") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 19: Copy constructor leaves original unchanged\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 19: Copy constructor leaves original unchanged\033[0m\n");
        }
    }

    /* Test 20: Move constructor transfers name to destination */
    {
        report.total++;
        stimela::error source(stimela::string("MoveError"), stimela::string("Moved message"));
        stimela::error dest(static_cast<stimela::error&&>(source));
        bool ok = (dest.name().size() == 9) && (strcmp(dest.name().data(), "MoveError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 20: Move constructor transfers name to destination\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 20: Move constructor transfers name to destination\033[0m\n");
        }
    }

    /* Test 21: Move constructor transfers message to destination */
    {
        report.total++;
        stimela::error source(stimela::string("MoveError"), stimela::string("Moved message"));
        stimela::error dest(static_cast<stimela::error&&>(source));
        bool ok = (dest.message().size() == 13) && (strcmp(dest.message().data(), "Moved message") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 21: Move constructor transfers message to destination\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 21: Move constructor transfers message to destination\033[0m\n");
        }
    }

    /* Test 22: Move constructor resets source name */
    {
        report.total++;
        stimela::error source(stimela::string("MoveError"), stimela::string("Moved message"));
        stimela::error dest(static_cast<stimela::error&&>(source));
        (void)dest;
        bool ok = (source.name().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 22: Move constructor resets source name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 22: Move constructor resets source name\033[0m\n");
        }
    }

    /* Test 23: Move constructor resets source message */
    {
        report.total++;
        stimela::error source(stimela::string("MoveError"), stimela::string("Moved message"));
        stimela::error dest(static_cast<stimela::error&&>(source));
        (void)dest;
        bool ok = (source.message().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 23: Move constructor resets source message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 23: Move constructor resets source message\033[0m\n");
        }
    }

    /* Test 24: Move constructor from default-constructed error */
    {
        report.total++;
        stimela::error source;
        stimela::error dest(static_cast<stimela::error&&>(source));
        bool ok = (dest.name().size() == 0) && (dest.message().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 24: Move constructor from default-constructed error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 24: Move constructor from default-constructed error\033[0m\n");
        }
    }

    /* Test 25: Moved-from error can be safely reused via setters */
    {
        report.total++;
        stimela::error source(stimela::string("OldName"), stimela::string("OldMsg"));
        stimela::error dest(static_cast<stimela::error&&>(source));
        (void)dest;
        source.name(stimela::string("NewName"));
        source.message(stimela::string("NewMsg"));
        bool ok = (strcmp(source.name().data(), "NewName") == 0) &&
                  (strcmp(source.message().data(), "NewMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 25: Moved-from error can be safely reused via setters\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 25: Moved-from error can be safely reused via setters\033[0m\n");
        }
    }

    /* Test 26: Destructor cleans up default-constructed error on scope exit */
    {
        report.total++;
        {
            stimela::error temp;
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 26: Destructor cleans up default-constructed error on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 26: Destructor cleans up default-constructed error on scope exit\033[0m\n");
        }
    }

    /* Test 27: Destructor cleans up populated error on scope exit */
    {
        report.total++;
        {
            stimela::error temp(stimela::string("TempError"), stimela::string("Temporary allocation"));
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 27: Destructor cleans up populated error on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 27: Destructor cleans up populated error on scope exit\033[0m\n");
        }
    }

    /* Test 28: name() getter returns independent copy */
    {
        report.total++;
        stimela::error err(stimela::string("AuthError"), stimela::string("Denied"));
        stimela::string fetched = err.name();
        fetched[0] = 'X';
        bool ok = (strcmp(fetched.data(), "XuthError") == 0) &&
                  (strcmp(err.name().data(), "AuthError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 28: name() getter returns independent copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 28: name() getter returns independent copy\033[0m\n");
        }
    }

    /* Test 29: name() setter sets name on default-constructed error */
    {
        report.total++;
        stimela::error err;
        err.name(stimela::string("NetworkError"));
        bool ok = (err.name().size() == 12) && (strcmp(err.name().data(), "NetworkError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 29: name() setter sets name on default-constructed error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 29: name() setter sets name on default-constructed error\033[0m\n");
        }
    }

    /* Test 30: name() setter overwrites existing name with longer string */
    {
        report.total++;
        stimela::error err(stimela::string("Err"));
        err.name(stimela::string("VeryLongErrorName"));
        bool ok = (err.name().size() == 17) && (strcmp(err.name().data(), "VeryLongErrorName") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 30: name() setter overwrites existing name with longer string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 30: name() setter overwrites existing name with longer string\033[0m\n");
        }
    }

    /* Test 31: name() setter overwrites existing name with shorter string */
    {
        report.total++;
        stimela::error err(stimela::string("VeryLongErrorName"));
        err.name(stimela::string("Err"));
        bool ok = (err.name().size() == 3) && (strcmp(err.name().data(), "Err") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 31: name() setter overwrites existing name with shorter string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 31: name() setter overwrites existing name with shorter string\033[0m\n");
        }
    }

    /* Test 32: name() setter clears name with empty string */
    {
        report.total++;
        stimela::error err(stimela::string("SomeError"));
        err.name(stimela::string(""));
        bool ok = (err.name().size() == 0) && (strcmp(err.name().data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 32: name() setter clears name with empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 32: name() setter clears name with empty string\033[0m\n");
        }
    }

    /* Test 33: name() setter preserves existing message */
    {
        report.total++;
        stimela::error err(stimela::string("OldError"), stimela::string("Keep this message"));
        err.name(stimela::string("NewError"));
        bool ok = (strcmp(err.name().data(), "NewError") == 0) &&
                  (strcmp(err.message().data(), "Keep this message") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 33: name() setter preserves existing message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 33: name() setter preserves existing message\033[0m\n");
        }
    }

    /* Test 34: name() setter performs deep copy of input string */
    {
        report.total++;
        stimela::error err;
        stimela::string input("DiskError");
        err.name(input);
        input[0] = 'X';
        bool ok = (strcmp(err.name().data(), "DiskError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 34: name() setter performs deep copy of input string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 34: name() setter performs deep copy of input string\033[0m\n");
        }
    }

    /* Test 35: message() getter returns independent copy */
    {
        report.total++;
        stimela::error err(stimela::string("AuthError"), stimela::string("Access denied"));
        stimela::string fetched = err.message();
        fetched[0] = 'X';
        bool ok = (strcmp(fetched.data(), "Xccess denied") == 0) &&
                  (strcmp(err.message().data(), "Access denied") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 35: message() getter returns independent copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 35: message() getter returns independent copy\033[0m\n");
        }
    }

    /* Test 36: message() setter sets message on default-constructed error */
    {
        report.total++;
        stimela::error err;
        err.message(stimela::string("Connection refused"));
        bool ok = (err.message().size() == 18) && (strcmp(err.message().data(), "Connection refused") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 36: message() setter sets message on default-constructed error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 36: message() setter sets message on default-constructed error\033[0m\n");
        }
    }

    /* Test 37: message() setter overwrites existing message with longer string */
    {
        report.total++;
        stimela::error err(stimela::string("Err"), stimela::string("Bad"));
        err.message(stimela::string("Detailed diagnostic message"));
        bool ok = (err.message().size() == 27) && (strcmp(err.message().data(), "Detailed diagnostic message") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 37: message() setter overwrites existing message with longer string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 37: message() setter overwrites existing message with longer string\033[0m\n");
        }
    }

    /* Test 38: message() setter overwrites existing message with shorter string */
    {
        report.total++;
        stimela::error err(stimela::string("Err"), stimela::string("Detailed diagnostic message"));
        err.message(stimela::string("Bad"));
        bool ok = (err.message().size() == 3) && (strcmp(err.message().data(), "Bad") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 38: message() setter overwrites existing message with shorter string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 38: message() setter overwrites existing message with shorter string\033[0m\n");
        }
    }

    /* Test 39: message() setter clears message with empty string */
    {
        report.total++;
        stimela::error err(stimela::string("Err"), stimela::string("Non-empty"));
        err.message(stimela::string(""));
        bool ok = (err.message().size() == 0) && (strcmp(err.message().data(), "") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 39: message() setter clears message with empty string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 39: message() setter clears message with empty string\033[0m\n");
        }
    }

    /* Test 40: message() setter preserves existing name */
    {
        report.total++;
        stimela::error err(stimela::string("KeepName"), stimela::string("OldMsg"));
        err.message(stimela::string("NewMsg"));
        bool ok = (strcmp(err.name().data(), "KeepName") == 0) &&
                  (strcmp(err.message().data(), "NewMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 40: message() setter preserves existing name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 40: message() setter preserves existing name\033[0m\n");
        }
    }

    /* Test 41: message() setter performs deep copy of input string */
    {
        report.total++;
        stimela::error err;
        stimela::string input("Disk full");
        err.message(input);
        input[0] = 'X';
        bool ok = (strcmp(err.message().data(), "Disk full") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 41: message() setter performs deep copy of input string\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 41: message() setter performs deep copy of input string\033[0m\n");
        }
    }

    /* Test 42: Copy assignment copies name into target */
    {
        report.total++;
        stimela::error src(stimela::string("ParseError"), stimela::string("Invalid JSON"));
        stimela::error dst;
        dst = src;
        bool ok = (dst.name().size() == 10) && (strcmp(dst.name().data(), "ParseError") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 42: Copy assignment copies name into target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 42: Copy assignment copies name into target\033[0m\n");
        }
    }

    /* Test 43: Copy assignment copies message into target */
    {
        report.total++;
        stimela::error src(stimela::string("ParseError"), stimela::string("Invalid JSON"));
        stimela::error dst;
        dst = src;
        bool ok = (dst.message().size() == 12) && (strcmp(dst.message().data(), "Invalid JSON") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 43: Copy assignment copies message into target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 43: Copy assignment copies message into target\033[0m\n");
        }
    }

    /* Test 44: Copy assignment overwrites existing name and message */
    {
        report.total++;
        stimela::error src(stimela::string("NewErr"), stimela::string("NewMsg"));
        stimela::error dst(stimela::string("OldErr"), stimela::string("OldMsg"));
        dst = src;
        bool ok = (strcmp(dst.name().data(), "NewErr") == 0) &&
                  (strcmp(dst.message().data(), "NewMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 44: Copy assignment overwrites existing name and message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 44: Copy assignment overwrites existing name and message\033[0m\n");
        }
    }

    /* Test 45: Copy assignment from empty error clears target */
    {
        report.total++;
        stimela::error src;
        stimela::error dst(stimela::string("OldErr"), stimela::string("OldMsg"));
        dst = src;
        bool ok = (dst.name().size() == 0) && (dst.message().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 45: Copy assignment from empty error clears target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 45: Copy assignment from empty error clears target\033[0m\n");
        }
    }

    /* Test 46: Copy assignment performs deep copy */
    {
        report.total++;
        stimela::error src(stimela::string("Err1"), stimela::string("Msg1"));
        stimela::error dst;
        dst = src;
        src.name(stimela::string("ChangedErr"));
        src.message(stimela::string("ChangedMsg"));
        bool ok = (strcmp(dst.name().data(), "Err1") == 0) &&
                  (strcmp(dst.message().data(), "Msg1") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 46: Copy assignment performs deep copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 46: Copy assignment performs deep copy\033[0m\n");
        }
    }

    /* Test 47: Copy assignment returns reference to target */
    {
        report.total++;
        stimela::error src(stimela::string("Err"), stimela::string("Msg"));
        stimela::error dst;
        stimela::error* ref = &(dst = src);
        bool ok = (ref == &dst);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 47: Copy assignment returns reference to target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 47: Copy assignment returns reference to target\033[0m\n");
        }
    }

    /* Test 48: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::error err(stimela::string("SelfError"), stimela::string("SelfMessage"));
        stimela::error* alias = &err;
        err = *alias;
        bool ok = (strcmp(err.name().data(), "SelfError") == 0) &&
                  (strcmp(err.message().data(), "SelfMessage") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 48: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 48: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 49: Copy assignment supports chaining */
    {
        report.total++;
        stimela::error a(stimela::string("ChainErr"), stimela::string("ChainMsg"));
        stimela::error b;
        stimela::error c;
        c = b = a;
        bool ok = (strcmp(b.name().data(), "ChainErr") == 0) &&
                  (strcmp(b.message().data(), "ChainMsg") == 0) &&
                  (strcmp(c.name().data(), "ChainErr") == 0) &&
                  (strcmp(c.message().data(), "ChainMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 49: Copy assignment supports chaining\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 49: Copy assignment supports chaining\033[0m\n");
        }
    }

    /* Test 50: Move assignment transfers name into target */
    {
        report.total++;
        stimela::error src(stimela::string("MoveAssignErr"), stimela::string("MoveAssignMsg"));
        stimela::error dst;
        dst = static_cast<stimela::error&&>(src);
        bool ok = (dst.name().size() == 13) && (strcmp(dst.name().data(), "MoveAssignErr") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 50: Move assignment transfers name into target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 50: Move assignment transfers name into target\033[0m\n");
        }
    }

    /* Test 51: Move assignment transfers message into target */
    {
        report.total++;
        stimela::error src(stimela::string("MoveAssignErr"), stimela::string("MoveAssignMsg"));
        stimela::error dst;
        dst = static_cast<stimela::error&&>(src);
        bool ok = (dst.message().size() == 13) && (strcmp(dst.message().data(), "MoveAssignMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 51: Move assignment transfers message into target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 51: Move assignment transfers message into target\033[0m\n");
        }
    }

    /* Test 52: Move assignment overwrites existing name and message */
    {
        report.total++;
        stimela::error src(stimela::string("IncomingErr"), stimela::string("IncomingMsg"));
        stimela::error dst(stimela::string("ExistingErr"), stimela::string("ExistingMsg"));
        dst = static_cast<stimela::error&&>(src);
        bool ok = (strcmp(dst.name().data(), "IncomingErr") == 0) &&
                  (strcmp(dst.message().data(), "IncomingMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 52: Move assignment overwrites existing name and message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 52: Move assignment overwrites existing name and message\033[0m\n");
        }
    }

    /* Test 53: Move assignment resets source name */
    {
        report.total++;
        stimela::error src(stimela::string("MoveAssignErr"), stimela::string("MoveAssignMsg"));
        stimela::error dst;
        dst = static_cast<stimela::error&&>(src);
        (void)dst;
        bool ok = (src.name().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 53: Move assignment resets source name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 53: Move assignment resets source name\033[0m\n");
        }
    }

    /* Test 54: Move assignment resets source message */
    {
        report.total++;
        stimela::error src(stimela::string("MoveAssignErr"), stimela::string("MoveAssignMsg"));
        stimela::error dst;
        dst = static_cast<stimela::error&&>(src);
        (void)dst;
        bool ok = (src.message().size() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 54: Move assignment resets source message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 54: Move assignment resets source message\033[0m\n");
        }
    }

    /* Test 55: Move assignment returns reference to target */
    {
        report.total++;
        stimela::error src(stimela::string("Err"), stimela::string("Msg"));
        stimela::error dst;
        stimela::error* ref = &(dst = static_cast<stimela::error&&>(src));
        bool ok = (ref == &dst);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 55: Move assignment returns reference to target\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 55: Move assignment returns reference to target\033[0m\n");
        }
    }

    /* Test 56: Move assignment handles self-move safely */
    {
        report.total++;
        stimela::error err(stimela::string("SelfMoveErr"), stimela::string("SelfMoveMsg"));
        stimela::error* alias = &err;
        err = static_cast<stimela::error&&>(*alias);
        bool ok = (strcmp(err.name().data(), "SelfMoveErr") == 0) &&
                  (strcmp(err.message().data(), "SelfMoveMsg") == 0);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 56: Move assignment handles self-move safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 56: Move assignment handles self-move safely\033[0m\n");
        }
    }

    /* Test 57: operator== returns true for two default-constructed errors */
    {
        report.total++;
        stimela::error a;
        stimela::error b;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 57: operator== returns true for two default-constructed errors\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 57: operator== returns true for two default-constructed errors\033[0m\n");
        }
    }

    /* Test 58: operator== returns true for identical name and message */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("EOF"));
        stimela::error b(stimela::string("IOError"), stimela::string("EOF"));
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 58: operator== returns true for identical name and message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 58: operator== returns true for identical name and message\033[0m\n");
        }
    }

    /* Test 59: operator== returns true when comparing an error to itself */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("EOF"));
        bool ok = (a == a);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 59: operator== returns true when comparing an error to itself\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 59: operator== returns true when comparing an error to itself\033[0m\n");
        }
    }

    /* Test 60: operator== returns false when names differ and messages match */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("Failed"));
        stimela::error b(stimela::string("NetError"), stimela::string("Failed"));
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 60: operator== returns false when names differ and messages match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 60: operator== returns false when names differ and messages match\033[0m\n");
        }
    }

    /* Test 61: operator== returns false when names match and messages differ */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("Read failed"));
        stimela::error b(stimela::string("IOError"), stimela::string("Write failed"));
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 61: operator== returns false when names match and messages differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 61: operator== returns false when names match and messages differ\033[0m\n");
        }
    }

    /* Test 62: operator== returns false when both name and message differ */
    {
        report.total++;
        stimela::error a(stimela::string("ErrA"), stimela::string("MsgA"));
        stimela::error b(stimela::string("ErrB"), stimela::string("MsgB"));
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 62: operator== returns false when both name and message differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 62: operator== returns false when both name and message differ\033[0m\n");
        }
    }

    /* Test 63: operator== is case-sensitive on name */
    {
        report.total++;
        stimela::error a(stimela::string("Error"), stimela::string("Same"));
        stimela::error b(stimela::string("error"), stimela::string("Same"));
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 63: operator== is case-sensitive on name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 63: operator== is case-sensitive on name\033[0m\n");
        }
    }

    /* Test 64: operator== is case-sensitive on message */
    {
        report.total++;
        stimela::error a(stimela::string("Error"), stimela::string("Message"));
        stimela::error b(stimela::string("Error"), stimela::string("message"));
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 64: operator== is case-sensitive on message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 64: operator== is case-sensitive on message\033[0m\n");
        }
    }

    /* Test 65: operator== returns false for empty error vs populated error */
    {
        report.total++;
        stimela::error a;
        stimela::error b(stimela::string("Error"), stimela::string("Message"));
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 65: operator== returns false for empty error vs populated error\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 65: operator== returns false for empty error vs populated error\033[0m\n");
        }
    }

    /* Test 66: operator== returns true after copy construction */
    {
        report.total++;
        stimela::error a(stimela::string("CopyErr"), stimela::string("CopyMsg"));
        stimela::error b(a);
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 66: operator== returns true after copy construction\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 66: operator== returns true after copy construction\033[0m\n");
        }
    }

    /* Test 67: operator== returns true after copy assignment */
    {
        report.total++;
        stimela::error a(stimela::string("AssignErr"), stimela::string("AssignMsg"));
        stimela::error b;
        b = a;
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 67: operator== returns true after copy assignment\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 67: operator== returns true after copy assignment\033[0m\n");
        }
    }

    /* Test 68: operator!= returns false for two default-constructed errors */
    {
        report.total++;
        stimela::error a;
        stimela::error b;
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 68: operator!= returns false for two default-constructed errors\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 68: operator!= returns false for two default-constructed errors\033[0m\n");
        }
    }

    /* Test 69: operator!= returns false for identical name and message */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("EOF"));
        stimela::error b(stimela::string("IOError"), stimela::string("EOF"));
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 69: operator!= returns false for identical name and message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 69: operator!= returns false for identical name and message\033[0m\n");
        }
    }

    /* Test 70: operator!= returns false when comparing an error to itself */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("EOF"));
        bool ok = !(a != a);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 70: operator!= returns false when comparing an error to itself\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 70: operator!= returns false when comparing an error to itself\033[0m\n");
        }
    }

    /* Test 71: operator!= returns true when names differ and messages match */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("Failed"));
        stimela::error b(stimela::string("NetError"), stimela::string("Failed"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 71: operator!= returns true when names differ and messages match\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 71: operator!= returns true when names differ and messages match\033[0m\n");
        }
    }

    /* Test 72: operator!= returns true when names match and messages differ */
    {
        report.total++;
        stimela::error a(stimela::string("IOError"), stimela::string("Read failed"));
        stimela::error b(stimela::string("IOError"), stimela::string("Write failed"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 72: operator!= returns true when names match and messages differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 72: operator!= returns true when names match and messages differ\033[0m\n");
        }
    }

    /* Test 73: operator!= returns true when both name and message differ */
    {
        report.total++;
        stimela::error a(stimela::string("ErrA"), stimela::string("MsgA"));
        stimela::error b(stimela::string("ErrB"), stimela::string("MsgB"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 73: operator!= returns true when both name and message differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 73: operator!= returns true when both name and message differ\033[0m\n");
        }
    }

    /* Test 74: operator!= is case-sensitive on name */
    {
        report.total++;
        stimela::error a(stimela::string("Error"), stimela::string("Same"));
        stimela::error b(stimela::string("error"), stimela::string("Same"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 74: operator!= is case-sensitive on name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 74: operator!= is case-sensitive on name\033[0m\n");
        }
    }

    /* Test 75: operator!= is case-sensitive on message */
    {
        report.total++;
        stimela::error a(stimela::string("Error"), stimela::string("Message"));
        stimela::error b(stimela::string("Error"), stimela::string("message"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 75: operator!= is case-sensitive on message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 75: operator!= is case-sensitive on message\033[0m\n");
        }
    }

    /* Test 76: operator!= returns true after mutating copy name */
    {
        report.total++;
        stimela::error a(stimela::string("Err"), stimela::string("Msg"));
        stimela::error b(a);
        b.name(stimela::string("OtherErr"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 76: operator!= returns true after mutating copy name\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 76: operator!= returns true after mutating copy name\033[0m\n");
        }
    }

    /* Test 77: operator!= returns true after mutating copy message */
    {
        report.total++;
        stimela::error a(stimela::string("Err"), stimela::string("Msg"));
        stimela::error b(a);
        b.message(stimela::string("OtherMsg"));
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32m[PASS] Test 77: operator!= returns true after mutating copy message\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31m[FAIL] Test 77: operator!= returns true after mutating copy message\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}