#include "Dense.h"

Dense::Dense (const Matrix &weights, const Matrix &bias, ActivationFunction
function) noexcept (false)
{
    if ((weights.get_rows () != bias.get_rows ()) || (bias.get_cols () != 1))
    {
        throw std::domain_error (INVALID_DIMENSIONS);
    }
    weights_ = weights;
    bias_ = bias;
    function_ = function;
}

Matrix Dense::get_weights () const noexcept
{
    return weights_;
}

Matrix Dense::get_bias () const noexcept
{
    return bias_;
}

ActivationFunction Dense::get_activation () const noexcept
{
    return function_;
}

Matrix Dense::operator() (const Matrix &input) const noexcept (false)
{
    Matrix vectorized (input);
    vectorized.vectorize ();
    Matrix new_vector = (weights_ * vectorized) + bias_;
    return function_ (new_vector);
}