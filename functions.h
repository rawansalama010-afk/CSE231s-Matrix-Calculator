#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <string>
#include "Matrix.h"


bool parseMatrix(const std::string& text, Matrix& m);

void printMatrix(const Matrix& m);
void printNumber(const ComplexNumber& z);
bool isSquare(const Matrix& m);
bool sameSize(const Matrix& a, const Matrix& b);
Matrix transpose(const Matrix& m);

Matrix multiply(const Matrix& a, const Matrix& b);
Matrix power(const Matrix& m, int x);
bool divide(const Matrix& a, const Matrix& b, Matrix& result);

ComplexNumber determinant(const Matrix& m);

bool inverse(const Matrix& m, Matrix& result);
#endif