#pragma once
#include "Matrix.h"

class Transpose
{
public:
    bool transpose(const Matrix& A, Matrix& R) {
        R.setSize(A.getColumns(), A.getRows());
        for (int i = 0; i < A.getRows(); i++)
        {
            for (int j = 0; j < A.getColumns(); j++)
            {
                R.set(j, i, A.getReal(i, j), A.getImaginary(i, j));
            }
        }
        return true;
    }
};