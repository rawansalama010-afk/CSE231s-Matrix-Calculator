// Tests the function determinant with sample input
#include <iostream>
#include <cmath>
#include "functions.h"
using namespace std;

// Makes a 2x2 matrix: [a b;c d]
Matrix make(ComplexNumber a, ComplexNumber b, ComplexNumber c, ComplexNumber d) {
    Matrix m(2, 2);
    m.data[0][0] = a; m.data[0][1] = b;
    m.data[1][0] = c; m.data[1][1] = d;
    return m;
}

// Prints the expected and actual values, then PASS or FAIL
void check(const char* name, const Matrix& m, float expected) {
    ComplexNumber det = determinant(m);
    bool ok = fabs(det.real - expected) < 0.0001 && fabs(det.imag) < 0.0001;
    cout << name << ": expected " << expected << ", actual " << det.real
         << " -> " << (ok ? "PASS" : "FAIL") << endl;
}

int main() {
    // Example 4 from the project file: [1 -2.5;4 5.2]
    check("Example 4", make(1, -2.5f, 4, 5.2f), 15.2f);

    // First pivot is 0, so the rows are swapped: [0 2;1 3]
    check("Row swap", make(0, 2, 1, 3), -2);

    // The second row is 2 * the first row: [1 2;2 4]
    check("Determinant is 0", make(1, 2, 2, 4), 0);

    // Complex values: [1+i 2;3 1-i]
    check("Complex", make(ComplexNumber(1, 1), 2, 3, ComplexNumber(1, -1)), -4);

    // 3x3 matrix: [1 2 3;0 1 4;5 6 0]
    Matrix m(3, 3);
    m.data[0][0] = 1; m.data[0][1] = 2; m.data[0][2] = 3;
    m.data[1][0] = 0; m.data[1][1] = 1; m.data[1][2] = 4;
    m.data[2][0] = 5; m.data[2][1] = 6; m.data[2][2] = 0;
    check("3x3 matrix", m, 1);

    return 0;
}
