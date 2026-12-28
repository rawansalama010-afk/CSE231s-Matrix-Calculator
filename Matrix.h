#ifndef MATRIX_H
#define MATRIX_H
#include <vector>
#include <string>
#include <stdexcept>
#include <cmath>

const int MAX_SIZE = 100;

struct ComplexNumber {
    float real, imag;

    ComplexNumber(float r = 0, float i = 0) : real(r), imag(i) {}

    ComplexNumber operator+(const ComplexNumber& o) const {
        return ComplexNumber(real + o.real, imag + o.imag);
    }
    ComplexNumber operator-(const ComplexNumber& o) const {
        return ComplexNumber(real - o.real, imag - o.imag);
    }
    ComplexNumber operator*(const ComplexNumber& o) const {
        return ComplexNumber(real * o.real - imag * o.imag,
                             real * o.imag + imag * o.real);
    }
    ComplexNumber operator/(const ComplexNumber& o) const {
        float k = o.real * o.real + o.imag * o.imag;
        if (k == 0)
            throw std::invalid_argument("Division by zero");
        return ComplexNumber((real * o.real + imag * o.imag) / k,
                             (imag * o.real - real * o.imag) / k);
    }
    float magnitude() const {
        return std::sqrt(real * real + imag * imag);
    }
};

class Matrix {
public:
    int rows, cols;
    std::vector<std::vector<ComplexNumber> > data;

    Matrix(int r = 0, int c = 0)
        : rows(checkSize(r)), cols(checkSize(c)),
          data(rows, std::vector<ComplexNumber>(cols)) {}

    bool isSquare() const { return rows == cols; }
    bool sameSize(const Matrix& other) const {
        return rows == other.rows && cols == other.cols;
    }

    Matrix add(const Matrix& other) const {
        if (!sameSize(other))
            throw std::invalid_argument("Matrices must have the same size");
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    Matrix subtract(const Matrix& other) const {
        if (!sameSize(other))
            throw std::invalid_argument("Matrices must have the same size");
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] - other.data[i][j];
        return result;
    }

private:
    static int checkSize(int n) {
        if (n < 0 || n > MAX_SIZE)
            throw std::invalid_argument("Invalid matrix size");
        return n;
    }
};

#endif