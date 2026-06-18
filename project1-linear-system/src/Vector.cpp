#include "../include/Vector.hpp"
#include <iomanip>

Vector::Vector() : mSize(0), mData(nullptr)
{
}

Vector::Vector(int size) : mSize(size)
{
    assert(size > 0);
    mData = new double[mSize];
    for (int i = 0; i < mSize; i++)
    {
        mData[i] = 0.0;
    }
}

Vector::Vector(const Vector& otherVector)
    : mSize(otherVector.mSize)
{
    if (mSize > 0)
    {
        mData = new double[mSize];
        for (int i = 0; i < mSize; i++)
        {
            mData[i] = otherVector.mData[i];
        }
    }
    else
    {
        mData = nullptr;
    }
}

Vector::~Vector()
{
    delete[] mData;
}

Vector& Vector::operator=(const Vector& otherVector)
{
    if (this == &otherVector)
    {
        return *this;
    }

    delete[] mData;

    mSize = otherVector.mSize;
    if (mSize > 0)
    {
        mData = new double[mSize];
        for (int i = 0; i < mSize; i++)
        {
            mData[i] = otherVector.mData[i];
        }
    }
    else
    {
        mData = nullptr;
    }

    return *this;
}

Vector Vector::operator+() const
{
    return Vector(*this);
}

Vector Vector::operator-() const
{
    Vector result(mSize);
    for (int i = 0; i < mSize; i++)
    {
        result.mData[i] = -mData[i];
    }
    return result;
}

Vector Vector::operator+(const Vector& otherVector) const
{
    assert(mSize == otherVector.mSize);
    Vector result(mSize);
    for (int i = 0; i < mSize; i++)
    {
        result.mData[i] = mData[i] + otherVector.mData[i];
    }
    return result;
}

Vector Vector::operator-(const Vector& otherVector) const
{
    assert(mSize == otherVector.mSize);
    Vector result(mSize);
    for (int i = 0; i < mSize; i++)
    {
        result.mData[i] = mData[i] - otherVector.mData[i];
    }
    return result;
}

double Vector::operator*(const Vector& otherVector) const
{
    assert(mSize == otherVector.mSize);
    double sum = 0.0;
    for (int i = 0; i < mSize; i++)
    {
        sum += mData[i] * otherVector.mData[i];
    }
    return sum;
}

Vector Vector::operator*(double scalar) const
{
    Vector result(mSize);
    for (int i = 0; i < mSize; i++)
    {
        result.mData[i] = mData[i] * scalar;
    }
    return result;
}

Vector Vector::operator/(double scalar) const
{
    assert(scalar != 0.0);
    Vector result(mSize);
    for (int i = 0; i < mSize; i++)
    {
        result.mData[i] = mData[i] / scalar;
    }
    return result;
}

Vector operator*(double scalar, const Vector& vector)
{
    return vector * scalar;
}

Vector& Vector::operator+=(const Vector& otherVector)
{
    assert(mSize == otherVector.mSize);
    for (int i = 0; i < mSize; i++)
    {
        mData[i] += otherVector.mData[i];
    }
    return *this;
}

Vector& Vector::operator-=(const Vector& otherVector)
{
    assert(mSize == otherVector.mSize);
    for (int i = 0; i < mSize; i++)
    {
        mData[i] -= otherVector.mData[i];
    }
    return *this;
}

Vector& Vector::operator*=(double scalar)
{
    for (int i = 0; i < mSize; i++)
    {
        mData[i] *= scalar;
    }
    return *this;
}

Vector& Vector::operator/=(double scalar)
{
    assert(scalar != 0.0);
    for (int i = 0; i < mSize; i++)
    {
        mData[i] /= scalar;
    }
    return *this;
}

double& Vector::operator[](int index)
{
    assert(index >= 0 && index < mSize);
    return mData[index];
}

double Vector::operator[](int index) const
{
    assert(index >= 0 && index < mSize);
    return mData[index];
}

double& Vector::operator()(int index)
{
    assert(index >= 1 && index <= mSize);
    return mData[index - 1];
}

double Vector::operator()(int index) const
{
    assert(index >= 1 && index <= mSize);
    return mData[index - 1];
}

int Vector::GetSize() const
{
    return mSize;
}

double Vector::GetNorm() const
{
    double sum = 0.0;
    for (int i = 0; i < mSize; i++)
    {
        sum += mData[i] * mData[i];
    }
    return std::sqrt(sum);
}

void Vector::Print() const
{
    std::cout << "Vector (size = " << mSize << "):" << std::endl;
    for (int i = 0; i < mSize; i++)
    {
        std::cout << std::setw(12) << std::setprecision(6) << mData[i];
    }
    std::cout << std::endl;
}
