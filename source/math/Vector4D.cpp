/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Vector4D.cpp
*/



// Headers
#include "Vector4D.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::Vector4D &vector)
{
	return os << "(Vector4D: " << vector.getX() << ", " << vector.getY() << ", " << vector.getZ() << ", " << vector.getW() <<")";
}

// Constructors
RayTracer::Math::Vector4D::Vector4D()
{
    this->_x = 0;
    this->_y = 0;
    this->_z = 0;
    this->_w = 0;
}

RayTracer::Math::Vector4D::Vector4D(double x, double y, double z, double w)
{
    this->_x = x;
    this->_y = y;
    this->_z = z;
    this->_w = w;
}

RayTracer::Math::Vector4D::Vector4D(const Vector4D &vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    this->_w = vector._w;
}

RayTracer::Math::Vector4D::Vector4D(Vector4D &&vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    this->_w = vector._w;
}

// Destructors
RayTracer::Math::Vector4D::~Vector4D()
{
}

// Operators
RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator=(const Vector4D &vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    this->_w = vector._w;
    return *this;
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator=(Vector4D &&vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    this->_w = vector._w;
    return *this;
}

bool RayTracer::Math::Vector4D::operator==(const Vector4D &vector) const
{
    return this->_x == vector._x && this->_y == vector._y && this->_z == vector._z && this->_w == vector._w;
}

bool RayTracer::Math::Vector4D::operator!=(const Vector4D &vector) const
{
    return this->_x != vector._x || this->_y != vector._y || this->_z != vector._z || this->_w != vector._w;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator+(const Vector4D &vector) const
{
    return RayTracer::Math::Vector4D(this->_x + vector._x, this->_y + vector._y, this->_z + vector._z, this->_w + vector._w);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator+=(const Vector4D &vector)
{
    this->_x += vector._x;
    this->_y += vector._y;
    this->_z += vector._z;
    this->_w += vector._w;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator-(const Vector4D &vector) const
{
    return RayTracer::Math::Vector4D(this->_x - vector._x, this->_y - vector._y, this->_z - vector._z, this->_w - vector._w);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator-=(const Vector4D &vector)
{
    this->_x -= vector._x;
    this->_y -= vector._y;
    this->_z -= vector._z;
    this->_w -= vector._w;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator*(const Vector4D &vector) const
{
    return RayTracer::Math::Vector4D(this->_x * vector._x, this->_y * vector._y, this->_z * vector._z, this->_w * vector._w);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator*=(const Vector4D &vector)
{
    this->_x *= vector._x;
    this->_y *= vector._y;
    this->_z *= vector._z;
    this->_w *= vector._w;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator/(const Vector4D &vector) const
{
    return RayTracer::Math::Vector4D(this->_x / vector._x, this->_y / vector._y, this->_z / vector._z, this->_w / vector._w);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator/=(const Vector4D &vector)
{
    this->_x /= vector._x;
    this->_y /= vector._y;
    this->_z /= vector._z;
    this->_w /= vector._w;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator+(double value) const
{
    return RayTracer::Math::Vector4D(this->_x + value, this->_y + value, this->_z + value, this->_w + value);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator+=(double value)
{
    this->_x += value;
    this->_y += value;
    this->_z += value;
    this->_w += value;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator-(double value) const
{
    return RayTracer::Math::Vector4D(this->_x - value, this->_y - value, this->_z - value, this->_w - value);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator-=(double value)
{
    this->_x -= value;
    this->_y -= value;
    this->_z -= value;
    this->_w -= value;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator*(double value) const
{
    return RayTracer::Math::Vector4D(this->_x * value, this->_y * value, this->_z * value, this->_w * value);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator*=(double value)
{
    this->_x *= value;
    this->_y *= value;
    this->_z *= value;
    this->_w *= value;
    return *this;
}

RayTracer::Math::Vector4D RayTracer::Math::Vector4D::operator/(double value) const
{
    return RayTracer::Math::Vector4D(this->_x / value, this->_y / value, this->_z / value, this->_w / value);
}

RayTracer::Math::Vector4D &RayTracer::Math::Vector4D::operator/=(double value)
{
    this->_x /= value;
    this->_y /= value;
    this->_z /= value;
    this->_w /= value;
    return *this;
}

double &RayTracer::Math::Vector4D::operator[](int index)
{
    if (index == 0) return this->_x;
    if (index == 1) return this->_y;
    if (index == 2) return this->_z;
    if (index == 3) return this->_w;
    throw std::out_of_range("Index out of range for Vector4D");
}


// Getters
double RayTracer::Math::Vector4D::getX(void) const
{
    return this->_x;
}

double RayTracer::Math::Vector4D::getY(void) const
{
    return this->_y;
}

double RayTracer::Math::Vector4D::getZ(void) const
{
    return this->_z;
}

double RayTracer::Math::Vector4D::getW(void) const
{
    return this->_w;
}

// Setters
void RayTracer::Math::Vector4D::setX(const double &x)
{
    this->_x = x;
}

void RayTracer::Math::Vector4D::setY(const double &y)
{
    this->_y = y;
}

void RayTracer::Math::Vector4D::setZ(const double &z)
{
    this->_z = z;
}

void RayTracer::Math::Vector4D::setW(const double &w)
{
    this->_w = w;
}
