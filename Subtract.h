#pragma once
#include "Matrix.h"

class Subtract
{
public:
    bool subtract(const Matrix& A, const Matrix& B, Matrix& R) {
        if (A.getRows() != B.getRows() || A.getColumns() != B.getColumns())
        {
            return false;
        }
        R.setSize(A.getRows(), A.getColumns());
        for (int i = 0; i < A.getRows(); i++) {
            for (int j = 0; j < A.getColumns(); j++) {
                float re = A.getReal(i, j) - B.getReal(i, j);
                float im = A.getImaginary(i, j) - B.getImaginary(i, j);
                R.set(i, j, re, im);

            }
        }
        return true;

    }
};