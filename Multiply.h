#pragma once
#include "Matrix.h"

class Multiply {
public:
    bool calculate(const Matrix& A, const Matrix& B, Matrix& R) const {
        if (A.getColumns() != B.getRows())
            return false;

        R.setSize(A.getRows(), B.getColumns());

        for (int i = 0; i < A.getRows(); i++) {
            for (int j = 0; j < B.getColumns(); j++) {
                float sumRe = 0;
                float sumIm = 0;
                for (int k = 0; k < A.getColumns(); k++) {
                    float a = A.getReal(i, k);
                    float b = A.getImaginary(i, k);
                    float c = B.getReal(k, j);
                    float d = B.getImaginary(k, j);
                    sumRe += a * c - b * d;
                    sumIm += a * d + b * c;
                }
                R.set(i, j, sumRe, sumIm);
            }
        }
        return true;
    }
};