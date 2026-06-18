#ifndef LINEAR_SYSTEM_HPP
#define LINEAR_SYSTEM_HPP

#include <cassert>
#include <iostream>

#include "Matrix.hpp"
#include "Vector.hpp"

class LinearSystem {
 protected:
  Matrix mA;
  Vector mb;

 public:
  LinearSystem(const Matrix& A, const Vector& b);
  LinearSystem(const LinearSystem&) = default;
  LinearSystem& operator=(const LinearSystem&) = default;
  virtual ~LinearSystem() = default;

  virtual Vector Solve() const;
  Vector SolveGaussianElimination() const;
  Vector SolveIterative(double tolerance = 1e-8,
                        int maxIterations = 1000) const;
  Vector SolveLeastSquares() const;
  Vector SolveTikhonov(double lambda = 0.0) const;

  Matrix GetA() const;
  Vector GetB() const;
  bool IsSquare() const;
  void Print() const;

 private:
  LinearSystem();
};

#endif
