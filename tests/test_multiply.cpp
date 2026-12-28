

#include <iostream>
#include <cmath>
#include "functions.h"
using namespace std;


Matrix make(float a, float b, float c, float d) {
    Matrix m(2, 2);
    m.data[0][0] = a; m.data[0][1] = b;
    m.data[1][0] = c; m.data[1][1] = d;
    return m;
}

void show(const Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            cout << m.data[i][j].real;
            if (m.data[i][j].imag > 0) cout << "+" << m.data[i][j].imag << "i";
            if (m.data[i][j].imag < 0) cout << m.data[i][j].imag << "i";
            if (j < m.cols - 1) cout << " ";
        }
        if (i < m.rows - 1) cout << ";";
    }
    cout << "]" << endl;
}


bool same(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            if (fabs(a.data[i][j].real - b.data[i][j].real) > 0.001f ||
                fabs(a.data[i][j].imag - b.data[i][j].imag) > 0.001f)
                return false;
    return true;
}

void check(const char* title, const Matrix& expected, const Matrix& actual) {
    cout << title << endl;
    cout << "Expected: "; show(expected);
    cout << "Actual:   "; show(actual);
    if (same(expected, actual)) cout << "PASS" << endl << endl;
    else cout << "FAIL" << endl << endl;
}

int main() {
    Matrix a = make(1, 2, 3, 4);
    Matrix b = make(5, 6, 7, 8);
    Matrix e = make(2, -1.5f, 3, 4);     
    Matrix z = make(0, 0, 0, 0);           
    z.data[0][0] = z.data[1][1] = ComplexNumber(0, 1);

    check("Multiply: A * B", make(19, 22, 43, 50), multiply(a, b));
    check("Power: E ^ 2", make(-0.5f, -9, 18, 11.5f), power(e, 2));
    check("Complex power: Z ^ 2", make(-1, 0, 0, -1), power(z, 2));

    Matrix q;
    if (divide(a, b, q)) check("Divide: A / B", make(3, -2, 2, -1), q);
    else cout << "Divide: FAIL" << endl;

    cout << "Wrong sizes (expected ERROR):" << endl;
    multiply(Matrix(3, 3), Matrix(2, 3));
    return 0;
}