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
        Matrix() : rows(1), cols(1) {}
        Matrix(int r, int c) : rows(r), cols(c) {}
        void setRows(int r) { rows = r; }
        void setCols(int c) { cols = c; }
        void setRealVal(int r, int c, double val) { Realval[r][c] = val; }
        void setImagVal(int r, int c, double val) { Imagval[r][c] = val; }
        double getRealVal(int r, int c) { return Realval[r][c]; }
        double getImagVal(int r, int c) { return Imagval[r][c]; }
        int getRows() { return rows; }
        int getCols() { return cols; }
};

void printMatrix(Matrix matrix) {
    for (int i=0 ; i<matrix.getRows(); i++){
        for (int j=0; j<matrix.getCols(); j++){
            if (matrix.getRealVal(i,j) == 0 && matrix.getImagVal(i,j) == 0) {
                cout << "0 ";
            }
            else if (matrix.getRealVal(i,j) == 0) {
                cout << matrix.getImagVal(i,j) << "i" << " ";
            }
            else if (matrix.getImagVal(i,j) == 0) {
                cout << matrix.getRealVal(i,j) << " ";
            }
            else if(matrix.getImagVal(i,j) < 0) {
                cout << matrix.getRealVal(i,j) << "-" << -matrix.getImagVal(i,j) << "i" << " ";
            }
            else if(matrix.getImagVal(i,j) > 0 && matrix.getRealVal(i,j) != 0) {
                cout << matrix.getRealVal(i,j) << "+" << matrix.getImagVal(i,j) << "i" << " ";
            }
            else {
                cout << matrix.getImagVal(i,j) << "i" << " ";
            }
        }
        cout << "\n";
    }
    
}



Matrix parser(string input) {
    Matrix matrix;
    int colNum = 1;
    int prevColNum = 0;
    int rowNum = 1;
    int realpos = 0;
    int imgpos = 0;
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
            cout << "Error" <<  endl;
            return Matrix();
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

Matrix sum(Matrix _1, Matrix _2) {
    if (_1.getRows() != _2.getRows() || _1.getCols() != _2.getCols()) {
        cout << "Error" << endl;
        return Matrix();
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
Matrix sub(Matrix _1, Matrix _2) {
    if (_1.getRows() != _2.getRows() || _1.getCols() != _2.getCols()) {
        cout << "Error" << endl;
        return Matrix();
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


string operation="IDLE";

int main() {
    string input;
//input1    
    getline(cin, input);
    Matrix _1 = parser(input);
    Matrix _2;

    cin >> input;   
    operation = input;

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
    //else if (operation == "*"){printMatrix(mul(_1, _2));}
    //else if (operation == "/"){printMatrix(div(_1, _2));}
    //else if (operation == "^"){printMatrix(pow(_1, int (stod(input))));}
    //else if (operation == "T"){printMatrix(trans(_1));}
    //else if (operation == "I"){printMatrix(inv(_1));}
    //else if (operation == "D"){printMatrix(det(_1));}
    else {cout << "Error" << endl;}
    return 0;
}
