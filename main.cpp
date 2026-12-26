#include <iostream>
#include <string>
#include "Matrix.h"
#include "Add.h"
#include "Subtract.h"
#include "Transpose.h"
#include "Determinant.h"
#include "Inverse.h"
#include "Divide.h"
#include "Multiply.h"
#include "Power.h"

using namespace std;

int main() {
    Matrix A, B, R;
    string lineA, lineB;
    string op;

    // Read Matrix A first
    getline(cin, lineA);
    if (!A.fromString(lineA)) {
        cout << "ERROR\n";
        return 0;
    }

    // Read operation symbol as a string and make sure it's 1 character
    getline(cin, op);
    if (op.size() != 1) {
        cout << "ERROR\n";
        return 0;
    }

    // Operations that need 2 Matrices
    if (op == "+" || op == "-" || op == "*" || op == "/") {
        getline(cin, lineB);
        if (!B.fromString(lineB)) {
            cout << "ERROR\n";
            return 0;
        }
    }

    // Execute the chosen operation
    switch (op[0]) {
        case '+': {
            Add addObj;
            if (addObj.add(A, B, R)) {
                R.print();
                cout << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case '-': {
            Subtract subObj;
            if (subObj.subtract(A, B, R)) {
                R.print();
                cout << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case '*': {
            Multiply mulObj;
            if (mulObj.calculate(A, B, R)) {
                R.print();
                cout << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case '/': {
            Divide divObj;
            if (divObj.division(A, B, R)) {
                R.print();
                cout << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case 'I': {
            if (inverse::calculate(A, R)) {
                R.print();
                cout << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case 'T': {
            Transpose transObj;
            if (transObj.transpose(A, R)) {
                R.print();
                cout << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case 'D': {
            Determinant detObj;
            float re = 0, im = 0;
            if (detObj.determinant(A, re, im)) {
                cout << A.valueText(re, im) << '\n';
            } else {
                cout << "ERROR\n";
            }
            break;
        }

        case '^': {
             Power powObj;
                     getline(cin, lineB);          // the power, as text
                    if (powObj.calculate(A, lineB, R))
                    {
                          R.print();
                         cout << '\n';
                     }
                         else
                     {
                             cout << "ERROR\n";
                     }
    break;
        }

        default: {
            cout << "ERROR\n";
            break;
        }
    }

    return 0;
}