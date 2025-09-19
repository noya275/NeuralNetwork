#include "Activation.h"

#ifndef DENSE_H
#define DENSE_H

class Dense
{
  Matrix weights_;
  Matrix bias_;
  ActivationFunction function_;
 public:
  /**
   * Constructs a new layer with given parameters.
   * @param weights
   * @param bias
   * @param function
   */
  Dense (const Matrix &weights, const Matrix &bias, ActivationFunction
  function) noexcept (false);

  /**
   * @return the weights of this layer.
   */
  Matrix get_weights () const noexcept;

  /**
   * @return the bias of this layer.
   */
  Matrix get_bias () const noexcept;

  /**
   * @return the activation function of this layer.
   */
  ActivationFunction get_activation () const noexcept;

  /**
   * Applies the layer on input; called with layer(input).
   * @return output matrix.
   */
  Matrix operator() (const Matrix &) const noexcept (false);
};

#endif //DENSE_H