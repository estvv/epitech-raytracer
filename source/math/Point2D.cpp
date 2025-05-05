/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point2D
*/

// Headers
#include "Point2D.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Math::Point2D &point)
{
	return os << "(Point2D: " << point.getX() << ", " << point.getY() << ")";
}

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

RayTracer::Math::Point2D::Point2D(const Point2D &point)
{
    this->_x = point._x;
    this->_y = point._y;
}

RayTracer::Math::Point2D::Point2D(Point2D &&point)
{
    this->_x = point._x;
    this->_y = point._y;
}

// Destructors
RayTracer::Math::Point2D::~Point2D()
{
}

// Operators
RayTracer::Math::Point2D &RayTracer::Math::Point2D::operator=(const Point2D &point)
{
    this->_x = point._x;
    this->_y = point._y;
    return *this;
}

RayTracer::Math::Point2D &RayTracer::Math::Point2D::operator=(Point2D &&point)
{
    this->_x = point._x;
    this->_y = point._y;
    return *this;
}

bool RayTracer::Math::Point2D::operator==(const Point2D &point) const
{
    return this->_x == point._x && this->_y == point._y;
}

bool RayTracer::Math::Point2D::operator!=(const Point2D &point) const
{
    return this->_x != point._x || this->_y != point._y;
}

// Getters
double RayTracer::Math::Point2D::getX(void) const
{
    return this->_x;
}

double RayTracer::Math::Point2D::getY(void) const
{
    return this->_y;
}

// Setters
void RayTracer::Math::Point2D::setX(const double &x)
{
    this->_x = x;
}

void RayTracer::Math::Point2D::setY(const double &y)
{
    this->_y = y;
}
