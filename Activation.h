#include "Matrix.h"

#ifndef ACTIVATION_H
#define ACTIVATION_H

typedef Matrix (*ActivationFunction) (const Matrix &);

namespace activation
{
    /**
     * operates on the 3 first layers of the 4 total layers in MlpNetwork.
     * @return new vector which contains all elements of original vector
     * after relu operated each of the elements in it.
     */
    Matrix relu (const Matrix &vector) noexcept (false);

    /**
     * operates on the last layer of the 4 total layers in MlpNetwork.
     * @return new vector which contains all elements of original vector
     * after softmax operated each of the elements in it.
     */
    Matrix softmax (const Matrix &vector) noexcept (false);
}

#endif //ACTIVATION_H