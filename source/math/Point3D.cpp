/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

// Headers
#include "Point3D.hpp"

// Constructors
math::Point3D::Point3D()
{
    this->_x = 0;
    this->_y = 0;
    this->_z = 0;
}

math::Point3D::Point3D(double x, double y, double z)
{
    this->_x = x;
    this->_y = y;
    this->_z = z;
}

// Destructors
math::Point3D::~Point3D()
{
}

// Operators
math::Point3D math::Point3D::operator+(const math::Vector3D &vector) const
{
    return Point3D(this->_x + vector.x(), this->_y + vector.y(), this->_z + vector.z());
}

math::Vector3D math::Point3D::operator+(const math::Point3D &point) const
{
    return Vector3D(this->_x + point.x(), this->_y + point.y(), this->_z + point.z());
}

math::Point3D math::Point3D::operator-(const math::Vector3D &vector) const
{
    return Point3D(this->_x - vector.x(), this->_y - vector.y(), this->_z - vector.z());
}

math::Vector3D math::Point3D::operator-(const math::Point3D &point) const
{
    return Vector3D(this->_x - point.x(), this->_y - point.y(), this->_z - point.z());
}

// Getters
double math::Point3D::x(void) const
{
    return this->_x;
}

double math::Point3D::y(void) const
{
    return this->_y;
}

double math::Point3D::z(void) const
{
    return this->_z;
}
