#pragma once
#include "Matrix.h"
#include "Inverse.h"
#include "Multiply.h"

class Divide {
private:
    bool isvalid(const Matrix& A, const Matrix& B) {
        if (B.getRows() != B.getColumns())
            return false;
        else if (A.getColumns() != B.getRows())
            return false;
        else
            return true;
    }

public:
    bool division(const Matrix& A, const Matrix& B, Matrix& R) {
        if (!isvalid(A, B))
            return false;

        Matrix invB;
        if (!inverse::calculate(B, invB))
            return false;

        Multiply mulObj;
        return mulObj.calculate(A, invB, R);   // A x inverse of B
    }
};