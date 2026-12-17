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
        stimela::queue<int> q;
        bool ok = (q.length() == 0 && q.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Default constructor initializes empty queue with 0 length and capacity" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Default constructor initializes empty queue with 0 length and capacity" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<int> q;
        q.push(10);
        bool ok = (q.length() == 1 && q.capacity() == 2 && q.at(0) == 10);
        q.push(20);
        ok = ok && (q.length() == 2 && q.capacity() == 4 && q.at(0) == 10 && q.at(1) == 20);
        q.push(30);
        ok = ok && (q.length() == 3 && q.capacity() == 6 && q.at(0) == 10 && q.at(2) == 30);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: push() appends elements to back and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: push() appends elements to back and maintains capacity at 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<int> q;
        q.push(10);
        q.push(20);
        q.push(30);
        int p1 = q.pop();
        bool ok = (p1 == 10 && q.length() == 2 && q.capacity() == 4 && q.at(0) == 20);
        int p2 = q.pop();
        ok = ok && (p2 == 20 && q.length() == 1 && q.capacity() == 2 && q.at(0) == 30);
        int p3 = q.pop();
        ok = ok && (p3 == 30 && q.length() == 0 && q.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: pop() removes elements in FIFO order and shrinks capacity to 2n" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: pop() removes elements in FIFO order and shrinks capacity to 2n" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<int> q;
        int val = q.pop();
        bool ok = (val == 0 && q.length() == 0 && q.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: pop() on empty queue returns default T() without underflow" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: pop() on empty queue returns default T() without underflow" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<int> orig;
        orig.push(1);
        orig.push(2);
        orig.push(3);
        stimela::queue<int> copy(orig);
        copy.pop();
        copy.push(99);
        bool ok = (orig.length() == 3 && orig.capacity() == 6 && orig.at(0) == 1 && orig.at(2) == 3 &&
                   copy.length() == 3 && copy.capacity() == 6 && copy.at(0) == 2 && copy.at(2) == 99);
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
        stimela::queue<int> src;
        src.push(7);
        src.push(8);
        src.push(9);
        stimela::queue<int> moved((stimela::queue<int>&&)(src));
        bool ok = (moved.length() == 3 && moved.capacity() == 6 &&
                   moved.at(0) == 7 && moved.at(2) == 9 &&
                   src.length() == 0 && src.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Move constructor transfers ownership and resets moved-from queue" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Move constructor transfers ownership and resets moved-from queue" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<int> a;
        a.push(100);
        a.push(200);
        stimela::queue<int> b;
        b.push(5);
        b = a;
        b = b;
        b.pop();
        bool ok = (a.length() == 2 && a.at(0) == 100 && a.at(1) == 200 &&
                   b.length() == 1 && b.capacity() == 2 && b.at(0) == 200);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Copy assignment duplicates queue and safely handles self-assignment" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Copy assignment duplicates queue and safely handles self-assignment" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<int> a;
        a.push(11);
        a.push(22);
        stimela::queue<int> b;
        b.push(99);
        b = (stimela::queue<int>&&)(a);
        b = (stimela::queue<int>&&)(b);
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
        stimela::queue<int> q;
        q.push(1);
        q.push(2);
        bool ok = (q.pop() == 1);
        q.push(3);
        q.push(4);
        ok = ok && (q.pop() == 2 && q.pop() == 3 && q.pop() == 4 &&
                    q.length() == 0 && q.capacity() == 0 && q.pop() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Interleaved push() and pop() operations preserve FIFO ordering" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Interleaved push() and pop() operations preserve FIFO ordering" COLOR_RESET "\n", test_num);
        }
    }

    {
        stimela::queue<stimela::string> q;
        q.push("first");
        q.push("second");
        q.push("third");
        bool ok = (q.length() == 3 && q.capacity() == 6 &&
                   q.pop() == stimela::string("first") &&
                   q.pop() == stimela::string("second") &&
                   q.pop() == stimela::string("third") &&
                   q.length() == 0 && q.capacity() == 0);
        ++test_num;
        if (ok) {
            ++passed;
            printf(COLOR_GREEN "[PASS] Test %02d: Queue works cleanly with stimela::string elements" COLOR_RESET "\n", test_num);
        } else {
            ++failed;
            printf(COLOR_RED "[FAIL] Test %02d: Queue works cleanly with stimela::string elements" COLOR_RESET "\n", test_num);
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