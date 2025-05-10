/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

// Headers
#include "Vector3D.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::Vector3D &vector)
{
	return os << "(Vector3D: " << vector.getX() << ", " << vector.getY() << ", " << vector.getZ() << ")";
}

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

RayTracer::Math::Vector3D::Vector3D(const Vector3D &vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
}

RayTracer::Math::Vector3D::Vector3D(Vector3D &&vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
}

// Destructors
RayTracer::Math::Vector3D::~Vector3D()
{
}

// Operators
RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator=(const Vector3D &vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    return *this;
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator=(Vector3D &&vector)
{
    this->_x = vector._x;
    this->_y = vector._y;
    this->_z = vector._z;
    return *this;
}

bool RayTracer::Math::Vector3D::operator==(const Vector3D &vector) const
{
    return this->_x == vector._x && this->_y == vector._y && this->_z == vector._z;
}

bool RayTracer::Math::Vector3D::operator!=(const Vector3D &vector) const
{
    return this->_x != vector._x || this->_y != vector._y || this->_z != vector._z;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator+(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x + vector._x, this->_y + vector._y, this->_z + vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator+=(const Vector3D &vector)
{
    this->_x += vector._x;
    this->_y += vector._y;
    this->_z += vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator-(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x - vector._x, this->_y - vector._y, this->_z - vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator-=(const Vector3D &vector)
{
    this->_x -= vector._x;
    this->_y -= vector._y;
    this->_z -= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator*(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x * vector._x, this->_y * vector._y, this->_z * vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator*=(const Vector3D &vector)
{
    this->_x *= vector._x;
    this->_y *= vector._y;
    this->_z *= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator/(const Vector3D &vector) const
{
    return RayTracer::Math::Vector3D(this->_x / vector._x, this->_y / vector._y, this->_z / vector._z);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator/=(const Vector3D &vector)
{
    this->_x /= vector._x;
    this->_y /= vector._y;
    this->_z /= vector._z;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator+(double value) const
{
    return RayTracer::Math::Vector3D(this->_x + value, this->_y + value, this->_z + value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator+=(double value)
{
    this->_x += value;
    this->_y += value;
    this->_z += value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator-(double value) const
{
    return RayTracer::Math::Vector3D(this->_x - value, this->_y - value, this->_z - value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator-=(double value)
{
    this->_x -= value;
    this->_y -= value;
    this->_z -= value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator*(double value) const
{
    return RayTracer::Math::Vector3D(this->_x * value, this->_y * value, this->_z * value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator*=(double value)
{
    this->_x *= value;
    this->_y *= value;
    this->_z *= value;
    return *this;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::operator/(double value) const
{
    return RayTracer::Math::Vector3D(this->_x / value, this->_y / value, this->_z / value);
}

RayTracer::Math::Vector3D &RayTracer::Math::Vector3D::operator/=(double value)
{
    this->_x /= value;
    this->_y /= value;
    this->_z /= value;
    return *this;
}

// Getters
double RayTracer::Math::Vector3D::getX(void) const
{
    return this->_x;
}

double RayTracer::Math::Vector3D::getY(void) const
{
    return this->_y;
}

double RayTracer::Math::Vector3D::getZ(void) const
{
    return this->_z;
}

// Methods
double RayTracer::Math::Vector3D::length(void) const
{
    return fabs(sqrt(pow(this->_x, 2) + pow(this->_y, 2) + pow(this->_z, 2)));
}

double RayTracer::Math::Vector3D::dot(const Vector3D &other) const
{
    return this->_x * other._x + this->_y * other._y + this->_z * other._z;
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::normalized(void) const
{
    double len = this->length();

    // if (len != 0)
    //     return Vector3D(this->_x / len, this->_y / len, this->_z / len);
    // return *this;

    if (len == 0)
        return Vector3D(0, 0, 0);
    return Vector3D(this->_x / len, this->_y / len, this->_z / len);
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::reflect(const Vector3D &normal) const
{
    return *this - normal * (2 * this->dot(normal));
}

RayTracer::Math::Vector3D RayTracer::Math::Vector3D::inverted(void) const
{
    return Vector3D(-this->_x, -this->_y, -this->_z);
}
