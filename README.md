# Polynomial Constant Term Calculator (C++)

Calculates the constant term of a polynomial from roots or arbitrary points given in various numeric bases.

## Features

- Parses roots/points with bases like binary, decimal, base-4, hex, etc.
- Uses Lagrange interpolation to find polynomial values.
- Computes constant term efficiently by two methods:
  - Lagrange interpolation (general).
  - Direct product of roots (optimal for roots).

## Usage

1. Modify `main.cpp` input data to add your roots or points.
2. Compile:

```bash
g++ -std=c++17 main.cpp -o poly_const_term
