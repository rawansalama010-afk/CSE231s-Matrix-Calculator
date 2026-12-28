# Matrix Calculator

CSE231s Computer Programming, Project 1 (Fall 2026)

A C++ program that reads a matrix and an operation, then prints the result. It supports real and complex numbers, and matrices up to 100 x 100.

## Operations

| Operator | Operation | Second input |
|---|---|---|
| `+` | Addition | Matrix |
| `-` | Subtraction | Matrix |
| `*` | Multiplication | Matrix |
| `/` | Division (A x inverse of B) | Matrix |
| `^` | Power | Positive integer |
| `T` | Transpose | None |
| `D` | Determinant | None |
| `I` | Inverse | None |

Any invalid input or operation prints `ERROR`.

## Build and run

```
g++ *.cpp -o matrix
.\matrix
```

On Linux or macOS, run `./matrix` instead.

## Input format

A matrix is written between `[` and `]`. Spaces separate the values and `;` separates the rows. Complex values are written like `2+3i`.

The program prints no prompts. Enter the matrix, then the operator, then the second input if the operation needs one.

Example 1: inverse

```
[1 -2.5;4 5.2]
I
[0.3421 0.1645;-0.2632 0.0658]
```

Example 2: addition

```
[1 2;3 4]
+
[5 6;7 8]
[6 8;10 12]
```

## Files

| File | Content |
|---|---|
| `Matrix.h` | `Matrix` class and `ComplexNumber` struct, with add and subtract |
| `functions.h` | Function declarations |
| `main.cpp` | Reads the input and calls the operations |
| `parse.cpp` | Converts the input text to a matrix |
| `print.cpp` | Printing, transpose and size checks |
| `multiply.cpp` | Multiplication, power and division |
| `determinant.cpp` | Determinant |
| `inverse.cpp` | Inverse, using Gauss-Jordan elimination |
| `tests/` | One test main for each part |

## Run the tests

Each test is a separate program. Run these commands from the main folder:

```
g++ -I. tests/test_matrix.cpp -o t1
g++ tests/test_parse.cpp -o t2
g++ -I. print.cpp tests/test_print.cpp -o t3
g++ -I. multiply.cpp inverse.cpp tests/test_multiply.cpp -o t4
g++ -I. determinant.cpp tests/test_det.cpp -o t5
g++ -I. inverse.cpp tests/test_inverse.cpp -o t6
```

Then run any of them, for example `.\t6`.
