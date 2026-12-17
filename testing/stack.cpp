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
        stimela::stack<int> s;
        bool ok = (s.length() == 0 && s.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty stack with 0 length and capacity" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty stack with 0 length and capacity" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> s;
        s.push(10);
        bool ok = (s.length() == 1 && s.capacity() == 2 && s.at(0) == 10);
        s.push(20);
        ok = ok && (s.length() == 2 && s.capacity() == 4 && s.at(1) == 20);
        s.push(30);
        ok = ok && (s.length() == 3 && s.capacity() == 6 && s.at(2) == 30);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: push() appends elements to top and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: push() appends elements to top and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> s;
        s.push(10);
        s.push(20);
        s.push(30);
        int p1 = s.pop();
        bool ok = (p1 == 30 && s.length() == 2 && s.capacity() == 4);
        int p2 = s.pop();
        ok = ok && (p2 == 20 && s.length() == 1 && s.capacity() == 2);
        int p3 = s.pop();
        ok = ok && (p3 == 10 && s.length() == 0 && s.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: pop() removes elements in LIFO order and shrinks capacity to 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: pop() removes elements in LIFO order and shrinks capacity to 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> s;
        int val = s.pop();
        bool ok = (val == 0 && s.length() == 0 && s.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: pop() on empty stack returns default T() without underflow" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: pop() on empty stack returns default T() without underflow" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> orig;
        orig.push(1);
        orig.push(2);
        orig.push(3);
        stimela::stack<int> copy(orig);
        copy.pop();
        copy.push(99);
        bool ok = (orig.length() == 3 && orig.capacity() == 6 && orig.at(2) == 3 &&
                   copy.length() == 3 && copy.capacity() == 6 && copy.at(2) == 99);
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
        stimela::stack<int> src;
        src.push(7);
        src.push(8);
        src.push(9);
        stimela::stack<int> moved((stimela::stack<int>&&)(src));
        bool ok = (moved.length() == 3 && moved.capacity() == 6 &&
                   moved.at(0) == 7 && moved.at(2) == 9 &&
                   src.length() == 0 && src.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and resets moved-from stack" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and resets moved-from stack" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> a;
        a.push(100);
        a.push(200);
        stimela::stack<int> b;
        b.push(5);
        b = a;
        b = b;
        b.pop();
        bool ok = (a.length() == 2 && a.at(1) == 200 &&
                   b.length() == 1 && b.capacity() == 2 && b.at(0) == 100);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy assignment duplicates stack and safely handles self-assignment" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy assignment duplicates stack and safely handles self-assignment" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> a;
        a.push(11);
        a.push(22);
        stimela::stack<int> b;
        b.push(99);
        b = (stimela::stack<int>&&)(a);
        b = (stimela::stack<int>&&)(b);
        bool ok = (b.length() == 2 && b.capacity() == 4 &&
                   b.at(0) == 11 && b.at(1) == 22 &&
                   a.length() == 0 && a.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move assignment transfers ownership and safely handles self-assignment" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move assignment transfers ownership and safely handles self-assignment" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<int> s;
        s.push(1);
        s.push(2);
        bool ok = (s.pop() == 2);
        s.push(3);
        s.push(4);
        ok = ok && (s.pop() == 4 && s.pop() == 3 && s.pop() == 1 &&
                    s.length() == 0 && s.capacity() == 0 && s.pop() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Interleaved push() and pop() operations preserve LIFO ordering" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Interleaved push() and pop() operations preserve LIFO ordering" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::stack<stimela::string> s;
        s.push("first");
        s.push("second");
        s.push("third");
        bool ok = (s.length() == 3 && s.capacity() == 6 &&
                   s.pop() == stimela::string("third") &&
                   s.pop() == stimela::string("second") &&
                   s.pop() == stimela::string("first") &&
                   s.length() == 0 && s.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Stack works cleanly with stimela::string elements" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Stack works cleanly with stimela::string elements" COLOR_RESET "\n", test_num);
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