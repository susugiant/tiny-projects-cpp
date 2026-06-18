#include "../include/LinearSystem.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>

LinearSystem::LinearSystem(const Matrix& A, const Vector& b) : mA(A), mb(b) {
  assert(A.GetNumRows() == b.GetSize());
}

Matrix LinearSystem::GetA() const { return mA; }
Vector LinearSystem::GetB() const { return mb; }

bool LinearSystem::IsSquare() const {
  return mA.GetNumRows() == mA.GetNumCols();
}

Vector LinearSystem::Solve() const {
  if (IsSquare() && std::abs(mA.Determinant()) > 1e-10) {
    return SolveGaussianElimination();
  } else if (!IsSquare()) {
    return SolveLeastSquares();
  } else {
    throw std::runtime_error("Matrix is singular or nearly singular");
  }
}


Vector LinearSystem::SolveLeastSquares() const {
  Matrix At = mA.Transpose();
  Matrix AtA = At * mA;

  double lambda = 1e-8;
  for (int i = 1; i <= AtA.GetNumRows(); i++) {
    AtA(i, i) += lambda;
  }

  Vector Atb = At * mb;

  try {
    LinearSystem regularized(AtA, Atb);
    return regularized.SolveGaussianElimination();
  } catch (const std::exception& e) {
    // If still fails, try with higher regularization
    for (int i = 1; i <= AtA.GetNumRows(); i++) {
      AtA(i, i) += 0.001;  // Add more regularization
    }
    LinearSystem regularized2(AtA, Atb);
    return regularized2.SolveGaussianElimination();
  }
}

Vector LinearSystem::SolveGaussianElimination() const {
  assert(IsSquare());
  assert(std::abs(mA.Determinant()) > 1e-10);

  // Create augmented matrix [A | b]
  Matrix augmented(mA.GetNumRows(), mA.GetNumCols() + 1);
  for (int i = 0; i < mA.GetNumRows(); i++) {
    for (int j = 0; j < mA.GetNumCols(); j++) {
      augmented(i + 1, j + 1) = mA(i + 1, j + 1);
    }
    augmented(i + 1, mA.GetNumCols() + 1) = mb[i];
  }

  int n = mA.GetNumRows();
  const double epsilon = 1e-10;

  for (int i = 0; i < n; i++) {
    int pivotRow = i;
    for (int k = i + 1; k < n; k++) {
      if (std::abs(augmented.mData[k][i]) >
          std::abs(augmented.mData[pivotRow][i])) {
        pivotRow = k;
      }
    }

    if (pivotRow != i) {
      for (int j = i; j <= n; j++) {
        std::swap(augmented.mData[i][j], augmented.mData[pivotRow][j]);
      }
    }

    if (std::abs(augmented.mData[i][i]) < epsilon) {
      throw std::runtime_error("Matrix is singular or ill-conditioned");
    }

    for (int k = i + 1; k < n; k++) {
      double factor = augmented.mData[k][i] / augmented.mData[i][i];
      for (int j = i; j <= n; j++) {
        augmented.mData[k][j] -= factor * augmented.mData[i][j];
      }
    }
  }

  Vector x(n);
  for (int i = n - 1; i >= 0; i--) {
    double sum = augmented.mData[i][n];
    for (int j = i + 1; j < n; j++) {
      sum -= augmented.mData[i][j] * x[j];
    }
    x[i] = sum / augmented.mData[i][i];
  }

  return x;
}

Vector LinearSystem::SolveIterative(double tolerance, int maxIterations) const {
  assert(IsSquare());

  int n = mA.GetNumRows();
  Vector x(n);
  Vector xNew(n);

  for (int iter = 0; iter < maxIterations; iter++) {
    for (int i = 0; i < n; i++) {
      double sum = mb[i];
      for (int j = 0; j < n; j++) {
        if (i != j) {
          sum -= mA.mData[i][j] * x[j];
        }
      }

      if (std::abs(mA.mData[i][i]) < 1e-10) {
        throw std::runtime_error(
            "Diagonal element is too small for Jacobi iteration");
      }

      xNew[i] = sum / mA.mData[i][i];
    }

    double error = (xNew - x).GetNorm();
    if (error < tolerance) {
      std::cout << "Converged in " << iter + 1 << " iterations" << std::endl;
      return xNew;
    }

    x = xNew;
  }

  std::cout << "Warning: Did not converge in " << maxIterations << " iterations"
            << std::endl;
  return xNew;
}

Vector LinearSystem::SolveTikhonov(double lambda) const {
  // Solution: x = (A^T A + λI)^-1 A^T b
  Matrix At = mA.Transpose();
  Matrix AtA = At * mA;

  for (int i = 1; i <= AtA.GetNumRows(); i++) {
    AtA(i, i) += lambda;
  }

  Vector Atb = At * mb;
  LinearSystem regularized(AtA, Atb);
  return regularized.SolveGaussianElimination();
}

void LinearSystem::Print() const {
  std::cout << "Linear System: Ax = b" << std::endl;
  std::cout << "\nMatrix A:" << std::endl;
  mA.Print();
  std::cout << "\nVector b:" << std::endl;
  mb.Print();
}
