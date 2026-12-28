// Windows gives a program 1 MB of stack, which is too small for these matrices: ask for 16 MB
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#elif defined(_WIN32)
asm(".section .drectve\n\t.ascii \" -stack 16777216\"\n\t.text");
#endif

// TEST FILE: the examples from the project PDF
// Part 1: the program code (main() is renamed calculator())
// Part 2: the tests (bottom of the file)

#define main calculator
#include "Matrix.cpp"
#undef main
#include <cctype>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

// =====================================================
// PART 2: THE TESTS
// =====================================================
int passed = 0;
int total = 0;

// Converts the program's row-per-line output into the PDF's matrix notation.
string normalizeOutput(const string& output) {
    istringstream lines(output);
    vector<string> rows;
    string line;
    while (getline(lines, line)) {
        while (!line.empty() && isspace(static_cast<unsigned char>(line.back()))) {
            line.pop_back();
        }
        if (!line.empty()) {
            rows.push_back(line);
        }
    }

    if (rows.size() < 2) {
        return rows.empty() ? "" : rows[0];
    }

    string normalized = "[";
    for (size_t i = 0; i < rows.size(); i++) {
        if (i > 0) {
            normalized += ";";
        }
        normalized += rows[i];
    }
    normalized += "]";
    return normalized;
}

// Runs the program with the given input and returns its output in PDF notation.
string runProgram(string input) {
    istringstream fakeKeyboard(input);
    ostringstream fakeScreen;
    streambuf* oldIn = cin.rdbuf(fakeKeyboard.rdbuf());
    streambuf* oldOut = cout.rdbuf(fakeScreen.rdbuf());
    cin.clear();
    calculator();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);

    return fakeScreen.str();
}

// Compares the actual result with the expected result
void test(string name, string input1, string op, string input2, string expected) {
    string actual = runProgram(input1 + "\n" + op + "\n" + input2 + "\n");
    total++;
    cout << "Test " << total << ": " << name << "\n";
    cout << "  Input:    " << input1 << " " << op << " " << input2 << "\n";
    cout << "  Expected: " << expected << "\n";
    cout << "  Actual:\n" << actual; // your own print layout
    if (normalizeOutput(actual) == expected) {
        passed++;
        cout << "PASS\n\n";
    }
    else {
        cout << "FAIL\n\n";
    }
}

int main() {
    cout << "===== Examples from the project PDF =====\n\n";
    test("Example 1 - Add", "[1 -2.5 3;4 5.25 6;7 8 9.12]", "+", "[3 4.2 10.2;12 -1 0;67 2 13]", "[4 1.7 13.2;16 4.25 6;74 10 22.12]");
    test("Example 2 - Power", "[1 -2.5;4 5.2]", "^", "2", "[-9 -15.5;24.8 17.04]");
    test("Example 3 - Transpose", "[1 -2.5;4 5.2]", "T", "", "[1 4;-2.5 5.2]");
    test("Example 4 - Determinant", "[1 -2.5;4 5.2]", "D", "", "15.2");
    test("Example 5 - Inverse", "[1 -2.5;4 5.2]", "I", "", "[0.3421 0.1645;-0.2632 0.0658]");
    test("Example 6 - ERROR: rows with different sizes", "[1 -2.5 10;4 5.2]", "", "", "ERROR");
    test("Example 7 - ERROR: determinant of a non-square matrix", "[1 -2.5;4 5.2 12]", "D", "", "ERROR");
    test("Example 8 - ERROR: wrong sizes for multiply", "[1 -2.5 3;4 5.25 6;7 8 9.12]", "*", "[3 4.2 10.2;12 -1 0]", "ERROR");

    cout << "===== Extra: operators and complex values with no example in the PDF =====\n\n";
    test("Subtract", "[5 6;7 8]", "-", "[1 2;3 4]", "[4 4;4 4]");
    test("Multiply", "[1 2;3 4]", "*", "[5 6;7 8]", "[19 22;43 50]");
    test("Divide", "[2 4;6 8]", "/", "[2 0;0 2]", "[1 2;3 4]");
    test("Complex add", "[1+2i 3;4 5-1i]", "+", "[1 1;1 1]", "[2+2i 4;5 6-1i]");

    cout << "Result: " << passed << " of " << total << " tests passed\n";
    return 0;
}