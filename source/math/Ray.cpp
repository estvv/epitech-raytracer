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
}

RayTracer::Ray::Ray(RayTracer::Math::Point3D origin, RayTracer::Math::Vector3D direction)
{
    this->_origin = origin;
    this->_direction = direction;
}

// Destructors
RayTracer::Ray::~Ray()
{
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
