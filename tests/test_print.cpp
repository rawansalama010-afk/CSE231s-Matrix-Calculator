#include <iostream>
#include <sstream>
#include <string>
#include "functions.h"

using namespace std;

// Function declarations
void printNumber(const ComplexNumber& z);
void printMatrix(const Matrix& m);
bool isSquare(const Matrix& m);
bool sameSize(const Matrix& a, const Matrix& b);
Matrix transpose(const Matrix& m);

// Test printing output
void testOutput(const Matrix& m, const string& expected)
{
    ostringstream captured;
    streambuf* original = cout.rdbuf(captured.rdbuf());

    try
    {
        printMatrix(m);
    }
    catch (...)
    {
        cout.rdbuf(original);
        cout << "FAIL - Unexpected exception" << endl;
        return;
    }

    cout.rdbuf(original);

    string actual = captured.str();

    cout << "Expected: " << expected << endl;
    cout << "Actual:   " << actual << endl;

    cout << (actual == expected ? "PASS" : "FAIL")
        << endl;
}

int main()
{
    // TEST 1: printMatrix
    cout << "===== TEST 1: printMatrix =====" << endl;

    static Matrix m1(2, 2);

    m1.data[0][0] = ComplexNumber(1, 0);
    m1.data[0][1] = ComplexNumber(-2.5f, 0);
    m1.data[1][0] = ComplexNumber(4, 0);
    m1.data[1][1] = ComplexNumber(5.2f, 0);

    testOutput(m1, "[1 -2.5;4 5.2]");


    // TEST 2: isSquare
    cout << "\n===== TEST 2: isSquare =====" << endl;

    cout << "Test 2.1 - 2x2 matrix: ";
    cout << (isSquare(m1) ? "PASS" : "FAIL")
        << endl;

    static Matrix m2(2, 3);

    cout << "Test 2.2 - 2x3 matrix: ";
    cout << (!isSquare(m2) ? "PASS" : "FAIL")
        << endl;


    // TEST 3: transpose
    cout << "\n===== TEST 3: transpose =====" << endl;

    static Matrix t = transpose(m1);

    testOutput(t, "[1 4;-2.5 5.2]");

    cout << "Transpose size: "
        << t.rows << " x " << t.cols << endl;

    cout << "Test 3.1 - Correct dimensions: ";

    cout << (t.rows == 2 && t.cols == 2
        ? "PASS" : "FAIL") << endl;

    cout << "Test 3.2 - Correct elements: ";

    cout << (t.data[0][0].real == 1 &&
        t.data[0][1].real == 4 &&
        t.data[1][0].real == -2.5f &&
        t.data[1][1].real == 5.2f
        ? "PASS" : "FAIL") << endl;


    // TEST 4: sameSize
    cout << "\n===== TEST 4: sameSize =====" << endl;

    static Matrix m3(2, 2);

    cout << "Test 4.1 - Same dimensions: ";

    cout << (sameSize(m1, m3) ? "PASS" : "FAIL")
        << endl;

    cout << "Test 4.2 - Different dimensions: ";

    cout << (!sameSize(m1, m2) ? "PASS" : "FAIL")
        << endl;


    // TEST 5: Complex Numbers
    cout << "\n===== TEST 5: Complex Numbers ====="
        << endl;

    static Matrix m4(2, 2);

    m4.data[0][0] = ComplexNumber(2, 3);
    m4.data[0][1] = ComplexNumber(4, -2);
    m4.data[1][0] = ComplexNumber(5, 0);
    m4.data[1][1] = ComplexNumber(-1, 4);

    testOutput(m4, "[2+3i 4-2i;5 -1+4i]");


    cout << "\n===== ALL TESTS FINISHED ====="
        << endl;

    return 0;
}