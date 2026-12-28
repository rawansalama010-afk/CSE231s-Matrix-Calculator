// Tests the function inverse with sample input
#include <iostream>
#include <cmath>
#include "functions.h"
using namespace std;

// float results are not exact, so we allow a very small difference
bool isClose(float x, float y) { return fabs(x - y) < 0.0001; }

void check(const char* name, bool ok) {
    cout << name << ": " << (ok ? "PASS" : "FAIL") << endl;
}

int main() {
    // Test 1: Example 5 -> [0.3421 0.1645;-0.2632 0.0658]
    static Matrix a(2, 2), r1(2, 2);
    a.data[0][0].real = 1; a.data[0][1].real = -2.5f;
    a.data[1][0].real = 4; a.data[1][1].real = 5.2f;
    bool ok1 = inverse(a, r1);
    check("Test 1 - Example 5", ok1 &&
        isClose(r1.data[0][0].real, 0.3421f) && isClose(r1.data[0][1].real, 0.1645f) &&
        isClose(r1.data[1][0].real, -0.2632f) && isClose(r1.data[1][1].real, 0.0658f));

    // Test 2: zero pivot, [0 2;1 3] -> [-1.5 1;0.5 0]
    static Matrix b(2, 2), r2(2, 2);
    b.data[0][1].real = 2; b.data[1][0].real = 1; b.data[1][1].real = 3;
    bool ok2 = inverse(b, r2);
    check("Test 2 - row swap", ok2 &&
        isClose(r2.data[0][0].real, -1.5f) && isClose(r2.data[0][1].real, 1) &&
        isClose(r2.data[1][0].real, 0.5f) && isClose(r2.data[1][1].real, 0));

    // Test 3: complex, [i 1;1 i] -> [-0.5i 0.5;0.5 -0.5i]
    static Matrix c(2, 2), r3(2, 2);
    c.data[0][0].imag = 1; c.data[0][1].real = 1;
    c.data[1][0].real = 1; c.data[1][1].imag = 1;
    bool ok3 = inverse(c, r3);
    check("Test 3 - complex", ok3 &&
        isClose(r3.data[0][0].real, 0) && isClose(r3.data[0][0].imag, -0.5f) &&
        isClose(r3.data[0][1].real, 0.5f) && isClose(r3.data[0][1].imag, 0) &&
        isClose(r3.data[1][0].real, 0.5f) && isClose(r3.data[1][0].imag, 0) &&
        isClose(r3.data[1][1].real, 0) && isClose(r3.data[1][1].imag, -0.5f));

    // Test 4: [1 2;2 4] has no inverse
    static Matrix d(2, 2), r4(2, 2);
    d.data[0][0].real = 1; d.data[0][1].real = 2;
    d.data[1][0].real = 2; d.data[1][1].real = 4;
    check("Test 4 - determinant is 0", !inverse(d, r4));

    // Test 5: a 2x3 matrix is not square
    static Matrix e(2, 3), r5(2, 2);
    check("Test 5 - not square", !inverse(e, r5));

    return 0;
}
