#pragma once
#include <iostream>  
#include <string>     
#include <sstream>    
#include <iomanip>    // setprecision
#include <cstdlib>    // strtof (converttext into number)
#include <cmath>      
#include <utility>
using namespace std;

class Matrix {
private:
    int rows, columns;
    float real[100][100] = {};
    float imaginary[100][100] = {};

    // first step: turn text into a number and it'll return false if the text is incorrect
    bool toNumber(string text, float& value) {
        if (text == "")
            return false;

        // only digits, dot and signs are allowed 
        string allowed = "0123456789.+-";
        for (int i = 0; i < (int)text.size(); i++)
            if (allowed.find(text[i]) == string::npos)
                return false;

        char* end;
        value = strtof(text.c_str(), &end);   // end = where reading stopped
        if (*end != '\0')
            return false;                       // some text was left over
        return isfinite(value);               // rejects huge numbers
    }

    // second step: read one value such as 5, 3i,2-4i
    bool readValue(string text, float& re, float& im) {
        re = 0;
        im = 0;
        if (text == "")
            return false;

        // no complex part at the end (a normal number only)
        if (text[text.size() - 1] != 'i')
            return toNumber(text, re);
        text = text.substr(0, text.size() - 1);   // remove the i

        // find the + or - that starts the imaginary part
        int sign = 0;
        for (int i = 1; i < (int)text.size(); i++)
            if (text[i] == '+' || text[i] == '-')
                sign = i;

        // split "2-4" into "2" and "-4"
        if (sign > 0 && !toNumber(text.substr(0, sign), re))
            return false;
        string imText = text.substr(sign);

        if (imText == "" || imText == "+") {
            im = 1;                           //  output will be i
        }
        else if (imText == "-") im = -1;                  //  output will be -i
        else return toNumber(imText, im);
        return true;
    }

    // turn number into text (up to 4 decimals) 
    string shortNumber(float value) const {
        ostringstream out;
        out << fixed << setprecision(4) << value;
        string text = out.str();
        while (text[text.size() - 1] == '0')
            text = text.substr(0, text.size() - 1);
        if (text[text.size() - 1] == '.')
            text = text.substr(0, text.size() - 1);
        if (text == "-0") text = "0";
        return text;
    }

public:
    Matrix() {
        setSize(0, 0);
    }

    // sets the size and fills the used cells with zeros (false if the size is not 0 to 100)
    bool setSize(int r, int c) {
        if (r < 0 || r > 100 || c < 0 || c > 100)
            return false;
        rows = r;
        columns = c;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < columns; j++) {
                real[i][j] = 0;
                imaginary[i][j] = 0;
            }
        return true;
    }

    // lelgoz2 beta3kom
    int getRows() const { return rows; }
    int getColumns() const { return columns; }
    float getReal(int i, int j) const { return real[i][j]; }
    float getImaginary(int i, int j) const { return imaginary[i][j]; }
    void set(int i, int j, float re, float im) {
        real[i][j] = re;
        imaginary[i][j] = im;
    }

    // third step: read the whole text; such as [1 2;3 4]
    bool fromString(string s) {
        if (s.size() > 0 && s[s.size() - 1] == '\r')
            s = s.substr(0, s.size() - 1);   // no need to add semicolon because its only one line 

        if (s.size() < 3 || s[0] != '[' || s[s.size() - 1] != ']')
            return false;

        string inner = s.substr(1, s.size() - 2);         // remove [ and ]
        if (inner.empty() || inner[inner.size() - 1] == ';')
            return false;

        stringstream allRows(inner);
        string row;
        int r = 0;
        Matrix temp;      // read into a copy, so wrong text does not change this matrix


        while (getline(allRows, row, ';')) {
            if (r >= 100 || row == "")
                return false;

            if (row[row.size() - 1] == ' ')
                return false;


            stringstream oneRow(row);
            string value;
            int c = 0;

            // inner while: one value at a time
            while (getline(oneRow, value, ' ')) {
                if (c >= 100)
                    return false;
                if (!readValue(value, temp.real[r][c], temp.imaginary[r][c]))
                    return false;
                c++;
            }

            if (r == 0)
                temp.columns = c;
            else if (c != temp.columns)
                return false;
            r++;
        }
        temp.rows = r;
        *this = temp;
        return true;
    }

    // one value as text, such as 2-4i
    string valueText(float re, float im) const {
        string a = shortNumber(re);      // shortnumber turns the float number into a text
        string b = shortNumber(im);
        if (b == "0")
            return a;                        // no imaginary number 
        if (b == "1")
            b = "";                // we didnt write "i" because it will be written as "ii" 
        if (b == "-1")
            b = "-";               // -i, not -1i
        if (a == "0")
            return b + "i";         // no real number 
        if (b == "" || b[0] != '-')
            a += "+";
        return a + b + "i";
    }
    // we basicallly reassemble the matrix into a text format, we use valueText to convert each cell into a text format
    void print() const {
        cout << "[";
        for (int i = 0; i < rows; i++) {
            if (i > 0) cout << ";";
            for (int j = 0; j < columns; j++) {
                if (j > 0) cout << " ";
                cout << valueText(real[i][j], imaginary[i][j]);
            }
        }
        cout << "]";
    }
};
