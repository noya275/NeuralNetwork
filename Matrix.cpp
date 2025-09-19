#include "Matrix.h"
#include <iostream>
#include <cmath>

Matrix::Matrix () noexcept (false): Matrix (1, 1){}

Matrix::Matrix (int rows, int cols) noexcept (false)
    : matrix_rows (rows), matrix_cols (cols)
{
    if (rows < 1 || cols < 1)
    {
        throw std::domain_error (INVALID_DIMENSIONS);
    }
    matrix_ = new float *[matrix_rows];
    int allocated_row_idx = 0;
    try
    {
        for (int i = 0; i < matrix_rows; i++)
        {
            allocated_row_idx = i;
            matrix_[i] = new float[matrix_cols];
            for (int j = 0; j < matrix_cols; j++)
            {
                matrix_[i][j] = 0;
            }
        }
    }
    catch (std::bad_alloc &)
    {
        for (int i = 0; i < allocated_row_idx; i++)
        {
            delete[] matrix_[i];
        }
        delete[] matrix_;
        throw;
    }
}

Matrix::Matrix (const Matrix &matrix) noexcept (false)
    : matrix_rows (matrix.matrix_rows), matrix_cols (matrix.matrix_cols)
{
    float **temp = new float *[matrix_rows];
    int allocated_row_idx = 0;
    try
    {
        for (int i = 0; i < matrix_rows; i++)
        {
            allocated_row_idx = i;
            temp[i] = new float[matrix_cols];
            for (int j = 0; j < matrix_cols; j++)
            {
                float num = matrix.matrix_[i][j];
                temp[i][j] = num;
            }
        }
    }
    catch (std::bad_alloc &)
    {
        for (int i = 0; i < allocated_row_idx; i++)
        {
            delete[] temp[i];
        }
        delete[] temp;
        throw;
    }
    matrix_ = temp;
}

int Matrix::get_rows () const noexcept
{
    return matrix_rows;
}

int Matrix::get_cols () const noexcept
{
    return matrix_cols;
}

Matrix &Matrix::transpose () noexcept (false)
{
    Matrix transposed (matrix_cols, matrix_rows);
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            float num = matrix_[i][j];
            transposed.matrix_[j][i] = num;
        }
    }
    (*this) = transposed;
    return *this;
}

Matrix &Matrix::vectorize () noexcept (false)
{
    if (matrix_cols == 1)
    { return *this; }

    Matrix vector (matrix_rows * matrix_cols, 1);
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            vector[i * matrix_cols + j] = matrix_[i][j];
        }
    }
    (*this) = vector;
    return *this;
}

void Matrix::plain_print () const noexcept
{
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            std::cout << matrix_[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

Matrix Matrix::dot (const Matrix &rhs) const noexcept (false)
{
    if (matrix_rows != rhs.matrix_rows || matrix_cols != rhs.matrix_cols)
    {
        throw std::domain_error (INVALID_DIMENSIONS);
    }
    Matrix dot_matrix (matrix_rows, matrix_cols);
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            dot_matrix.matrix_[i][j] = matrix_[i][j] * rhs.matrix_[i][j];
        }
    }
    return dot_matrix;
}

float Matrix::sum () const noexcept
{
    float matrix_sum = 0;
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            matrix_sum += matrix_[i][j];
        }
    }
    return matrix_sum;
}

float Matrix::norm () const noexcept
{
    using std::sqrt;
    using std::pow;
    float squared_vars_sum = 0;
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            squared_vars_sum += (float) pow (matrix_[i][j], 2);
        }
    }
    return sqrt (squared_vars_sum);
}

int Matrix::argmax () const noexcept
{
    float matrix_max = matrix_[0][0];
    int row_idx = 0;
    int col_idx = 0;
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            float temp = matrix_[i][j];
            if (temp > matrix_max)
            {
                matrix_max = temp;
                row_idx = i;
                col_idx = j;
            }
        }
    }
    return (row_idx * matrix_cols) + col_idx;
}

Matrix &Matrix::operator+= (const Matrix &rhs) noexcept (false)
{
    if (matrix_rows != rhs.matrix_rows || matrix_cols != rhs.matrix_cols)
    {
        throw std::domain_error (INVALID_DIMENSIONS);
    }
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            matrix_[i][j] += rhs.matrix_[i][j];
        }
    }
    return *this;
}

Matrix Matrix::operator+ (const Matrix &rhs) const noexcept (false)
{
    if (matrix_rows != rhs.matrix_rows || matrix_cols != rhs.matrix_cols)
    {
        throw std::domain_error (INVALID_DIMENSIONS);
    }
    Matrix sum_matrix (matrix_rows, matrix_cols);
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            sum_matrix.matrix_[i][j] = matrix_[i][j] + rhs.matrix_[i][j];
        }
    }
    return sum_matrix;
}

Matrix &Matrix::operator= (const Matrix &rhs) noexcept
{
    if (this == &rhs)
    { return *this; }

    using std::swap;
    Matrix temp (rhs);
    swap (temp.matrix_rows, matrix_rows);
    swap (temp.matrix_cols, matrix_cols);
    swap (temp.matrix_, matrix_);
    return *this;
}

Matrix Matrix::operator* (const Matrix &rhs) const noexcept (false)
{
    if (matrix_cols != rhs.matrix_rows)
    {
        throw std::domain_error (INVALID_DIMENSIONS);
    }
    int new_rows = matrix_rows;
    int new_cols = rhs.matrix_cols;
    Matrix new_matrix (new_rows, new_cols);
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < rhs.matrix_cols; j++)
        {
            for (int k = 0; k < rhs.matrix_rows; k++)
            {
                float product = matrix_[i][k] * rhs.matrix_[k][j];
                new_matrix.matrix_[i][j] += product;
            }
        }
    }
    return new_matrix;
}

Matrix Matrix::operator* (float scalar) const noexcept (false)
{
    Matrix object (matrix_rows, matrix_cols);
    for (int i = 0; i < matrix_rows; i++)
    {
        for (int j = 0; j < matrix_cols; j++)
        {
            object.matrix_[i][j] = scalar * matrix_[i][j];
        }
    }
    object.matrix_rows = matrix_rows;
    object.matrix_cols = matrix_cols;
    return object;
}

float Matrix::operator() (int row, int col) const noexcept (false)
{
    if (row > matrix_rows - 1 || row < 0 || col > matrix_cols - 1 || col < 0)
    {
        throw std::out_of_range (OUT_OF_RANGE);
    }
    return matrix_[row][col];
}

float &Matrix::operator() (int row, int col) noexcept (false)
{
    if (row > matrix_rows - 1 || row < 0 || col > matrix_cols - 1 || col < 0)
    {
        throw std::out_of_range (OUT_OF_RANGE);
    }
    return matrix_[row][col];
}

float Matrix::operator[] (int index) const noexcept (false)
{
    if (index > matrix_rows * matrix_cols - 1 || index < 0)
    {
        throw std::out_of_range (OUT_OF_RANGE);
    }
    int col = index % matrix_cols;
    int row = (index - col) / matrix_cols;
    return (*this) (row, col);
}

float &Matrix::operator[] (int index) noexcept (false)
{
    if (index > matrix_rows * matrix_cols - 1 || index < 0)
    {
        throw std::out_of_range (OUT_OF_RANGE);
    }
    int col = index % matrix_cols;
    int row = (index - col) / matrix_cols;
    return (*this) (row, col);
}

Matrix::~Matrix () noexcept (false)
{
    for (int i = 0; i < matrix_rows; i++)
    {
        delete[] matrix_[i];
    }
    delete[] matrix_;
}