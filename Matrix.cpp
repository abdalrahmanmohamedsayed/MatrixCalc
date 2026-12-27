#include <iostream>
#include <string>
using namespace std;

class Matrix {//Matrix class definition
private:
    int rows;
    int cols;
    double Realval[100][100]={};
    double Imagval[100][100]={};
public:
    Matrix() : rows(0), cols(0) {}   // 0x0 means "error"
    Matrix(int r, int c) : rows(r), cols(c){}
    void setRows(int r) { rows = r; }
    void setCols(int c) { cols = c; }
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
if (mag < 1e-24) {   //this means |z| < 1e-12
    return 0; // Handle division by zero
}
else {
    invrealval = real / mag;
    invimagval = -imag / mag;
    return 1; // success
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

void scaleRow(Matrix& m, int row) {
    for (int c = 0; c < m.getCols(); c++) {
        double newR = realnummult(row, c, m);   
        double newI = imagnummult(row, c, m);
        m.setRealVal(row, c, newR);
        m.setImagVal(row, c, newI);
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

// Gauss-Jordan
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

Matrix inv(Matrix matrix) {
    if (matrix.getRows() != matrix.getCols() || matrix.getRows() == 0) {
        return Matrix(); // Error
    }
    int n = matrix.getRows();
    Matrix result(n, n);
    for (int i = 0; i < n; i++) {
        result.setRealVal(i, i, 1);   // identity
    }

    for (int colomn = 0; colomn < n; colomn++) {
        int index = findPivot(matrix, colomn);
        if (!invval(matrix.getRealVal(index, colomn), matrix.getImagVal(index, colomn))) {
            return Matrix();
        }
        swapRows(matrix, colomn, index);
        swapRows(result, colomn, index);

        scaleRow(matrix, colomn);
        scaleRow(result, colomn);

        for (int row = 0; row < n; row++) {
            if (row != colomn) {
                double fr = matrix.getRealVal(row, colomn);
                double fi = matrix.getImagVal(row, colomn);
                subtractRow(matrix, row, colomn, fr, fi);
                subtractRow(result, row, colomn, fr, fi);
            }
        }
    }

    cleanUp(result);
    return result;
}

double round4(double x) {
    if (x > 1e11 || x < -1e11) { return x; } 
    double shifted = x * 10000;
    shifted += (shifted < 0) ? -0.5 : 0.5;
    return (long long)shifted / 10000.0;
}

void printMatrix(const Matrix& matrix) {
cout.precision(15);
if(matrix.getRows() == 0){cout << "Error" << endl;}
else{
for (int i=0 ; i<matrix.getRows(); i++){
    for (int j=0; j<matrix.getCols(); j++){
        double re = round4(matrix.getRealVal(i,j));
        double im = round4(matrix.getImagVal(i,j));
        if (re == 0 && im == 0) {
            cout << "0 ";
        }
        else if (re == 0) {
            cout << im << "i ";
        }
        else if (im == 0) {
            cout << re << " ";
        }
        else if (im < 0) {
            cout << re << "-" << -im << "i ";
        }
        else {
            cout << re << "+" << im << "i ";
        }
    }
    cout << "\n";
}
}
}


Matrix parser(string input) {
Matrix matrix;
int colNum = 1;
int prevColNum = 0;
int rowNum = 1;
for (int i = 0; i < input.length(); i++) {
    if (input[i] == ' ' && i > 0 && input[i-1] != ' ' && input[i-1] != '[' && input[i-1] != '+' && input[i-1] != '-' && input[i-1] != ';' && i < input.length() - 1 && input[i+1] != ']' && input[i+1] != ';' && input[i+1] != '+') {//calculate the number of columns
        colNum++;
    }
    else if (input[i] == ';' && (prevColNum == 0 || prevColNum == colNum)) {//calculate the number of rows
        prevColNum = colNum;
        matrix.setCols(colNum);
        colNum = 1; 
        rowNum++;
    }
    else if (input[i] == ']' && (prevColNum == 0 || prevColNum == colNum)) {
        matrix.setRows(rowNum);
        matrix.setCols(colNum);
        break;
    }
    else if ((input[i] == ';'|| input[i] == ']') && prevColNum != colNum) {
        return Matrix();//Error
    }
    if (input[i] == ' ' ||input[i] == '[' ||input[i] == ';' ||input[i] == '+' ||input[i] == '-' ) {
        for (int j=i+1;j<input.length();j++){
            if ((input[j]== '+' || input[j]== '-' || input[j]== ' ' || input[j]==';' || input[j]==']') && input [j-1] != ' '  && input [j-1] != ';'  && input [j-1] != '['){
                if(input[i]=='-'){matrix.setRealVal(rowNum-1, colNum-1, stod(input.substr(i,j-i)));}
                else{matrix.setRealVal(rowNum-1, colNum-1, stod(input.substr(i+1,j-i-1)));}
            i=j-1;
            break;
            }
            else if (input[j] == 'i') {
                if(input[j-1] != ' ' && input[j-1] != ';' && input[j-1] != '[' && input[j-1] != '+' && input[j-1] != '-'){
                    
                    if(input[i]=='-'){matrix.setImagVal(rowNum-1, colNum-1, stod(input.substr(i,j-i)));}
                    else{matrix.setImagVal(rowNum-1, colNum-1, stod(input.substr(i+1,j-i-1)));}
                }
                else{
                    if (input[j-1] == '-') {
                        matrix.setImagVal(rowNum-1, colNum-1, -1);
                    } 
                    else{
                        matrix.setImagVal(rowNum-1, colNum-1, 1);
                    }
                }
                i=j;
                break;
            }
        }
    }
}
return matrix;
}


Matrix sum(const Matrix& _1, const Matrix& _2) {
if (_1.getRows() != _2.getRows() || _1.getCols() != _2.getCols()) {
    return Matrix();//Error
}
Matrix ans(_1.getRows(), _1.getCols());
for (int i = 0; i < _1.getRows(); i++) {
    for (int j = 0; j < _1.getCols(); j++) {
        ans.setRealVal(i, j, _1.getRealVal(i, j) + _2.getRealVal(i, j));
        ans.setImagVal(i, j, _1.getImagVal(i, j) + _2.getImagVal(i, j));
    }
}
return ans;
}
Matrix sub(const Matrix& _1, const Matrix& _2) {
if (_1.getRows() != _2.getRows() || _1.getCols() != _2.getCols()) {
    return Matrix();//Error
}
Matrix ans(_1.getRows(), _1.getCols());
for (int i = 0; i < _1.getRows(); i++) {
    for (int j = 0; j < _1.getCols(); j++) {
        ans.setRealVal(i, j, _1.getRealVal(i, j) - _2.getRealVal(i, j));
        ans.setImagVal(i, j, _1.getImagVal(i, j) - _2.getImagVal(i, j));
    }
}
return ans;
}

Matrix trans(Matrix m) {
Matrix ans(m.getCols(), m.getRows());
for (int i = 0; i < m.getRows(); i++) {
    for (int j = 0; j < m.getCols(); j++) {
        ans.setRealVal(j, i, m.getRealVal(i, j));
        ans.setImagVal(j, i, m.getImagVal(i, j));
    }
}
return ans;
}

Matrix multiply(const Matrix& a, const Matrix& b) {
if (a.getCols() != b.getRows() || a.getRows() == 0) {
    return Matrix();
}
Matrix result(a.getRows(), b.getCols());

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
cleanUp(result);
return result;
}

Matrix div(const Matrix& a, const Matrix& b) {
return multiply(a, inv(b));
}

Matrix power(const Matrix& a, int n) {
if (a.getRows() != a.getCols()) {
    return Matrix();
}
if (n < 0) {
    return inv(power(a, -n));
}
Matrix result(a.getRows(), a.getCols());
for (int i = 0; i < a.getRows(); i++)
    result.setRealVal(i, i, 1);   // identity
for (int i = 0; i < n; i++) {
    result = multiply(result, a);
}
return result;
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

string operation;
int main() {
string input;
//input1
getline(cin, input);
Matrix _1 = parser(input);
Matrix _2;

cin >> operation;

//input2
if (operation == "+" || operation == "-" || operation == "*" || operation == "/"){
    getline(cin >> ws, input);
    _2 = parser(input);
}
else if (operation == "^"){
    cin >> input;
}

//operation
if (operation == "+"){printMatrix(sum(_1, _2));}
else if (operation == "-"){printMatrix(sub(_1, _2));}
else if (operation == "*"){printMatrix(multiply(_1, _2));}
else if (operation == "/"){printMatrix(div(_1, _2));}
else if (operation == "^"){printMatrix(power(_1, int(stod(input))));}
else if (operation == "T"){printMatrix(trans(_1));}
else if (operation == "I"){printMatrix(inv(_1));}
else if (operation == "D"){printMatrix(det(_1));}
else {cout << "Error" << endl;}
return 0;
}
