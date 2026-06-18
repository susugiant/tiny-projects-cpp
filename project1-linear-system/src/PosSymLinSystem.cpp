#include "../include/PosSymLinSystem.hpp"

#include <cmath>
#include <iostream>

PosSymLinSystem::PosSymLinSystem(const Matrix& A, const Vector& b)
    : LinearSystem(A, b) {
  if (!IsSquare())
    throw std::runtime_error("PosSymLinSystem requires a square matrix");
  if (!IsSymmetric()) throw std::runtime_error("Matrix must be symmetric");
}

// Check if matrix is symmetric
bool PosSymLinSystem::IsSymmetric() const {
  if (!IsSquare()) {
    return false;
  }

  int n = mA.GetNumRows();
  const double epsilon = 1e-8;

  for (int i = 1; i <= n; i++) {
    for (int j = i + 1; j <= n; j++) {
      if (std::abs(mA(i, j) - mA(j, i)) > epsilon) {
        return false;
      }
    }
  }
  return true;
}

// Override Solve method using Conjugate Gradient method
Vector PosSymLinSystem::Solve() const { return SolveConjugateGradient(); }

// Conjugate Gradient method for symmetric positive definite systems
Vector PosSymLinSystem::SolveConjugateGradient(double tolerance, int maxIterations) const {
  int n = mA.GetNumRows();
  Vector x(n);

  // r0 = b - A*x0
  Vector r = mb - (mA * x);

  // p0 = r0
  Vector p = r;

  double rNormSq = r * r;
  double tolerance_sq = tolerance * tolerance;

  for (int iter = 0; iter < maxIterations; iter++) {
    if (rNormSq < tolerance_sq) {
      std::cout << "CG converged in " << iter << " iterations" << std::endl;
      return x;
    }

    // Ap = A * p
    Vector Ap = mA * p;

    // α = (r · r) / (p · A*p)
    double pAp = p * Ap;

    if (std::abs(pAp) < 1e-14) {
      std::cout << "Warning: p · A*p is too small" << std::endl;
      break;
    }

    double alpha = rNormSq / pAp;

    // x = x + α*p
    x += alpha * p;

    // r = r - α*Ap
    r -= alpha * Ap;

    // β = (r_new · r_new) / (r_old · r_old)
    double rNormSq_new = r * r;
    double beta = rNormSq_new / rNormSq;

    // p = r + β*p
    p = r + beta * p;

    rNormSq = rNormSq_new;
  }

  std::cout << "Warning: CG did not converge in " << maxIterations << " iterations" << std::endl;
  std::cout << "Final residual norm squared: " << rNormSq << std::endl;

  return x;
}
