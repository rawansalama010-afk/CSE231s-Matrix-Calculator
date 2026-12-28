#include <cmath>
#include <complex>
#include <utility>
#include <vector>
#include "functions.h"
using namespace std;

ComplexNumber determinant(const Matrix& m) {
    int n = m.rows;
    complex<double> det = 1.0;

    // Copy to double: float gives rounding errors in the result
    vector<vector<complex<double> > > a(n, vector<complex<double> >(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            a[i][j] = complex<double>(m.data[i][j].real, m.data[i][j].imag);

    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int j = i + 1; j < n; j++) {
            if (abs(a[j][i]) > abs(a[pivot][i])) {
                pivot = j;
            }
        }
        if (pivot != i) {
            swap(a[i], a[pivot]);
            det = -det;
        }
        if (abs(a[i][i]) == 0) {
            return ComplexNumber(0, 0);
        }
        det = det * a[i][i];
        for (int j = i + 1; j < n; j++) {
            complex<double> factor = a[j][i] / a[i][i];
            for (int k = i + 1; k < n; k++) {
                a[j][k] = a[j][k] - factor * a[i][k];
            }
        }
    }
    return ComplexNumber((float)det.real(), (float)det.imag());
}
