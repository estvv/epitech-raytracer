/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

// Headers
#include "Rectangle3D.hpp"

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

// Methods
RayTracer::Math::Point3D RayTracer::Math::Rectangle3D::pointAt(double u, double v)
{
    return this->_origin + this->_left * u + this->_bottom * v;
}
