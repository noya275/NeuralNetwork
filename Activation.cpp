#include "Activation.h"
#include <cmath>

Matrix activation::relu (const Matrix &vector) noexcept (false)
{
    Matrix result (vector);
    for (int i = 0; i < vector.get_rows (); i++)
    {
        for (int j = 0; j < vector.get_cols (); j++)
        {
            if (result (i, j) < 0)
            { result (i, j) = 0; }
        }
    }
    return result;
}

Matrix activation::softmax (const Matrix &vector) noexcept (false)
{
    using std::exp;
    Matrix exp_mat (vector.get_rows (), vector.get_cols ());
    float sum = 0;
    for (int i = 0; i < vector.get_rows (); i++)
    {
        for (int j = 0; j < vector.get_cols (); j++)
        {
            float temp = exp (vector (i, j) - vector[vector.argmax ()]);
            exp_mat (i, j) = temp;
            sum += temp;
        }
    }
    float c = 1 / sum;
    Matrix result = c * exp_mat;
    return result;
}