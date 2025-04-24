/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Directional
*/

#include "Directional.hpp"

// Constructors
RayTracer::Directional::Directional()
{
    this->_origin = Math::Point3D();
}

RayTracer::Directional::Directional(Math::Point3D origin)
{
    this->_origin = origin;
}

RayTracer::Directional::Directional(const Directional &light)
{
    this->_origin = light._origin;
}

// Destructors
RayTracer::Directional::~Directional()
{
}

// Operators
RayTracer::Directional &RayTracer::Directional::operator=(const RayTracer::Directional &light)
{
    this->_origin = light._origin;
    return *this;
}
