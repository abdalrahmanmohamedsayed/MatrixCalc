#pragma once
#include <iostream>
#include <algorithm>
#include <complex>
using namespace std;

class Matrix {
private:
    int rows;
    int cols;
    double realValues[100][100] = {};
    double imagValues[100][100] = {};

public:
    Matrix() : rows(1), cols(1) {}
    Matrix(int r, int c) : rows(r), cols(c) {}

    void setRows(int r) { rows = r; }
    void setCols(int c) { cols = c; }

    void setRealVal(int r, int c, double val) { realValues[r][c] = val; }
    void setImagVal(int r, int c, double val) { imagValues[r][c] = val; }

    double getRealVal(int r, int c) const { return realValues[r][c]; }
    double getImagVal(int r, int c) const { return imagValues[r][c]; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
};

inline bool inverse(const Matrix& matrix, Matrix& result) {
    int n = matrix.getRows();

    if (n <= 0 || n != matrix.getCols() || n > 100) {
        return false;
    }

    complex<double> augmented[100][200];
    double scale = 0.0;

    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            augmented[row][col] = {
                matrix.getRealVal(row, col),
                matrix.getImagVal(row, col)
            };
            scale = max(scale, abs(augmented[row][col]));
        }

        for (int col = 0; col < n; ++col) {
            augmented[row][n + col] =
                (row == col) ? complex<double>(1.0, 0.0)
                             : complex<double>(0.0, 0.0);
        }
    }

    const double tolerance = 1e-12 * max(1.0, scale);

    for (int col = 0; col < n; ++col) {
        int pivot = col;

        for (int row = col + 1; row < n; ++row) {
            if (abs(augmented[row][col]) >
                abs(augmented[pivot][col])) {
                pivot = row;
            }
        }

        if (abs(augmented[pivot][col]) <= tolerance) {
            return false;
        }

        if (pivot != col) {
            for (int j = 0; j < 2 * n; ++j) {
                swap(augmented[col][j], augmented[pivot][j]);
            }
        }

        complex<double> pivotValue = augmented[col][col];
        for (int j = 0; j < 2 * n; ++j) {
            augmented[col][j] /= pivotValue;
        }

        for (int row = 0; row < n; ++row) {
            if (row == col) continue;

            complex<double> factor = augmented[row][col];
            for (int j = 0; j < 2 * n; ++j) {
                augmented[row][j] -= factor * augmented[col][j];
            }
        }
    }

    result.setRows(n);
    result.setCols(n);

    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            result.setRealVal(row, col, augmented[row][n + col].real());
            result.setImagVal(row, col, augmented[row][n + col].imag());
        }
    }

    return true;
}

inline bool multiply(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() <= 0 || a.getCols() <= 0 ||
        b.getRows() <= 0 || b.getCols() <= 0 ||
        a.getCols() != b.getRows() ||
        a.getRows() > 100 || a.getCols() > 100 ||
        b.getRows() > 100 || b.getCols() > 100) {
        return false;
    }

    result.setRows(a.getRows());
    result.setCols(b.getCols());

    for (int i = 0; i < a.getRows(); ++i) {
        for (int j = 0; j < b.getCols(); ++j) {
            double real = 0.0;
            double imag = 0.0;

            for (int k = 0; k < a.getCols(); ++k) {
                double ar = a.getRealVal(i, k);
                double ai = a.getImagVal(i, k);
                double br = b.getRealVal(k, j);
                double bi = b.getImagVal(k, j);

                real += ar * br - ai * bi;
                imag += ar * bi + ai * br;
            }

            result.setRealVal(i, j, real);
            result.setImagVal(i, j, imag);
        }
    }

    return true;
}

inline void printMatrix(const Matrix& matrix) {
    for (int i = 0; i < matrix.getRows(); ++i) {
        for (int j = 0; j < matrix.getCols(); ++j) {
            double real = matrix.getRealVal(i, j);
            double imag = matrix.getImagVal(i, j);

            cout << real;
            if (imag >= 0) cout << "+";
            cout << imag << "i ";
        }
        cout << "\n";
    }
}
bool divideMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (b.getRows() != b.getCols() || a.getCols() != b.getRows()) {
        return false;
    }

    Matrix inverseB;
    if (!inverse(b, inverseB)) {
        return false;
    }

    return multiply(a, inverseB, result);
}
