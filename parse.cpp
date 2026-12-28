#include "functions.h"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

namespace {

void fail() { throw std::invalid_argument("bad input"); }

// Removes spaces, tabs and '\r' from both ends
std::string trim(const std::string& s) {
    const char* ws = " \t\r\n";
    std::size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    return s.substr(start, s.find_last_not_of(ws) - start + 1);
}

bool isDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }

// Reads an unsigned decimal at pos. Returns false if there is no number there
bool readNumber(const std::string& s, std::size_t& pos, float& value) {
    std::size_t start = pos;
    int digits = 0;
    while (pos < s.size() && isDigit(s[pos])) { ++pos; ++digits; }
    if (pos < s.size() && s[pos] == '.') {
        ++pos;
        while (pos < s.size() && isDigit(s[pos])) { ++pos; ++digits; }
    }
    if (digits == 0) {
        if (pos != start) fail();  // a lone '.'
        return false;
    }
    value = std::strtof(s.substr(start, pos - start).c_str(), nullptr);
    if (!std::isfinite(value)) fail();  // too large for float
    return true;
}

float readSign(const std::string& s, std::size_t& pos) {
    if (pos < s.size() && (s[pos] == '+' || s[pos] == '-'))
        return s[pos++] == '-' ? -1.0f : 1.0f;
    return 1.0f;
}

// Accepts: a, bi, i, -i, a+bi, a-bi, a+i, a-i
ComplexNumber parseComplex(const std::string& s) {
    std::size_t pos = 0;
    float sign = readSign(s, pos);
    float first = 1.0f;
    bool hasNumber = readNumber(s, pos, first);

    if (pos < s.size() && s[pos] == 'i') {  // pure imaginary
        if (pos + 1 != s.size()) fail();
        return ComplexNumber(0.0f, sign * first);
    }
    if (!hasNumber) fail();

    float real = sign * first;
    if (pos == s.size()) return ComplexNumber(real, 0.0f);

    if (s[pos] != '+' && s[pos] != '-') fail();
    float imagSign = readSign(s, pos);
    float imag = 1.0f;
    readNumber(s, pos, imag);
    if (pos + 1 != s.size() || s[pos] != 'i') fail();
    return ComplexNumber(real, imagSign * imag);
}

}  // namespace

bool parseMatrix(const std::string& text, Matrix& m) {
    try {
        std::string s = trim(text);
        if (s.size() < 2 || s.front() != '[' || s.back() != ']') return false;
        std::string body = s.substr(1, s.size() - 2);

        std::vector<std::vector<ComplexNumber> > rows;
        std::size_t start = 0;
        while (true) {
            std::size_t end = body.find(';', start);
            std::istringstream line(body.substr(start, end - start));
            std::vector<ComplexNumber> row;
            std::string token;
            while (line >> token) {
                row.push_back(parseComplex(token));
                if (row.size() > MAX_SIZE) return false;
            }
            if (row.empty()) return false;  // [], [1;] or [;1]
            if (!rows.empty() && row.size() != rows[0].size()) return false;
            rows.push_back(row);
            if (rows.size() > MAX_SIZE) return false;
            if (end == std::string::npos) break;
            start = end + 1;
        }

        m = Matrix(static_cast<int>(rows.size()), static_cast<int>(rows[0].size()));
        m.data = rows;
        return true;
    } catch (const std::invalid_argument&) {
        return false;  // bad number
    }
}
