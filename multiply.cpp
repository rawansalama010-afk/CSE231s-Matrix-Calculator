

#include <iostream>
#include <cstdlib>
#include "functions.h"

// Prints ERROR and closes the program
static void stopWithError() {
    std::cout << "ERROR" << std::endl;
    std::exit(0);
}

// C = A * B  (columns of A must equal rows of B)
Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a.cols != b.rows) stopWithError();

    Matrix result(a.rows, b.cols);
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < b.cols; j++)
            for (int k = 0; k < a.cols; k++)
                result.data[i][j] = result.data[i][j] + a.data[i][k] * b.data[k][j];
    return result;
}

// M ^ x using fast exponentiation, x must be positive
Matrix power(const Matrix& m, int x) {
    if (m.rows != m.cols || x <= 0) stopWithError();

    Matrix result = m;            // result already holds M^1
    Matrix base = m;
    x--;
    while (x > 0) {
        if (x % 2 == 1) result = multiply(result, base);
        x /= 2;
        if (x > 0) base = multiply(base, base);
    }
    return result;
}

// A / B = A * inverse(B), returns false if it cannot be done
bool divide(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.cols != b.rows) return false;

    Matrix inv;
    if (!inverse(b, inv)) return false;   // not square or no inverse

    result = multiply(a, inv);
    return true;
}