#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

// ===== Code copied from your program (only what det needs) =====
class Matrix {
private:
    int rows;
    int cols;
    double Realval[100][100]={};
    double Imagval[100][100]={};
public:
    Matrix() : rows(0), cols(0) {}   // 0x0 means "error"
    Matrix(int r, int c) : rows(r), cols(c){}
    void setRealVal(int r, int c, double val) { Realval[r][c] = val; }
    void setImagVal(int r, int c, double val) { Imagval[r][c] = val; }
    double getRealVal(int r, int c) const { return Realval[r][c]; }
    double getImagVal(int r, int c) const { return Imagval[r][c]; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
};

double magnitude(double real, double imag) {
    return real * real + imag * imag;
}

double invrealval,invimagval;

double invval(double real, double imag) {
    double mag = magnitude(real, imag);
    if (mag < 1e-24) {
        return 0;
    }
    else {
        invrealval = real / mag;
        invimagval = -imag / mag;
        return 1;
    }
}

double realnummult(int row, int colomn, const Matrix& matrix){
    return invrealval*matrix.getRealVal(row,colomn)-invimagval*matrix.getImagVal(row,colomn);
}
double imagnummult(int row, int colomn, const Matrix& matrix){
    return invrealval*matrix.getImagVal(row,colomn)+invimagval*matrix.getRealVal(row,colomn);
}

void swapRows(Matrix& m, int a, int b) {
    for (int c = 0; c < m.getCols(); c++) {
        double tempR = m.getRealVal(a, c);
        double tempI = m.getImagVal(a, c);
        m.setRealVal(a, c, m.getRealVal(b, c));
        m.setImagVal(a, c, m.getImagVal(b, c));
        m.setRealVal(b, c, tempR);
        m.setImagVal(b, c, tempI);
    }
}

void subtractRow(Matrix& m, int target, int source, double fr, double fi) {
    for (int c = 0; c < m.getCols(); c++) {
        double sr = m.getRealVal(source, c);
        double si = m.getImagVal(source, c);
        m.setRealVal(target, c, m.getRealVal(target, c) - (fr * sr - fi * si));
        m.setImagVal(target, c, m.getImagVal(target, c) - (fr * si + fi * sr));
    }
}

void cleanUp(Matrix& m) {
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            double r = m.getRealVal(i, j);
            double im = m.getImagVal(i, j);
            if (r > -1e-12 && r < 1e-12) { m.setRealVal(i, j, 0); }
            if (im > -1e-12 && im < 1e-12) { m.setImagVal(i, j, 0); }
        }
    }
}

int findPivot(const Matrix& m, int col) {
    int index = col;
    for (int row = col + 1; row < m.getRows(); row++) {
        if (magnitude(m.getRealVal(row, col), m.getImagVal(row, col)) >
            magnitude(m.getRealVal(index, col), m.getImagVal(index, col))) {
            index = row;
        }
    }
    return index;
}

Matrix det(Matrix m) {
    if (m.getRows() != m.getCols() || m.getRows() == 0) {
        return Matrix(); // Error
    }
    double detR = 1, detI = 0;
    for (int i = 0; i < m.getRows(); i++) {
        int index = findPivot(m, i);
        if (!invval(m.getRealVal(index, i), m.getImagVal(index, i))) {
            return Matrix(1, 1); //det is 0
        }
        if (index != i) {
            swapRows(m, i, index);
            detR = -detR; // a swap flips the sign
            detI = -detI;
        }
        for (int y = i + 1; y < m.getRows(); y++) {
            subtractRow(m, y, i, realnummult(y, i, m), imagnummult(y, i, m));
        }
        double oldR = detR;
        detR = oldR * m.getRealVal(i, i) - detI * m.getImagVal(i, i);
        detI = oldR * m.getImagVal(i, i) + detI * m.getRealVal(i, i);
    }
    Matrix detM(1, 1);
    detM.setRealVal(0, 0, detR);
    detM.setImagVal(0, 0, detI);
    cleanUp(detM);
    return detM;
}

// ===== Test code =====
string toText(double re, double im) {
    auto num = [](double x) {
        x = round(x * 10000) / 10000;
        if (x == 0) x = 0;              // avoid printing -0
        string s = to_string(x);
        s.erase(s.find_last_not_of('0') + 1);
        if (s.back() == '.') s.pop_back();
        return s;
    };
    string r = num(re), i = num(im);
    if (i == "0") return r;
    if (r == "0") return i + "i";
    return r + (i[0] == '-' ? "" : "+") + i + "i";
}

int passed = 0, total = 0;

// re and im are written row by row. An empty im means all zeros.
void runTest(string name, int rows, int cols, vector<double> re, vector<double> im,
             double expRe, double expIm, bool expError = false) {
    Matrix m(rows, cols);
    cout << "Test " << ++total << ": " << name << "\n";
    for (int r = 0; r < rows; r++) {
        cout << "   [ ";
        for (int c = 0; c < cols; c++) {
            int k = r * cols + c;
            double a = re[k];
            double b = im.empty() ? 0 : im[k];
            m.setRealVal(r, c, a);
            m.setImagVal(r, c, b);
            cout << toText(a, b) << " ";
        }
        cout << "]\n";
    }

    Matrix result = det(m);
    bool error = result.getRows() == 0;
    string value = error ? "Error" : toText(result.getRealVal(0,0), result.getImagVal(0,0));
    string expected = expError ? "Error" : toText(expRe, expIm);

    bool ok = (error == expError);
    if (ok && !error) {
        ok = fabs(result.getRealVal(0,0) - expRe) < 1e-6 &&
             fabs(result.getImagVal(0,0) - expIm) < 1e-6;
    }
    if (ok) passed++;

    cout << "   Value:    " << value << "\n";
    cout << "   Expected: " << expected << "\n";
    cout << "   " << (ok ? "PASS" : "FAIL") << "\n\n";
}

int main() {
    runTest("1x1", 1, 1, {5}, {}, 5, 0);
    runTest("basic 2x2", 2, 2, {1,2, 3,4}, {}, -2, 0);
    runTest("row swap", 2, 2, {0,1, 1,0}, {}, -1, 0);
    runTest("singular", 2, 2, {1,2, 2,4}, {}, 0, 0);
    runTest("singular with rounding", 3, 3, {1,2,3, 4,5,6, 7,8,9}, {}, 0, 0);
    runTest("3x3", 3, 3, {1,2,3, 4,5,6, 7,8,10}, {}, -3, 0);
    runTest("swap with zeros", 3, 3, {0,0,1, 0,1,0, 1,0,0}, {}, -1, 0);
    runTest("4x4 diagonal", 4, 4, {2,0,0,0, 0,3,0,0, 0,0,4,0, 0,0,0,5}, {}, 120, 0);
    runTest("pure imaginary", 2, 2, {0,0, 0,0}, {1,0, 0,1}, -1, 0);
    runTest("imaginary parts cancel", 2, 2, {1,0, 0,1}, {0,1, 1,0}, 2, 0);
    runTest("mixed complex", 2, 2, {1,2, 3,4}, {1,0, 0,-1}, -1, 3);
    runTest("imaginary result", 2, 2, {1,1, 1,1}, {1,-1, -1,1}, 0, 4);
    runTest("not square", 2, 3, {1,2,3, 4,5,6}, {}, 0, 0, true);

    cout << "Passed " << passed << " of " << total << "\n";
    return 0;
}