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

    {
        stimela::error e;
        bool ok = (e.name().data() != nullptr && strcmp(e.name().data(), "Error") == 0 &&
                   e.message().data() != nullptr && strcmp(e.message().data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor sets name to \"Error\" and message to empty string" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor sets name to \"Error\" and message to empty string" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error e(stimela::string("TypeError"));
        bool ok = (e.name().data() != nullptr && strcmp(e.name().data(), "TypeError") == 0 &&
                   e.message().data() != nullptr && strcmp(e.message().data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Name constructor sets custom name and leaves message empty" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Name constructor sets custom name and leaves message empty" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error e(stimela::string("RangeError"), stimela::string("Index out of bounds"));
        bool ok = (e.name().data() != nullptr && strcmp(e.name().data(), "RangeError") == 0 &&
                   e.message().data() != nullptr && strcmp(e.message().data(), "Index out of bounds") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Name and message constructor sets both fields accurately" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Name and message constructor sets both fields accurately" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error e(stimela::string(""), stimela::string(""));
        bool ok = (e.name().data() != nullptr && strcmp(e.name().data(), "") == 0 &&
                   e.message().data() != nullptr && strcmp(e.message().data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Name and message constructor accepts empty strings" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Name and message constructor accepts empty strings" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error e;
        e.name(stimela::string("SyntaxError"));
        bool ok = (strcmp(e.name().data(), "SyntaxError") == 0 && strcmp(e.message().data(), "") == 0);
        e.name(stimela::string(""));
        ok = ok && (strcmp(e.name().data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: name() setter updates name without affecting message" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: name() setter updates name without affecting message" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error e(stimela::string("ReferenceError"));
        e.message(stimela::string("Variable is not defined"));
        bool ok = (strcmp(e.name().data(), "ReferenceError") == 0 &&
                   strcmp(e.message().data(), "Variable is not defined") == 0);
        e.message(stimela::string(""));
        ok = ok && (strcmp(e.message().data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: message() setter updates message without affecting name" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: message() setter updates message without affecting name" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error orig(stimela::string("NetworkError"), stimela::string("Connection lost"));
        stimela::error copy(orig);
        copy.name(stimela::string("TimeoutError"));
        copy.message(stimela::string("Request timed out"));
        bool ok = (strcmp(orig.name().data(), "NetworkError") == 0 &&
                   strcmp(orig.message().data(), "Connection lost") == 0 &&
                   strcmp(copy.name().data(), "TimeoutError") == 0 &&
                   strcmp(copy.message().data(), "Request timed out") == 0);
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
        stimela::error src(stimela::string("IOError"), stimela::string("Disk full"));
        stimela::error moved((stimela::error&&)(src));
        bool ok = (moved.name().data() != nullptr && strcmp(moved.name().data(), "IOError") == 0 &&
                   moved.message().data() != nullptr && strcmp(moved.message().data(), "Disk full") == 0 &&
                   src.name().size() == 0 && src.name().data() != nullptr && strcmp(src.name().data(), "") == 0 &&
                   src.message().size() == 0 && src.message().data() != nullptr && strcmp(src.message().data(), "") == 0);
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
        stimela::error a(stimela::string("AuthError"), stimela::string("Invalid token"));
        stimela::error b(stimela::string("TempError"), stimela::string("Temp message"));
        b = a;
        b = b;
        b.message(stimela::string("Modified"));
        bool ok = (strcmp(a.name().data(), "AuthError") == 0 &&
                   strcmp(a.message().data(), "Invalid token") == 0 &&
                   strcmp(b.name().data(), "AuthError") == 0 &&
                   strcmp(b.message().data(), "Modified") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy assignment performs deep copy and safely handles self-assignment" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy assignment performs deep copy and safely handles self-assignment" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::error a(stimela::string("ParseError"), stimela::string("Unexpected token"));
        stimela::error b(stimela::string("OldError"), stimela::string("Old message"));
        b = (stimela::error&&)(a);
        b = (stimela::error&&)(b);
        bool ok = (b.name().data() != nullptr && strcmp(b.name().data(), "ParseError") == 0 &&
                   b.message().data() != nullptr && strcmp(b.message().data(), "Unexpected token") == 0 &&
                   a.name().size() == 0 && a.name().data() != nullptr && strcmp(a.name().data(), "") == 0 &&
                   a.message().size() == 0 && a.message().data() != nullptr && strcmp(a.message().data(), "") == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move assignment transfers ownership and safely handles self-assignment" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move assignment transfers ownership and safely handles self-assignment" COLOR_RESET "\n", test_num);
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