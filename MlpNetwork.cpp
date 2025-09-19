#include "MlpNetwork.h"

MlpNetwork::MlpNetwork (const Matrix weights[MLP_SIZE], const Matrix
biases[MLP_SIZE]) noexcept (false):
    layers{Dense (weights[0], biases[0], activation::relu),
           Dense (weights[1], biases[1], activation::relu),
           Dense (weights[2], biases[2], activation::relu),
           Dense (weights[3], biases[3], activation::softmax)}
{
    for (int i = 0; i < MLP_SIZE; i++)
    {
        if ((weights[i].get_rows () != weights_dims[i].rows) ||
            (weights[i].get_cols () != weights_dims[i].cols) ||
            (biases[i].get_rows () != bias_dims[i].rows) ||
            (biases[i].get_cols() != bias_dims[i].cols))
        {
            throw std::domain_error (INVALID_DIMENSIONS);
        }
    }
}

digit MlpNetwork::operator() (const Matrix &input) noexcept (false)
{
    if ((input.get_rows () != img_dims.rows
         || input.get_cols () != img_dims.cols)
        && (input.get_rows () != weights_dims[0].cols
            || input.get_cols () != 1))
    {
        throw std::runtime_error (INVALID_INPUT);
    }
    Matrix r1 = layers[0] (input);
    Matrix r2 = layers[1] (r1);
    Matrix r3 = layers[2] (r2);
    Matrix r4 = layers[3] (r3);
    unsigned int idx = r4.argmax ();
    float probability = r4[r4.argmax ()];
    digit final = (digit) {idx, probability};
    return final;
}