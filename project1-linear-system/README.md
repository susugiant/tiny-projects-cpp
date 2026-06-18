# 104240762 - Tran Gia Linh
# Linear System Solver - Project 1
## Project Structure

```
project1-linear-system/
├── include/
│   ├── Vector.hpp              # Vector class declaration
│   ├── Matrix.hpp              # Matrix class declaration
│   ├── LinearSystem.hpp        # LinearSystem class declaration
│   ├── PosSymLinSystem.hpp     # Positive Symmetric Linear System class
│   └── LinearRegression.hpp    # Linear Regression for predictions
├── src/
│   ├── Vector.cpp              # Vector implementation
│   ├── Matrix.cpp              # Matrix implementation
│   ├── LinearSystem.cpp        # LinearSystem implementation
│   ├── PosSymLinSystem.cpp     # Conjugate Gradient solver
│   └── LinearRegression.cpp    # Dataset handling & training
├── main.cpp                    # Comprehensive examples
├── CMakeLists.txt              # CMake configuration
├── Makefile                    # Make configuration
└── README.md                   # This file
```

## Features

### Part A: Core Classes

#### 1. Vector Class
- **Memory Management**: Dynamic allocation with copy constructor and destructor
- **Operators**:
  - Unary: `+`, `-`
  - Binary: `+` (addition), `-` (subtraction), `*` (dot product & scalar), `/` (scalar)
  - Indexing: `[]` (0-based, bounds-checked), `()` (1-based)
  - Compound assignment: `+=`, `-=`, `*=`, `/=`
- **Methods**: GetSize(), GetNorm(), Print()

#### 2. Matrix Class
- **Memory Management**: 2D dynamic arrays with proper allocation/deallocation
- **Operators**:
  - Unary: `+`, `-`
  - Binary: `+`, `-` (matrix-matrix), `*` (matrix-matrix, matrix-vector, matrix-scalar)
  - Indexing: `(i,j)` with 1-based indexing and bounds checking
- **Linear Algebra Methods**:
  - Transpose()
  - Determinant() - Gaussian elimination
  - Inverse() - Gauss-Jordan elimination
  - PseudoInverse() - Moore-Penrose inverse (for rectangular matrices)

#### 3. LinearSystem Class (Base)
- **Solution Methods** (Virtual Solve method):
  - SolveGaussianElimination() - Square systems with partial pivoting
  - SolveLeastSquares() - Over-determined/under-determined systems
  - SolveTikhonov(lambda) - Regularized least squares
  - SolveIterative() - Jacobi iterative method
- **Features**:
  - Automatic selection of solver based on matrix shape
  - Numerical stability with partial pivoting
  - Regularization support for ill-conditioned systems

#### 4. PosSymLinSystem Class (Derived)
- **Purpose**: Specialized solver for positive definite symmetric matrices
- **Methods**:
  - SolveConjugateGradient() - CG method (default Solve)
  - IsSymmetric() - Matrix validation
- **Benefits**:
  - Faster convergence than general methods
  - Better numerical stability for SPD matrices
  - Automatic symmetry validation

### Part B: Linear Regression Module

#### LinearRegression Class
- **Features**:
  - Dataset loading from CSV format
  - Train/test split (configurable ratio, default 80/20)
  - Feature normalization to [0, 1]
  - Model training via least squares
  - RMSE evaluation on test set
  - Single sample prediction

- **Dataset**: Computer Hardware (UCI Repository)
  - 209 instances with 6 numerical features
  - Features: MYCT, MMIN, MMAX, CACH, CHMIN, CHMAX
  - Target: PRP (Published Relative Performance)
  - Automatic normalization for improved numerical stability

## Building the Project

### Using CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .
./bin/linear_system_solver
```

### Using Make
```bash
make
./bin/linear_system_solver
```

### Using g++ Directly on Windows PowerShell
```powershell
mkdir bin
g++ -Wall -Wextra -std=c++11 -I include src\Vector.cpp src\Matrix.cpp src\LinearSystem.cpp src\PosSymLinSystem.cpp src\LinearRegression.cpp main.cpp -o bin\linear_system_solver.exe
.\bin\linear_system_solver.exe
```

### Using g++ Directly on Linux / Git Bash
```bash
mkdir -p bin
g++ -Wall -Wextra -std=c++11 -I include src/Vector.cpp src/Matrix.cpp src/LinearSystem.cpp src/PosSymLinSystem.cpp src/LinearRegression.cpp main.cpp -o bin/linear_system_solver
./bin/linear_system_solver
```

## Usage Examples

### Square Linear System (Ax = b)
```cpp
Matrix A(3, 3);
A(1, 1) = 2.0;  A(1, 2) = 1.0;  A(1, 3) = 0.0;
A(2, 1) = 1.0;  A(2, 2) = 3.0;  A(2, 3) = 1.0;
A(3, 1) = 0.0;  A(3, 2) = 1.0;  A(3, 3) = 2.0;

Vector b(3);
b(1) = 5.0;  b(2) = 6.0;  b(3) = 4.0;

LinearSystem system(A, b);
Vector x = system.Solve();  // Gaussian elimination
```

### Symmetric Positive Definite System
```cpp
Matrix A(3, 3);
// Fill with symmetric positive definite matrix...

Vector b(3);
// Fill b...

PosSymLinSystem symSystem(A, b);
Vector x = symSystem.Solve();  // Conjugate Gradient
```

### Over-determined System (Least Squares)
```cpp
Matrix A(5, 2);  // 5 equations, 2 unknowns
// Fill A and b...

LinearSystem system(A, b);
Vector x = system.Solve();  // Automatic least squares
```

### CPU Performance Prediction
```cpp
LinearRegression regressor;
regressor.LoadDataset("machine.data");

vector<DataPoint> trainSet, testSet;
regressor.SplitDataset(0.8, trainSet, testSet);

regressor.Train(trainSet);
double rmse = regressor.Evaluate(testSet);
```

## Algorithm Details

### Gaussian Elimination with Partial Pivoting
- O(n³) complexity
- Numerically stable row pivoting
- Works for square non-singular matrices
- Used as primary solver for dense square systems

### Conjugate Gradient Method
- O(n²) per iteration, typically k ≈ n iterations
- Only for symmetric positive definite matrices
- Requires matrix symmetry check
- Excellent for sparse SPD systems

### Least Squares (Normal Equations)
- Solves min ||Ax - b||₂ for rectangular A
- Uses regularization for numerical stability
- Tikhonov regularization: (A^T A + λI) x = A^T b
- Handles both over-determined and under-determined systems

### Jacobi Iteration
- Converges for diagonally dominant matrices
- Simple but may be slow for ill-conditioned systems
- Configurable tolerance and iteration limits

## Numerical Considerations

- **Determinant Check**: ε = 1e-10 for singularity detection
- **Gaussian Elimination Epsilon**: ε = 1e-10 for pivot selection
- **CG Convergence Tolerance**: Default 1e-8 (configurable)
- **Regularization**: λ = 1e-8 for least squares stability
- **Feature Normalization**: [0, 1] range for regression stability

## Dataset Format

The machine.data file (UCI Computer Hardware):
```
vendor,model,MYCT,MMIN,MMAX,CACH,CHMIN,CHMAX,PRP,ERP
adviser,32/60,125,256,6000,256,16,128,198,199
...
```

- **MYCT**: Machine cycle time (nanoseconds)
- **MMIN**: Minimum main memory (KB)
- **MMAX**: Maximum main memory (KB)
- **CACH**: Cache memory (KB)
- **CHMIN**: Minimum channels
- **CHMAX**: Maximum channels
- **PRP**: Published Relative Performance (target variable)
- **ERP**: Estimated Relative Performance

## Performance Results

### CPU Performance Regression
- Training set: 167 samples (80%)
- Test set: 42 samples (20%)
- Achieved RMSE: ~44.36
- Model equation:
  ```
  PRP = x₁·MYCT + x₂·MMIN + x₃·MMAX + x₄·CACH + x₅·CHMIN + x₆·CHMAX
  ```

## Implementation Notes

- **1-based indexing**: All `()` operators use 1-based indexing as specified
- **0-based indexing**: Internal operations and `[]` operators use 0-based
- **Row-major storage**: 2D matrices stored in row-major order
- **Friend class access**: LinearSystem is friend of Matrix for optimized access
- **Virtual methods**: Enables polymorphic solver selection for different matrix types
- **Exception handling**: Robust error handling for singular/ill-conditioned matrices

## Testing

The main.cpp includes comprehensive demonstrations:
1. Vector and matrix operations
2. Square system solving (Gaussian elimination)
3. Symmetric system solving (Conjugate Gradient)
4. Rectangular system solving (Least squares)
5. CPU performance prediction (complete pipeline)

Run the program to see all demonstrations.

## Compilation Flags

- `-Wall -Wextra`: Enable all warnings
- `-std=c++11`: C++11 standard required
- `-g`: Debug symbols (optional)
- `-lm`: Link math library

## Author
Project 1: Linear System Solver Implementation
Includes Parts A and B with real-world machine learning application

## License
Educational use
