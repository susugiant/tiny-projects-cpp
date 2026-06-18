#ifndef MATRIX_HPP
#define MATRIX_HPP

#include "Vector.hpp"
#include <cassert>
#include <iostream>

class LinearSystem;
class Matrix
{
private:
    int mNumRows;
    int mNumCols;
    double** mData;

    void LUDecomposition(Matrix& L, Matrix& U) const;
    friend class LinearSystem;

public:
    Matrix();
    Matrix(int numRows, int numCols);
    Matrix(const Matrix& otherMatrix);
    ~Matrix();

    Matrix& operator=(const Matrix& otherMatrix);

    Matrix operator-() const;
    Matrix operator+(const Matrix& otherMatrix) const;
    Matrix operator-(const Matrix& otherMatrix) const;
    Matrix operator*(const Matrix& otherMatrix) const;
    Vector operator*(const Vector& vector) const;
    Matrix operator*(double scalar) const;
    Matrix operator/(double scalar) const;
    friend Matrix operator*(double scalar, const Matrix& matrix);

    Matrix& operator+=(const Matrix& otherMatrix);
    Matrix& operator-=(const Matrix& otherMatrix);
    Matrix& operator*=(double scalar);


    double& operator()(int i, int j);  // 1-based indexing
    double operator()(int i, int j) const;

    int GetNumRows() const;
    int GetNumCols() const;

    double Determinant() const;
    Matrix Inverse() const;
    Matrix PseudoInverse() const;
    Matrix Transpose() const;

    void Print() const;
};

#endif
