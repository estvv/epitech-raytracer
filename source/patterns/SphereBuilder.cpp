/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SphereBuilder
*/

#include "SphereBuilder.hpp"

// Constructors
RayTracer::SphereBuilder::SphereBuilder()
{
}

// Methods
RayTracer::SphereBuilder &RayTracer::SphereBuilder::addColor(const Color &color)
{
    this->_color = color;
    return *this;
}

RayTracer::SphereBuilder &RayTracer::SphereBuilder::addCenter(const RayTracer::Math::Point3D &origin)
{
    this->_origin = origin;
    return *this;
}

RayTracer::SphereBuilder &RayTracer::SphereBuilder::addRadius(double radius)
{
    this->_radius = radius;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::IObjects3D> RayTracer::SphereBuilder::build(void)
{
    return  std::make_shared<RayTracer::Sphere>(this->_color, this->_radius, this->_origin);
}
