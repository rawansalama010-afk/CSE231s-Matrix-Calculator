#include <complex>
#include <utility>
#include "functions.h"
using namespace std;

// Gauss-Jordan: turns [A | I] into [I | inverse of A]
// Returns false if the matrix has no inverse
bool inverse(const Matrix& m, Matrix& result) {
    // 1. The matrix must be square
    if (!m.isSquare()) return false;
    int n = m.rows;

    // 2. Build [A | I]
    // static: the array is too big for the stack in Visual Studio
    static complex<double> aug[MAX_SIZE][2 * MAX_SIZE];
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            aug[r][c] = complex<double>(m.data[r][c].real, m.data[r][c].imag);
            aug[r][n + c] = 0;
        }
        aug[r][n + r] = 1;
    }

    for (int c = 0; c < n; c++) {
        // 3. Find the largest value from the diagonal down
        int pivot = c;
        for (int r = c + 1; r < n; r++)
            if (abs(aug[r][c]) > abs(aug[pivot][c]))
                pivot = r;

        if (abs(aug[pivot][c]) < 0.000001) return false;

        // 4. Swap the two rows
        if (pivot != c)
            for (int k = 0; k < 2 * n; k++)
                swap(aug[pivot][k], aug[c][k]);

        // 5. Make the pivot equal to 1
        complex<double> pivotValue = aug[c][c];
        for (int k = 0; k < 2 * n; k++)
            aug[c][k] /= pivotValue;

        // 6. Make the rest of the column equal to 0
        for (int r = 0; r < n; r++) {
            if (r == c) continue;
            complex<double> factor = aug[r][c];
            for (int k = 0; k < 2 * n; k++)
                aug[r][k] -= factor * aug[c][k];
        }
    }

    // 7. Copy the right side to the result
    result = Matrix(n, n);
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
            result.data[r][c].real = (float)aug[r][n + c].real();
            result.data[r][c].imag = (float)aug[r][n + c].imag();
        }
    return true;
}
