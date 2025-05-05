/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

// Headers
#include "Point3D.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::Point3D &point)
{
	return os << "(Point3D: " << point.getX() << ", " << point.getY() << ", " << point.getY() << ")";
}

// Constructors
RayTracer::Math::Point3D::Point3D()
{
    this->_x = 0;
    this->_y = 0;
    this->_z = 0;
}

RayTracer::Math::Point3D::Point3D(double x, double y, double z)
{
    this->_x = x;
    this->_y = y;
    this->_z = z;
}

RayTracer::Math::Point3D::Point3D(const Point3D &point)
{
    this->_x = point._x;
    this->_y = point._y;
    this->_z = point._z;
}

RayTracer::Math::Point3D::Point3D(Point3D &&point)
{
    this->_x = point._x;
    this->_y = point._y;
    this->_z = point._z;
}

// Destructors
RayTracer::Math::Point3D::~Point3D()
{
}

// Operators
RayTracer::Math::Point3D &RayTracer::Math::Point3D::operator=(const Point3D &point)
{
    this->_x = point._x;
    this->_y = point._y;
    this->_z = point._z;
    return *this;
}

RayTracer::Math::Point3D &RayTracer::Math::Point3D::operator=(Point3D &&point)
{
    this->_x = point._x;
    this->_y = point._y;
    this->_z = point._z;
    return *this;
}

bool RayTracer::Math::Point3D::operator==(const Point3D &point) const
{
    return this->_x == point._x && this->_y == point._y && this->_z == point._z;
}

bool RayTracer::Math::Point3D::operator!=(const Point3D &point) const
{
    return this->_x != point._x || this->_y != point._y || this->_z != point._z;
}

RayTracer::Math::Vector3D RayTracer::Math::Point3D::operator+(const Point3D &point) const
{
    return Vector3D(this->_x + point.getX(), this->_y + point.getY(), this->_z + point.getZ());
}

RayTracer::Math::Vector3D RayTracer::Math::Point3D::operator-(const Point3D &point) const
{
    return Vector3D(this->_x - point.getX(), this->_y - point.getY(), this->_z - point.getZ());
}

RayTracer::Math::Point3D RayTracer::Math::Point3D::operator+(const Vector3D &vector) const
{
    return Point3D(this->_x + vector.getX(), this->_y + vector.getY(), this->_z + vector.getZ());
}

RayTracer::Math::Point3D RayTracer::Math::Point3D::operator-(const Vector3D &vector) const
{
    return Point3D(this->_x - vector.getX(), this->_y - vector.getY(), this->_z - vector.getZ());
}

// Getters
double RayTracer::Math::Point3D::getX(void) const
{
    return this->_x;
}

double RayTracer::Math::Point3D::getY(void) const
{
    return this->_y;
}

double RayTracer::Math::Point3D::getZ(void) const
{
    return this->_z;
}

// Setters
void RayTracer::Math::Point3D::setX(const double &x)
{
    this->_x = x;
}

void RayTracer::Math::Point3D::setY(const double &y)
{
    this->_y = y;
}

void RayTracer::Math::Point3D::setZ(const double &z)
{
    this->_z = z;
}
