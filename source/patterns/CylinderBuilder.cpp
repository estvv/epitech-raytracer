/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CylinderBuilder
*/

#include "CylinderBuilder.hpp"

// Constructors
RayTracer::CylinderBuilder::CylinderBuilder()
{
}

// Methods
RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::setCenter(const RayTracer::Math::Point3D &origin)
{
    this->_origin = origin;
    return *this;
}

RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::setRadius(double radius)
{
    this->_radius = radius;
    return *this;
}

RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::setHeight(double height)
{
    this->_height = height;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::IObjects3D> RayTracer::CylinderBuilder::build(void)
{
    return  std::make_shared<RayTracer::Cylinder>(this->_origin, this->_radius, this->_height);
}
