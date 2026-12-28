// Tests for Matrix sum() and sub(). Keep next to Matrix.cpp.
#define main matrix_program_main
#include "Matrix.cpp"
#undef main

int passed = 0;
int failed = 0;

bool isEqual(Matrix a, Matrix b) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            if (a.getRealVal(i, j) != b.getRealVal(i, j) ||
                a.getImagVal(i, j) != b.getImagVal(i, j)) return false;
    return true;
}

void test(const string& name, const string& a, char op, const string& b, const string& expected) {
    cout << "--- " << name << " ---" << endl;
    cout << "Input:    " << a << " " << op << " " << b << endl;
    cout << "Expected: " << expected << endl;
    cout << "Output:" << endl;

    Matrix result = (op == '+') ? sum(parser(a), parser(b)) : sub(parser(a), parser(b));
    printMatrix(result);

    bool ok = isEqual(result, parser(expected));
    cout << (ok ? "PASS" : "FAIL") << endl << endl;
    ok ? passed++ : failed++;
}

int main() {
    test("add real",       "[1 2;3 4]",         '+', "[5 6;7 8]",      "[6 8;10 12]");
    test("sub complex",    "[1+2i 3-4i;-5i i]", '-', "[1+i 1-i;2 -i]", "[i 2-3i;-2-5i 2i]");
    test("add one row",    "[10 -20 30]",       '+', "[-i 2i 1.5]",    "[10-i -20+2i 31.5]");
    test("sub one column", "[12.5;-7i;i]",      '-', "[2.5;3i;-i]",    "[10;-10i;2i]");
    test("add to zero",    "[1+i -2]",          '+', "[-1-i 2]",       "[0 0]");

    cout << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}
