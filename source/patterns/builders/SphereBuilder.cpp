/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SphereBuilder
*/

#include "SphereBuilder.hpp"

// Methods
RayTracer::SphereBuilder &RayTracer::SphereBuilder::addColor(const Color &color)
{
    this->_color = color;
    return *this;
}

RayTracer::SphereBuilder &RayTracer::SphereBuilder::addCenter(const RayTracer::Math::Point3D &center)
{
    this->_center = center;
    return *this;
}

RayTracer::SphereBuilder &RayTracer::SphereBuilder::addRadius(double radius)
{
    this->_radius = radius;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::IPrimitives> RayTracer::SphereBuilder::build(void)
{
    std::shared_ptr<Sphere> sphere = std::dynamic_pointer_cast<Sphere>(this->_factory.createObject("sphere"));

    sphere->setCenter(this->_center);
    sphere->setColor(this->_color);
    sphere->setRadius(this->_radius);
    return sphere;
}
