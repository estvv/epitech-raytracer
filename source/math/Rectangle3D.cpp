/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

// Headers
#include "Rectangle3D.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::Rectangle3D &rectangle)
{
	return os << "(Rectangle3D: (Origin: " << rectangle.getOrigin() << "), (Bottom: " << rectangle.getBottom() << "), (Left: " << rectangle.getLeft() << "))";
}

// Constructors
RayTracer::Math::Rectangle3D::Rectangle3D()
{
    this->_origin = Point3D();
    this->_bottom = Vector3D();
    this->_left = Vector3D();
}

RayTracer::Math::Rectangle3D::Rectangle3D(Point3D origin, Vector3D bottom, Vector3D left)
{
    this->_origin = origin;
    this->_bottom = bottom;
    this->_left = left;
}

RayTracer::Math::Rectangle3D::Rectangle3D(const Rectangle3D &rect)
{
    this->_origin = rect._origin;
    this->_bottom = rect._bottom;
    this->_left = rect._left;
}

RayTracer::Math::Rectangle3D::Rectangle3D(Rectangle3D &&rect)
{
    this->_origin = rect._origin;
    this->_bottom = rect._bottom;
    this->_left = rect._left;
}

// Destructors
RayTracer::Math::Rectangle3D::~Rectangle3D()
{
}

// Operators
RayTracer::Math::Rectangle3D &RayTracer::Math::Rectangle3D::operator=(const Rectangle3D &rect)
{
    this->_origin = rect._origin;
    this->_bottom = rect._bottom;
    this->_left = rect._left;
    return *this;
}

RayTracer::Math::Rectangle3D &RayTracer::Math::Rectangle3D::operator=(Rectangle3D &&rect)
{
    this->_origin = rect._origin;
    this->_bottom = rect._bottom;
    this->_left = rect._left;
    return *this;
}

bool RayTracer::Math::Rectangle3D::operator==(const Rectangle3D &rect)
{
    return this->_origin == rect._origin && this->_bottom == rect._bottom && this->_left == rect._left;
}

bool RayTracer::Math::Rectangle3D::operator!=(const Rectangle3D &rect)
{
    return this->_origin != rect._origin || this->_bottom != rect._bottom || this->_left != rect._left;
}

// Getters
RayTracer::Math::Point3D RayTracer::Math::Rectangle3D::getOrigin(void) const
{
    return this->_origin;
}

RayTracer::Math::Vector3D RayTracer::Math::Rectangle3D::getBottom(void) const
{
    return this->_bottom;
}

RayTracer::Math::Vector3D RayTracer::Math::Rectangle3D::getLeft(void) const
{
    return this->_left;
}


// Setters
void RayTracer::Math::Rectangle3D::setOrigin(const RayTracer::Math::Point3D &point)
{
    this->_origin = point;
}

void RayTracer::Math::Rectangle3D::setBottom(const RayTracer::Math::Vector3D &vector)
{
    this->_bottom = vector;
}

void RayTracer::Math::Rectangle3D::setLeft(const RayTracer::Math::Vector3D &vector)
{
    this->_left = vector;
}

// Methods
RayTracer::Math::Point3D RayTracer::Math::Rectangle3D::pointAt(double u, double v)
{
    return this->_origin + this->_bottom * u + this->_left * v;
}
