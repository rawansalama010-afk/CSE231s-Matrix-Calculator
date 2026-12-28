#include <iostream>
#include <stdexcept>
#include <string>
#include "../parse.cpp"

int failed = 0;

void check(bool ok, const std::string& name) {
    if (!ok) { std::cout << "FAIL: " << name << '\n'; ++failed; }
}

bool rejects(const std::string& s) {
    Matrix m;
    return !parseMatrix(s, m);
}

bool same(const ComplexNumber& z, float re, float im) {
    return z.real == re && z.imag == im;
}

std::string repeated(const std::string& item, const std::string& sep, int n) {
    std::string out = item;
    for (int k = 1; k < n; ++k) out += sep + item;
    return "[" + out + "]";
}

int main() {
    Matrix a, c;
    check(parseMatrix("[10 2.13 3;-5 0 4;16.5 1 8]", a), "valid");
    check(a.rows == 3 && a.cols == 3, "size");
    check(same(a.data[1][0], -5, 0), "negative");
    check(same(a.data[2][0], 16.5f, 0), "decimal");

    check(parseMatrix("  [3+2i -i 4i 1-i -2.5-3i]\r", c), "complex");
    check(same(c.data[0][0], 3, 2), "a+bi");
    check(same(c.data[0][1], 0, -1), "-i");
    check(same(c.data[0][2], 0, 4), "bi");
    check(same(c.data[0][3], 1, -1), "a-i");
    check(same(c.data[0][4], -2.5f, -3), "-a-bi");

    const char* bad[] = {"", "[]", "1 2", "[1 2", "1 2]", "[1 2;3]", "[1;]", "[;1]",
        "[1;;2]", "[a]", "[1,2]", "[1.2.3]", "[.]", "[--1]", "[+]", "[2i3]", "[3+2]",
        "[3+]", "[ii]", "[inf]", "[nan]", "[0x10]", "[1e5]", "[[1]]", "[1] 2"};
    for (const char* s : bad) check(rejects(s), s);

    check(!rejects(repeated("1", " ", 100)), "100 columns");
    check(rejects(repeated("1", " ", 101)), "101 columns");
    check(!rejects(repeated("1", ";", 100)), "100 rows");
    check(rejects(repeated("1", ";", 101)), "101 rows");


    std::cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << '\n';
    return failed != 0;
}
