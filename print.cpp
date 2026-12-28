#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cmath>
#include "functions.h"
using namespace std;

string formatNumber(float value)
{
    if (fabs(value) < 0.00005f)
        value = 0;

    ostringstream out;
    out << fixed << setprecision(4) << value;

    string result = out.str();

    while (result.find('.') != string::npos && result.back() == '0')
        result.pop_back();

    if (!result.empty() && result.back() == '.')
        result.pop_back();

    return result;
}

// Overflowed results (inf / nan) are errors: main catches this and prints ERROR
static void checkFinite(const ComplexNumber& z)
{
    if (!std::isfinite(z.real) || !std::isfinite(z.imag))
        throw std::overflow_error("result too large");
}

// Print a complex number
void printNumber(const ComplexNumber& z)
{
    checkFinite(z);

    cout << formatNumber(z.real);

    if (fabs(z.imag) >= 0.00005f)
    {
        if (z.imag > 0)
            cout << "+";
        cout << formatNumber(z.imag) << "i";
    }
}

// Print a matrix
void printMatrix(const Matrix& m)
{
    // Check everything first, so nothing is printed before ERROR
    for (int i = 0; i < m.rows; i++)
        for (int j = 0; j < m.cols; j++)
            checkFinite(m.data[i][j]);

    cout << "[";

    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.cols; j++)
        {
            printNumber(m.data[i][j]);

            if (j < m.cols - 1)
                cout << " ";
        }

        if (i < m.rows - 1)
            cout << ";";
    }

    cout << "]";
}

// Transpose a matrix
Matrix transpose(const Matrix& m)
{
    Matrix result(m.cols, m.rows);

    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.cols; j++)
        {
            result.data[j][i] = m.data[i][j];
        }
    }

    return result;
}

// Check if matrix is square
bool isSquare(const Matrix& m)
{
    return m.rows == m.cols;
}

// Check if two matrices have the same size
bool sameSize(const Matrix& a, const Matrix& b)
{
    return a.rows == b.rows && a.cols == b.cols;
}