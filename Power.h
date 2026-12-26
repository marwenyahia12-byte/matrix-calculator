#pragma once
#include <cctype>
#include "Matrix.h"
#include "Multiply.h"

class Power {
private:
    bool readPower(string text, int& x) const {
        if (text.size() > 0 && text[text.size() - 1] == '\r')
            text = text.substr(0, text.size() - 1);

        if (text == "" || text.size() > 9)
            return false;

        for (int i = 0; i < (int)text.size(); i++)
            if (!isdigit((unsigned char)text[i]))
                return false;

        x = stoi(text);
        return x > 0;
    }

public:
    bool calculate(const Matrix& A, string text, Matrix& R) const {
        if (A.getRows() != A.getColumns())
            return false;

        int x;
        if (!readPower(text, x))
            return false;

        Multiply multiply;
        Matrix temp;
        R = A;

        for (int n = 1; n < x; n++) {
            multiply.calculate(R, A, temp);
            R = temp;
        }
        return true;
    }
};