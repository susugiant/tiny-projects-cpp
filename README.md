# Tiny Projects C++

## Members

1. 104240384 - Nguyễn Hoàng Gia An
2. 104240763 - Trần Gia Linh

## Description

This repository contains two separate C++ projects:

1. **Project 1: Linear System**
2. **Project 2: Smart E-Commerce System with Recommendation Engine**

## Project Structure

```text
tiny-projects-cpp/
├── project1-linear-system/
│   ├── data/
│   ├── include/
│   ├── src/
│   └── main.cpp
│
└── project2-ecommerce/
    ├── data/
    ├── include/
    ├── src/
    └── main.cpp
```

## Run Project 1

### Windows PowerShell

```powershell
cd project1-linear-system
mkdir bin
g++ -Wall -Wextra -std=c++11 -I include src\Vector.cpp src\Matrix.cpp src\LinearSystem.cpp src\PosSymLinSystem.cpp src\LinearRegression.cpp main.cpp -o bin\linear_system_solver.exe
.\bin\linear_system_solver.exe
```

If `bin` already exists, ignore the warning and continue.

### Git Bash / Linux / macOS

```bash
cd project1-linear-system
mkdir -p bin
g++ -Wall -Wextra -std=c++11 -I include src/Vector.cpp src/Matrix.cpp src/LinearSystem.cpp src/PosSymLinSystem.cpp src/LinearRegression.cpp main.cpp -o bin/linear_system_solver
./bin/linear_system_solver
```

## Run Project 2

### Windows PowerShell

```powershell
cd project2-ecommerce
g++ -std=c++17 src\Product.cpp src\Cart.cpp src\Order.cpp src\User.cpp src\ProductManager.cpp src\FileManager.cpp src\RecommendationEngine.cpp src\Statistics.cpp main.cpp -I include -o project2.exe
.\project2.exe
```

### Git Bash / Linux / macOS

```bash
cd project2-ecommerce
g++ -std=c++17 src/Product.cpp src/Cart.cpp src/Order.cpp src/User.cpp src/ProductManager.cpp src/FileManager.cpp src/RecommendationEngine.cpp src/Statistics.cpp main.cpp -I include -o project2
./project2
```

## Notes

* Project 1 and Project 2 are independent programs.
* Each project has its own `main.cpp`.
* Data files are stored inside each project's `data/` folder.
* Compiled `.exe` files do not need to be submitted.
