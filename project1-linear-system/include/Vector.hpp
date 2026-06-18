#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cmath>
#include <cassert>
#include <iostream>

class Vector
{
private:
    int mSize;
    double* mData;

public:
    Vector();
    Vector(int size);
    Vector(const Vector& otherVector);
    ~Vector();

    Vector& operator=(const Vector& otherVector);

    Vector operator+() const;
    Vector operator-() const;

    Vector operator+(const Vector& otherVector) const;
    Vector operator-(const Vector& otherVector) const;
    double operator*(const Vector& otherVector) const;
    Vector operator*(double scalar) const;
    Vector operator/(double scalar) const;
    friend Vector operator*(double scalar, const Vector& vector);

    Vector& operator+=(const Vector& otherVector);
    Vector& operator-=(const Vector& otherVector);
    Vector& operator*=(double scalar);
    Vector& operator/=(double scalar);

    double& operator[](int index);  // 0-based indexing with bounds check
    double operator[](int index) const;

    double& operator()(int index);  // 1-based indexing
    double operator()(int index) const;

    int GetSize() const;
    double GetNorm() const;  // Euclidean norm
    void Print() const;
};

#endif
