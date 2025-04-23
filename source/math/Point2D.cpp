/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point2D
*/

#include "Point2D.hpp"

// Constructors
RayTracer::Math::Point2D::Point2D()
{
    this->_x = 0;
    this->_y = 0;
}

RayTracer::Math::Point2D::Point2D(double x, double y)
{
    this->_x = x;
    this->_y = y;
}

// Destructors
RayTracer::Math::Point2D::~Point2D()
{
}

// Getters
double RayTracer::Math::Point2D::x(void) const
{
    return this->_x;
}

double RayTracer::Math::Point2D::y(void) const
{
    return this->_y;
}
