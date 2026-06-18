#ifndef POSSYMLINEARSYSTEM_HPP
#define POSSYMLINEARSYSTEM_HPP

#include <cmath>
#include <iostream>

#include "LinearSystem.hpp"
#include "Matrix.hpp"
#include "Vector.hpp"

class PosSymLinSystem : public LinearSystem {
 public:
  PosSymLinSystem(const Matrix& A, const Vector& b);
  PosSymLinSystem(const PosSymLinSystem&) = default;
  virtual ~PosSymLinSystem() = default;

  virtual Vector Solve() const override;
  Vector SolveConjugateGradient(double tolerance = 1e-8, int maxIterations = 1000) const;
  bool IsSymmetric() const;

 private:
  PosSymLinSystem();
};

#endif
