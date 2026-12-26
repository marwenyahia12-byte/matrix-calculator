#pragma once
#include <iostream>
#include <string>
#include<math.h>
#include "Matrix.h"
using namespace std;
class Determinant{

public:
    bool determinant( const Matrix& matrix, float& re, float& im){
        if(matrix.getRows() != matrix.getColumns())      //makes sure the matrix is square
        {
            return false;
        }
        int n = matrix.getRows();
        float A[100][100];
        float B[100][100];
        for(int i = 0; i < n; i++)
            {
            for(int j = 0; j < n; j++)
               {
                A[i][j] = matrix.getReal(i,j);
                B[i][j] = matrix.getImaginary(i,j);
               }
            }
                  float sign =1;       //becomes -1 when rows are swapped, because a swap changes the sign

            for(int k=0;k<n ; k++ )    //loop to make the numbers under the diagonal zero

        {       
                      int best =k;
                      float bestsize = A[k][k]*A[k][k] + B[k][k]*B[k][k];
                      for( int r=k+1; r<n; r++)
                      {
                             float size = A[r][k]*A[r][k] + B[r][k]*B[r][k];
                                if(size > bestsize)
                                {
                                     bestsize = size;
                                     best = r;
                               }
                         }

                        if (bestsize == 0) 
                        {
                           re=0;
                           im=0;
                            return true;
                        }
                                if(best != k)   //swap rows if the best row is not the current row
                                {
                                    for(int j=k; j<n; j++)
                                    {
                                        swap(A[k][j], A[best][j]);
                                        swap(B[k][j], B[best][j]);
                                    }
                                    sign *= -1;
                                }


            
                 for(int i =k+1; i<n; i++)
                 {
                        float m = A[k][k]*A[k][k] + B[k][k]*B[k][k];    //help with dividing complex numbers

                        float factorA = (A[i][k]*A[k][k] + B[i][k]*B[k][k])/m;     //real part to how many times to subtract

                        float factorB = (B[i][k]*A[k][k] - A[i][k]*B[k][k])/m;    //imaginary part to how many times to subtract

                        for (int j=k; j<n; j++)
                        {
                        float tempA = factorA*A[k][j] - factorB*B[k][j];

                        float tempB = factorA*B[k][j] + factorB*A[k][j];
                       
                            A[i][j] -= tempA;
                            B[i][j] -= tempB;

                        }
                 }
        }
                    re=sign;
                    im=0;
                       for(int k=0; k<n ;k++)
                       {
                          float newRe =  re*A[k][k] - im*B[k][k];   //multiplying complex numbers
                           
                          float newIm = re*B[k][k] + im*A[k][k];
                             re = newRe;
                             im = newIm;



                       }
           
            
           return true;
           

    }
};