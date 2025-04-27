/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

// Headers
#include "Ray.hpp"

// Constructors
RayTracer::Ray::Ray()
{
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
