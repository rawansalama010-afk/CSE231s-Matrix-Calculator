// Test for the Matrix class: add, subtract, complex values, size error
#include <iostream>
#include <cmath>
#include "Matrix.h"
using namespace std;

void check(const char* name, bool ok) {
    cout << name << ": " << (ok ? "PASS" : "FAIL") << endl;
}

bool same(ComplexNumber x, float re, float im) {
    return fabs(x.real - re) < 0.001 && fabs(x.imag - im) < 0.001;
}

int main() {
    // Example 1 from the project file (first row)
    Matrix a(1, 3), b(1, 3);
    a.data[0][0] = 1;  a.data[0][1] = -2.5f; a.data[0][2] = 3;
    b.data[0][0] = 3;  b.data[0][1] = 4.2f;  b.data[0][2] = 10.2f;

    Matrix s = a.add(b);    // [4 1.7 13.2]
    check("add", same(s.data[0][0], 4, 0) && same(s.data[0][1], 1.7f, 0)
                 && same(s.data[0][2], 13.2f, 0));

    Matrix d = a.subtract(b);    // [-2 -6.7 -7.2]
    check("subtract", same(d.data[0][0], -2, 0) && same(d.data[0][1], -6.7f, 0)
                      && same(d.data[0][2], -7.2f, 0));

    // Complex values: (1+2i) and (3+4i)
    Matrix x(1, 1), y(1, 1);
    x.data[0][0] = ComplexNumber(1, 2);
    y.data[0][0] = ComplexNumber(3, 4);
    check("complex add", same(x.add(y).data[0][0], 4, 6));
    check("complex subtract", same(x.subtract(y).data[0][0], -2, -2));

    // Different sizes must give an error
    bool error = false;
    try { a.add(x); }
    catch (const invalid_argument&) { error = true; }
    check("size error", error);

    return 0;
}
