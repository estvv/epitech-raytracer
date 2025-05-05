/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

// Headers
#include "Ray.hpp"

// Functions
std::ostream &RayTracer::operator<<(std::ostream &os, const RayTracer::Ray &ray)
{
	return os << "(Ray: (Origin: " << ray.getOrigin() << "), (Direction: " << ray.getDirection() << "))";
}

// Constructors
RayTracer::Ray::Ray()
{
    this->_origin = Math::Point3D();
    this->_direction = Math::Vector3D();
    // Logger::debug("Construction of: " + Logger::coloring(toString(*this), MY_BLUE));
}

RayTracer::Ray::Ray(RayTracer::Math::Point3D origin, RayTracer::Math::Vector3D direction)
{
    this->_origin = origin;
    this->_direction = direction;
    // Logger::debug("Construction of: " + Logger::coloring(toString(*this), MY_BLUE));
}

RayTracer::Ray::Ray(const Ray &ray)
{
    this->setOrigin(ray.getOrigin());
    this->setDirection(ray.getDirection());
}

RayTracer::Ray::Ray(Ray &&ray)
{
    this->setOrigin(ray.getOrigin());
    this->setDirection(ray.getDirection());
}

// Destructors
RayTracer::Ray::~Ray()
{
}

// Operators
RayTracer::Ray &RayTracer::Ray::operator=(const RayTracer::Ray &ray)
{
    this->setOrigin(ray.getOrigin());
    this->setDirection(ray.getDirection());
    return *this;
}

RayTracer::Ray &RayTracer::Ray::operator=(RayTracer::Ray &&ray)
{
    this->setOrigin(ray.getOrigin());
    this->setDirection(ray.getDirection());
    return *this;
}

bool RayTracer::Ray::operator==(const RayTracer::Ray &ray) const
{
    return this->getOrigin() == ray.getOrigin() && this->getDirection() == ray.getDirection();
}

bool RayTracer::Ray::operator!=(const RayTracer::Ray &ray) const
{
    return this->getOrigin() != ray.getOrigin() || this->getDirection() != ray.getDirection();
}

// Getters
RayTracer::Math::Point3D RayTracer::Ray::getOrigin(void) const
{
    return this->_origin;
}

RayTracer::Math::Vector3D RayTracer::Ray::getDirection(void) const
{
    return this->_direction;
}

// Setters
void RayTracer::Ray::setOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
}

void RayTracer::Ray::setDirection(const Math::Vector3D &direction)
{
    this->_direction = direction;
}
