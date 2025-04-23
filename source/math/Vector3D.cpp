/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

// Headers
#include "Vector3D.hpp"

// Constructors
RayTracer::Math::Vector3D::Vector3D()
{
    this->_x = 0;
    this->_y = 0;
    this->_z = 0;
}

RayTracer::Math::Vector3D::Vector3D(double x, double y, double z)
{
    this->_x = x;
    this->_y = y;
    this->_z = z;
}

// Destructors
RayTracer::Math::Vector3D::~Vector3D()
{
}

// Operators
RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator+(const RayTracer::Math::Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x + vector._x, this->_y + vector._y, this->_z + vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator+=(const RayTracer::Math::Vector3D &vector)
{
    this->_x += vector._x;
    this->_y += vector._y;
    this->_z += vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator-(const RayTracer::Math::Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x - vector._x, this->_y - vector._y, this->_z - vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator-=(const RayTracer::Math::Vector3D &vector)
{
    this->_x -= vector._x;
    this->_y -= vector._y;
    this->_z -= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator*(const RayTracer::Math::Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x * vector._x, this->_y * vector._y, this->_z * vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator*=(const RayTracer::Math::Vector3D &vector)
{
    this->_x *= vector._x;
    this->_y *= vector._y;
    this->_z *= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator*(const double &value) const
{
    return RayTracer::Math::Vector3D(this->_x * value, this->_y * value, this->_z * value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator*=(const double &value)
{
    this->_x *= value;
    this->_y *= value;
    this->_z *= value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator/(const double &value) const
{
    return RayTracer::Math::Vector3D(this->_x / value, this->_y / value, this->_z / value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator/=(const double &value)
{
    this->_x /= value;
    this->_y /= value;
    this->_z /= value;
    return *this;
}

// Getters
double RayTracer::Math::Vector3D::x(void) const
{
    return this->_x;
}

double RayTracer::Math::Vector3D::y(void) const
{
    return this->_y;
}

double RayTracer::Math::Vector3D::z(void) const
{
    return this->_z;
}

// Methods
double RayTracer::Math::Vector3D::length(void) const
{
    return abs(sqrt(pow(this->_x, 2) + pow(this->_y, 2) + pow(this->_z, 2)));
}

double RayTracer::Math::Vector3D::dot(const RayTracer::Math::Vector3D &other) const
{
    return this->_x * other._x + this->_y * other._y + this->_z * other._z;
}
