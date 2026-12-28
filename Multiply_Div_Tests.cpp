// Windows gives a program 1 MB of stack, which is too small for these matrices: ask for 16 MB
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#elif defined(_WIN32)
asm(".section .drectve\n\t.ascii \" -stack 16777216\"\n\t.text");
#endif

#include <cmath>
#include <iostream>
#include <string>
// Keep next to Matrix.cpp.
#define main matrix_program_main
#include "Matrix.cpp"
#undef main
#include <cmath>

// Adapters: an empty (0x0) result means the operation failed.
bool multiply(const Matrix& a, const Matrix& b, Matrix& out) { out = multiply(a, b); return out.getRows() != 0; }
bool inverse(const Matrix& a, Matrix& out) { out = inv(a); return out.getRows() != 0; }
bool divideMatrices(const Matrix& a, const Matrix& b, Matrix& out) { out = div(a, b); return out.getRows() != 0; }

bool matrixEquals(const Matrix& actual, const Matrix& expected, double tolerance = 1e-9) {
    if (actual.getRows() != expected.getRows() || actual.getCols() != expected.getCols()) return false;
    for (int i = 0; i < actual.getRows(); ++i) {
        for (int j = 0; j < actual.getCols(); ++j) {
            if (abs(actual.getRealVal(i, j) - expected.getRealVal(i, j)) > tolerance ||
                abs(actual.getImagVal(i, j) - expected.getImagVal(i, j)) > tolerance) return false;
        }
    }
    return true;
}

void runMatrixTest(const string& name, bool operationSucceeded, bool expectedSuccess,
                   const Matrix& actual, const Matrix& expected) {
    bool successMatches = operationSucceeded == expectedSuccess;
    bool valuesMatch = successMatches && (!expectedSuccess || matrixEquals(actual, expected));

    cout << "\n" << name << "\n";
    cout << "Expected success: " << (expectedSuccess ? "true" : "false") << "\n";
    if (expectedSuccess) {
        cout << "Expected value:\n";
        printMatrix(expected);
        cout << "Actual value:\n";
        printMatrix(actual);
    } else {
        cout << "Expected value: operation should fail\n";
        cout << "Actual: operation " << (operationSucceeded ? "succeeded" : "failed") << "\n";
    }
    cout << (valuesMatch ? "PASS" : "FAIL") << "\n";
}

int main() {
    // 1. Basic 2x2 multiplication.
    Matrix a(2, 2);
    a.setRealVal(0, 0, 1); a.setRealVal(0, 1, 2);
    a.setRealVal(1, 0, 3); a.setRealVal(1, 1, 4);

    Matrix b(2, 2);
    b.setRealVal(0, 0, 5); b.setRealVal(0, 1, 6);
    b.setRealVal(1, 0, 7); b.setRealVal(1, 1, 8);

    Matrix product;
    bool success = multiply(a, b, product);
    Matrix productExpected(2, 2);
    productExpected.setRealVal(0, 0, 19); productExpected.setRealVal(0, 1, 22);
    productExpected.setRealVal(1, 0, 43); productExpected.setRealVal(1, 1, 50);
    runMatrixTest("Test 1: Multiply 2x2 matrices", success, true, product, productExpected);

    // 2. Rectangular multiplication.
    Matrix left(2, 3);
    left.setRealVal(0, 0, 1); left.setRealVal(0, 1, 2); left.setRealVal(0, 2, 3);
    left.setRealVal(1, 0, 4); left.setRealVal(1, 1, 5); left.setRealVal(1, 2, 6);

    Matrix right(3, 1);
    right.setRealVal(0, 0, 7);
    right.setRealVal(1, 0, 8);
    right.setRealVal(2, 0, 9);

    Matrix rectangularProduct;
    success = multiply(left, right, rectangularProduct);
    Matrix rectangularExpected(2, 1);
    rectangularExpected.setRealVal(0, 0, 50);
    rectangularExpected.setRealVal(1, 0, 122);
    runMatrixTest("Test 2: Multiply rectangular matrices", success, true,
                  rectangularProduct, rectangularExpected);

    // 3. Complex multiplication.
    Matrix complexA(1, 1);
    complexA.setRealVal(0, 0, 1); complexA.setImagVal(0, 0, 2);
    Matrix complexB(1, 1);
    complexB.setRealVal(0, 0, 3); complexB.setImagVal(0, 0, 4);

    Matrix complexProduct;
    success = multiply(complexA, complexB, complexProduct);
    Matrix complexExpected(1, 1);
    complexExpected.setRealVal(0, 0, -5); complexExpected.setImagVal(0, 0, 10);
    runMatrixTest("Test 3: Complex multiplication", success, true,
                  complexProduct, complexExpected);

    // 4. Invalid multiplication dimensions.
    Matrix mismatchA(2, 2);
    Matrix mismatchB(3, 2);
    Matrix mismatchProduct;
    success = multiply(mismatchA, mismatchB, mismatchProduct);
    runMatrixTest("Test 4: Reject incompatible dimensions", success, false,
                  mismatchProduct, Matrix());

    // 5. Inverse of a real matrix.
    Matrix inverseA;
    success = inverse(a, inverseA);
    Matrix inverseExpected(2, 2);
    inverseExpected.setRealVal(0, 0, -2); inverseExpected.setRealVal(0, 1, 1);
    inverseExpected.setRealVal(1, 0, 1.5); inverseExpected.setRealVal(1, 1, -0.5);
    runMatrixTest("Test 5: Inverse of [[1,2],[3,4]]", success, true,
                  inverseA, inverseExpected);

    // 6. Inverse of a complex diagonal matrix.
    Matrix complexInverseInput(2, 2);
    complexInverseInput.setRealVal(0, 0, 1); complexInverseInput.setImagVal(0, 0, 1);
    complexInverseInput.setRealVal(1, 1, 1); complexInverseInput.setImagVal(1, 1, -1);

    Matrix complexInverse;
    success = inverse(complexInverseInput, complexInverse);
    Matrix complexInverseExpected(2, 2);
    complexInverseExpected.setRealVal(0, 0, 0.5); complexInverseExpected.setImagVal(0, 0, -0.5);
    complexInverseExpected.setRealVal(1, 1, 0.5); complexInverseExpected.setImagVal(1, 1, 0.5);
    runMatrixTest("Test 6: Inverse of a complex matrix", success, true,
                  complexInverse, complexInverseExpected);

    // 7. Singular matrix should have no inverse.
    Matrix singular(2, 2);
    singular.setRealVal(0, 0, 1); singular.setRealVal(0, 1, 2);
    singular.setRealVal(1, 0, 2); singular.setRealVal(1, 1, 4);

    Matrix singularInverse;
    success = inverse(singular, singularInverse);
    runMatrixTest("Test 7: Reject singular matrix", success, false,
                  singularInverse, Matrix());

    // 8. Divide a real matrix by a diagonal matrix.
    Matrix dividend(2, 2);
    dividend.setRealVal(0, 0, 4); dividend.setRealVal(0, 1, 6);
    dividend.setRealVal(1, 0, 8); dividend.setRealVal(1, 1, 10);

    Matrix divisor(2, 2);
    divisor.setRealVal(0, 0, 2);
    divisor.setRealVal(1, 1, 2);

    Matrix quotient;
    success = divideMatrices(dividend, divisor, quotient);
    Matrix quotientExpected(2, 2);
    quotientExpected.setRealVal(0, 0, 2); quotientExpected.setRealVal(0, 1, 3);
    quotientExpected.setRealVal(1, 0, 4); quotientExpected.setRealVal(1, 1, 5);
    runMatrixTest("Test 8: Divide real matrices", success, true,
                  quotient, quotientExpected);

    // 9. Divide an identity matrix by a complex matrix.
    Matrix complexDivisor(2, 2);
    complexDivisor.setRealVal(0, 0, 1);
    complexDivisor.setImagVal(0, 0, 1);
    complexDivisor.setRealVal(1, 1, 1);
    complexDivisor.setImagVal(1, 1, -1);

    Matrix complexDividend(2, 2);
    complexDividend.setRealVal(0, 0, 1);
    complexDividend.setRealVal(1, 1, 1);

    Matrix complexQuotient;
    success = divideMatrices(complexDividend, complexDivisor, complexQuotient);
    Matrix complexQuotientExpected(2, 2);
    complexQuotientExpected.setRealVal(0, 0, 0.5);
    complexQuotientExpected.setImagVal(0, 0, -0.5);
    complexQuotientExpected.setRealVal(1, 1, 0.5);
    complexQuotientExpected.setImagVal(1, 1, 0.5);
    runMatrixTest("Test 9: Divide by a complex matrix", success, true,
                  complexQuotient, complexQuotientExpected);

    // 10. Reject division when the divisor is singular.
    Matrix validDividend(2, 2);
    validDividend.setRealVal(0, 0, 1); validDividend.setRealVal(0, 1, 2);
    validDividend.setRealVal(1, 0, 3); validDividend.setRealVal(1, 1, 4);

    Matrix invalidDivisor(2, 2);
    invalidDivisor.setRealVal(0, 0, 1); invalidDivisor.setRealVal(0, 1, 2);
    invalidDivisor.setRealVal(1, 0, 2); invalidDivisor.setRealVal(1, 1, 4);

    Matrix failedQuotient;
    success = divideMatrices(validDividend, invalidDivisor, failedQuotient);
    runMatrixTest("Test 10: Reject division by a singular matrix", success, false,
                  failedQuotient, Matrix());

    cout << "\nAll matrix tests completed.\n";
    return 0;
}
