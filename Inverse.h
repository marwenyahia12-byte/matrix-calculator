#pragma once
#include <cmath>
#include "Matrix.h"
class inverse {
private:
    struct Complex {
        double re, im;
    };
    static Complex multiply(Complex a, Complex b) {
        return {
            a.re * b.re - a.im * b.im,
            a.re * b.im + a.im * b.re
        };
    }
    static Complex subtract(Complex a, Complex b) {
        return {
            a.re - b.re,
            a.im - b.im
        };
    }
    static Complex divide(Complex a, Complex b) {
        double d = b.re * b.re + b.im * b.im;
        return {
            (a.re * b.re + a.im * b.im) / d,
            (a.im * b.re - a.re * b.im) / d
        };
    }
    static double absSquared(Complex a) {
        return a.re * a.re + a.im * a.im;
    }
public:
    static bool calculate(const Matrix& input, Matrix& output) {
        int n = input.getRows();
        if (n <= 0 || n > 100 || n != input.getColumns())
            return false;
        Complex a[100][200] = {};
        // Create augmented matrix [A | I]
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                a[i][j] = {
                    input.getReal(i, j),
                    input.getImaginary(i, j)
                };
            }
            a[i][n + i] = {1, 0};
        }
        const double EPS = 1e-12;
        // Gauss-Jordan Elimination
        for (int i = 0; i < n; i++) {
            // Find pivot
            int pivot = i;
            for (int j = i + 1; j < n; j++) {
                if (absSquared(a[j][i]) > absSquared(a[pivot][i])) {
                    pivot = j;
                }
            }
            // Check if inverse exists
            if (absSquared(a[pivot][i]) < EPS)
                return false;
            // Swap rows
            if (pivot != i) {
                for (int j = 0; j < 2 * n; j++) {
                    Complex temp = a[i][j];
                    a[i][j] = a[pivot][j];
                    a[pivot][j] = temp;
                }
            }
            // Divide pivot row
            Complex p = a[i][i];
            for (int j = 0; j < 2 * n; j++) {
                a[i][j] = divide(a[i][j], p);
            }
            // Make other elements zero
            for (int k = 0; k < n; k++) {
                if (k == i)
                    continue;
                Complex factor = a[k][i];
                for (int j = 0; j < 2 * n; j++) {
                    a[k][j] = subtract(
                        a[k][j],
                        multiply(factor, a[i][j])
                    );
                }
            }
        }
        // Save inverse matrix
        output.setSize(n, n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                output.set(
                    i, j,
                    (float)a[i][n + j].re,
                    (float)a[i][n + j].im
                );
            }
        }
        return true;
    }
};
