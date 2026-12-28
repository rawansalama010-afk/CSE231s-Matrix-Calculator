#include <iostream>
#include <string>
#include <cstdlib>
#include "functions.h"
using namespace std;

bool readLine(string& s) {
    if (!getline(cin, s)) return false;
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return false;
    size_t last = s.find_last_not_of(" \t\r");
    s = s.substr(first, last - first + 1);
    return true;
}

bool readMatrix(Matrix& m) {
    string line;
    return readLine(line) && parseMatrix(line, m);
}

int error() {
    cout << "ERROR" << endl;
    return 0;
}

int main() {
    try {
        Matrix a, b, result;
        string op;

        if (!readMatrix(a) || !readLine(op)) return error();

        if (op == "+" || op == "-") {
            if (!readMatrix(b) || !sameSize(a, b)) return error();
            printMatrix(op == "+" ? a.add(b) : a.subtract(b));
        }
        else if (op == "*") {
            if (!readMatrix(b) || a.cols != b.rows) return error();
            printMatrix(multiply(a, b));
        }
        else if (op == "/") {
            if (!readMatrix(b) || !isSquare(b) || a.cols != b.rows ||
                !divide(a, b, result)) return error();
            printMatrix(result);
        }
        else if (op == "^") {
            string text;
            if (!readLine(text) || !isSquare(a) || text.size() > 9 ||
                text.find_first_not_of("0123456789") != string::npos) return error();
            int x = atoi(text.c_str());
            if (x < 1) return error();
            printMatrix(power(a, x));
        }
        else if (op == "T") {
            printMatrix(transpose(a));
        }
        else if (op == "D") {
            if (!isSquare(a)) return error();
            printNumber(determinant(a));
        }
        else if (op == "I") {
            if (!isSquare(a) || !inverse(a, result)) return error();
            printMatrix(result);
        }
        else {
            return error();
        }
        return 0;
    }
    catch (const std::exception&) {
        return error();
    }
}
