/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

// Headers
#include "Rectangle3D.hpp"

// Constructors
math::Rectangle3D::Rectangle3D(Point3D origin, Vector3D bottom, Vector3D left)
{
    this->_origin = origin;
    this->_bottom = bottom;
    this->_left = left;
}

// Destructors
math::Rectangle3D::~Rectangle3D()
{
}

// Methods
math::Point3D math::Rectangle3D::pointAt(double u, double v)
{
    return this->_origin + this->_left * u + this->_bottom * v;
}
