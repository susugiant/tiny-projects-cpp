# Tiny Projects C++

This repository contains two separate C++ projects:

1. Project 1: Linear System
2. Project 2: Smart E-Commerce System with Recommendation Engine

## Project Structure

```text
tiny-projects-cpp/
├── project1-linear-system/
│   ├── include/
│   ├── src/
│   ├── data/
│   └── main.cpp
│
└── project2-ecommerce/
    ├── include/
    ├── src/
    ├── data/
    └── main.cpp
```

## Run Project 1

If there is only `main.cpp`:

```bash
cd project1-linear-system
g++ main.cpp -I include -o project1.exe
./project1.exe
```

After adding `.cpp` files inside `src/`:

```bash
cd project1-linear-system
g++ src/*.cpp main.cpp -I include -o project1.exe
./project1.exe
```

## Run Project 2

If there is only `main.cpp`:

```bash
cd project2-ecommerce
g++ main.cpp -I include -o project2.exe
./project2.exe
```

After adding `.cpp` files inside `src/`:

```bash
cd project2-ecommerce
g++ src/*.cpp main.cpp -I include -o project2.exe
./project2.exe
```