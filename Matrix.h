#include <iostream>

#ifndef MATRIX_H
#define MATRIX_H

#define EDGE_VALUE 0.1
#define INVALID_DIMENSIONS "Invalid matrix / vector dimensions."
#define OUT_OF_RANGE "Subscript out of range."
#define INVALID_INPUT "Invalid input file."
#define INVALID_STREAM "Invalid stream for printing."

class Matrix
{
  int matrix_rows;
  int matrix_cols;
  float **matrix_;
 public:
  /**
   * @struct dims
   * @brief Matrix dimensions container. Used in MlpNetwork.h and main.cpp
   */
  struct dims
  {
      int rows, cols;
  };

  /**
   * Default C'tor; Constructs Matrix of size 1X1. Inits single element to 0.
   */
  Matrix () noexcept (false);

  /**
   * Constructs Matrix of size rows X cols. Inits all elements to 0.
   * @param rows
   * @param cols
   */
  Matrix (int rows, int cols) noexcept (false);

  /**
   * Constructs Matrix from another Matrix matrix.
   * @param matrix
   */
  Matrix (const Matrix &matrix) noexcept (false);

  /**
   * @return the amount of rows of this matrix as int.
   */
  int get_rows () const noexcept;

  /**
   * @return the amount of cols of this matrix as int.
   */
  int get_cols () const noexcept;

  /**
   * Transforms this matrix into its transpose matrix.
   * @return *this.
   */
  Matrix &transpose () noexcept (false);

  /**
   * Transforms this matrix into a 1 column Matrix (a vector).
   * @return *this.
   */
  Matrix &vectorize () noexcept (false);

  /**
   * Prints this matrix elements.
   */
  void plain_print () const noexcept;

  /**
   * @param rhs
   * @return new matrix which is the element-wise multiplication (Hadamard
   * product) of this matrix and another matrix rhs.
   */
  Matrix dot (const Matrix &rhs) const noexcept (false);

  /**
   * @return the sum of this matrix as float.
   */
  float sum () const noexcept;

  /**
   * @return Frobenius norm of this matrix as float.
   */
  float norm () const noexcept;

  /**
   * @return the brackets [] index of the largest number in this matrix as int.
   */
  int argmax () const noexcept;

  /**
   * Transforms this matrix into the sum of itself and matrix rhs.
   * @param rhs
   * @return *this.
   */
  Matrix &operator+= (const Matrix &rhs) noexcept (false);

  /**
   * @param rhs
   * @return new matrix which is the sum of this matrix and matrix rhs.
   */
  Matrix operator+ (const Matrix &rhs) const noexcept (false);

  /**
   * Assigning matrix rhs to this matrix; copies all rhs data to this.
   * @param rhs
   * @return *this
   */
  Matrix &operator= (const Matrix &rhs) noexcept;

  /**
   * @param rhs
   * @return new matrix which is the matrix multiplication of this matrix and
   * matrix rhs.
   */
  Matrix operator* (const Matrix &rhs) const noexcept (false);

  /**
   * @param scalar
   * @return new matrix which is the scalar multiplication on the right with
   * this matrix.
   */
  Matrix operator* (float scalar) const noexcept (false);

  /**
   * @param scalar
   * @param rhs
   * @return new matrix which is the scalar multiplication on the left with
   * matrix rhs.
   */
  friend Matrix operator* (float scalar, Matrix &rhs) noexcept (false)
  {
      return rhs * scalar;
  }

  /**
   * mutable.
   * @param row
   * @param col
   * @return the row,col-th element in the matrix; called with matrix(row,col).
   */
  float &operator() (int row, int col) noexcept (false);

  /**
   * immutable.
   * @param row
   * @param col
   * @return the row,col-th element in the matrix; called with matrix(row,col).
   */
  float operator() (int row, int col) const noexcept (false);

  /**
   * mutable.
   * @param index
   * @return the index-th element in the matrix; called with matrix[index].
   */
  float &operator[] (int index) noexcept (false);

  /**
   * immutable.
   * @param index
   * @return the index-th element in the matrix; called with matrix[index].
   */
  float operator[] (int index) const noexcept (false);

  /**
   * Pretty export of matrix; displays the number needed to be recognised.
   * @param stream
   * @param matrix
   * @return output stream.
   */
  friend std::ostream &operator<< (std::ostream &stream, Matrix &matrix)
  noexcept (false)
  {
      if (stream.fail ())
      {
          throw std::runtime_error (INVALID_STREAM);
      }
      for (int i = 0; i < matrix.matrix_rows; i++)
      {
          for (int j = 0; j < matrix.matrix_cols; j++)
          {
              if (matrix (i, j) > EDGE_VALUE)
              { stream << "**"; }
              else
              { stream << "  "; }
          }
          stream << std::endl;
      }
      return stream;
  }

  /**
   * Fills matrix elements.
   * @param stream
   * @param matrix
   * @return input stream.
   */
  friend std::istream &operator>> (std::istream &stream, Matrix &matrix)
  noexcept (false)
  {
      for (int i = 0; i < matrix.matrix_rows; i++)
      {
          for (int j = 0; j < matrix.matrix_cols; j++)
          {
              if (!stream.read ((char *) &matrix.matrix_[i][j],
                                sizeof (float)).good ())
              {
                  throw std::runtime_error (INVALID_INPUT);
              }
          }
      }
      return stream;
  }

  /**
   * destructor; frees all memory allocations with delete.
   */
  ~Matrix () noexcept (false);
};

#endif //MATRIX_H