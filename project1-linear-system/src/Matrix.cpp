#include "../include/Matrix.hpp"

#include <cmath>
#include <iomanip>
#include <stdexcept>

Matrix::Matrix() : mNumRows(0), mNumCols(0), mData(nullptr) {}
Matrix::Matrix(int numRows, int numCols)
    : mNumRows(numRows), mNumCols(numCols) {
  assert(numRows > 0 && numCols > 0);
  mData = new double*[mNumRows];
  for (int i = 0; i < mNumRows; i++) {
    mData[i] = new double[mNumCols];
    for (int j = 0; j < mNumCols; j++) {
      mData[i][j] = 0.0;
    }
  }
}

Matrix::Matrix(const Matrix& otherMatrix)
    : mNumRows(otherMatrix.mNumRows), mNumCols(otherMatrix.mNumCols) {
  if (mNumRows > 0 && mNumCols > 0) {
    mData = new double*[mNumRows];
    for (int i = 0; i < mNumRows; i++) {
      mData[i] = new double[mNumCols];
      for (int j = 0; j < mNumCols; j++) {
        mData[i][j] = otherMatrix.mData[i][j];
      }
    }
  } else {
    mData = nullptr;
  }
}

Matrix::~Matrix() {
  if (mData != nullptr) {
    for (int i = 0; i < mNumRows; i++) {
      delete[] mData[i];
    }
    delete[] mData;
  }
}

Matrix& Matrix::operator=(const Matrix& otherMatrix) {
  if (this == &otherMatrix) {
    return *this;
  }

  if (mData != nullptr) {
    for (int i = 0; i < mNumRows; i++) {
      delete[] mData[i];
    }
    delete[] mData;
  }

  mNumRows = otherMatrix.mNumRows;
  mNumCols = otherMatrix.mNumCols;

  if (mNumRows > 0 && mNumCols > 0) {
    mData = new double*[mNumRows];
    for (int i = 0; i < mNumRows; i++) {
      mData[i] = new double[mNumCols];
      for (int j = 0; j < mNumCols; j++) {
        mData[i][j] = otherMatrix.mData[i][j];
      }
    }
  } else {
    mData = nullptr;
  }

  return *this;
}

Matrix Matrix::operator-() const {
  Matrix result(mNumRows, mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[i][j] = -mData[i][j];
    }
  }
  return result;
}

// Binary operators (matrix-matrix)
Matrix Matrix::operator+(const Matrix& otherMatrix) const {
  assert(mNumRows == otherMatrix.mNumRows && mNumCols == otherMatrix.mNumCols);
  Matrix result(mNumRows, mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[i][j] = mData[i][j] + otherMatrix.mData[i][j];
    }
  }
  return result;
}

Matrix Matrix::operator-(const Matrix& otherMatrix) const {
  assert(mNumRows == otherMatrix.mNumRows && mNumCols == otherMatrix.mNumCols);
  Matrix result(mNumRows, mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[i][j] = mData[i][j] - otherMatrix.mData[i][j];
    }
  }
  return result;
}

Matrix Matrix::operator*(const Matrix& otherMatrix) const {
  assert(mNumCols == otherMatrix.mNumRows);
  Matrix result(mNumRows, otherMatrix.mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < otherMatrix.mNumCols; j++) {
      double sum = 0.0;
      for (int k = 0; k < mNumCols; k++) {
        sum += mData[i][k] * otherMatrix.mData[k][j];
      }
      result.mData[i][j] = sum;
    }
  }
  return result;
}

Vector Matrix::operator*(const Vector& vector) const {
  assert(mNumCols == vector.GetSize());
  Vector result(mNumRows);
  for (int i = 0; i < mNumRows; i++) {
    double sum = 0.0;
    for (int j = 0; j < mNumCols; j++) {
      sum += mData[i][j] * vector[j];
    }
    result[i] = sum;
  }
  return result;
}

Matrix Matrix::operator*(double scalar) const {
  Matrix result(mNumRows, mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[i][j] = mData[i][j] * scalar;
    }
  }
  return result;
}

Matrix Matrix::operator/(double scalar) const {
  assert(scalar != 0.0);
  Matrix result(mNumRows, mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[i][j] = mData[i][j] / scalar;
    }
  }
  return result;
}

Matrix operator*(double scalar, const Matrix& matrix) {
  return matrix * scalar;
}

Matrix& Matrix::operator+=(const Matrix& otherMatrix) {
  assert(mNumRows == otherMatrix.mNumRows && mNumCols == otherMatrix.mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      mData[i][j] += otherMatrix.mData[i][j];
    }
  }
  return *this;
}

Matrix& Matrix::operator-=(const Matrix& otherMatrix) {
  assert(mNumRows == otherMatrix.mNumRows && mNumCols == otherMatrix.mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      mData[i][j] -= otherMatrix.mData[i][j];
    }
  }
  return *this;
}

Matrix& Matrix::operator*=(double scalar) {
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      mData[i][j] *= scalar;
    }
  }
  return *this;
}

// Indexing operators (1-based)
double& Matrix::operator()(int i, int j) {
  assert(i >= 1 && i <= mNumRows && j >= 1 && j <= mNumCols);
  return mData[i - 1][j - 1];
}

double Matrix::operator()(int i, int j) const {
  assert(i >= 1 && i <= mNumRows && j >= 1 && j <= mNumCols);
  return mData[i - 1][j - 1];
}

int Matrix::GetNumRows() const { return mNumRows; }
int Matrix::GetNumCols() const { return mNumCols; }

Matrix Matrix::Transpose() const {
  Matrix result(mNumCols, mNumRows);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[j][i] = mData[i][j];
    }
  }
  return result;
}

// Determinant (using Gaussian elimination)
double Matrix::Determinant() const {
  assert(mNumRows == mNumCols);

  Matrix temp(*this);
  double det = 1.0;
  const double epsilon = 1e-10;

  for (int i = 0; i < mNumRows; i++) {
    // Find pivot
    int pivotRow = i;
    for (int k = i + 1; k < mNumRows; k++) {
      if (std::abs(temp.mData[k][i]) > std::abs(temp.mData[pivotRow][i])) {
        pivotRow = k;
      }
    }

    if (std::abs(temp.mData[pivotRow][i]) < epsilon) {
      return 0.0;
    }

    if (pivotRow != i) {
      for (int j = 0; j < mNumCols; j++) {
        std::swap(temp.mData[i][j], temp.mData[pivotRow][j]);
      }
      det *= -1.0;
    }

    det *= temp.mData[i][i];

    for (int k = i + 1; k < mNumRows; k++) {
      double factor = temp.mData[k][i] / temp.mData[i][i];
      for (int j = i; j < mNumCols; j++) {
        temp.mData[k][j] -= factor * temp.mData[i][j];
      }
    }
  }

  return det;
}

// Inverse (using Gauss-Jordan elimination)
Matrix Matrix::Inverse() const {
  assert(mNumRows == mNumCols);

  double det = Determinant();
  if (std::abs(det) < 1e-10) {
    throw std::runtime_error(
        "Matrix is singular or nearly singular - cannot compute inverse");
  }

  Matrix augmented(mNumRows, 2 * mNumCols);

  // Create augmented matrix [A | I]
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      augmented.mData[i][j] = mData[i][j];
    }
    for (int j = 0; j < mNumCols; j++) {
      augmented.mData[i][mNumCols + j] = (i == j) ? 1.0 : 0.0;
    }
  }

  // Gauss-Jordan elimination
  for (int i = 0; i < mNumRows; i++) {
    // Find pivot
    int pivotRow = i;
    for (int k = i + 1; k < mNumRows; k++) {
      if (std::abs(augmented.mData[k][i]) >
          std::abs(augmented.mData[pivotRow][i])) {
        pivotRow = k;
      }
    }

    // Swap rows
    if (pivotRow != i) {
      for (int j = 0; j < 2 * mNumCols; j++) {
        std::swap(augmented.mData[i][j], augmented.mData[pivotRow][j]);
      }
    }

    double pivot = augmented.mData[i][i];
    for (int j = 0; j < 2 * mNumCols; j++) {
      augmented.mData[i][j] /= pivot;
    }

    for (int k = 0; k < mNumRows; k++) {
      if (k != i) {
        double factor = augmented.mData[k][i];
        for (int j = 0; j < 2 * mNumCols; j++) {
          augmented.mData[k][j] -= factor * augmented.mData[i][j];
        }
      }
    }
  }

  // Extract inverse from augmented matrix
  Matrix result(mNumRows, mNumCols);
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      result.mData[i][j] = augmented.mData[i][mNumCols + j];
    }
  }

  return result;
}

// Pseudo-inverse (Moore-Penrose inverse)
Matrix Matrix::PseudoInverse() const {
  // Moore-Penrose inverse formulas:
  // For m >= n (full column rank): A^+ = (A^T A)^-1 A^T
  // For m < n (full row rank):     A^+ = A^T (A A^T)^-1

  Matrix At = Transpose();

  if (mNumRows >= mNumCols) {
    Matrix AtA = At * (*this);
    Matrix AtAInv = AtA.Inverse();
    return AtAInv * At;
  } else {
    Matrix AAt = (*this) * At;
    Matrix AAtInv = AAt.Inverse();
    return At * AAtInv;
  }
}

void Matrix::Print() const {
  std::cout << "Matrix (" << mNumRows << " x " << mNumCols << "):" << std::endl;
  for (int i = 0; i < mNumRows; i++) {
    for (int j = 0; j < mNumCols; j++) {
      std::cout << std::setw(12) << std::setprecision(6) << mData[i][j];
    }
    std::cout << std::endl;
  }
}
