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

RayTracer::Ray::Ray(math::Point3D origin, math::Vector3D direction)
{
    this->_origin = origin;
    this->_direction = direction;
}

// Destructors
RayTracer::Ray::~Ray()
{
}

// Getters
math::Point3D RayTracer::Ray::origin(void) const
{
    return this->_origin;
}

math::Vector3D RayTracer::Ray::direction(void) const
{
    return this->_direction;
}
