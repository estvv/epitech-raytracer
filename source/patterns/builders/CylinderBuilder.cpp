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
RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::addColor(const Color &color)
{
    this->_color = color;
    return *this;
}

RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::addCenter(const RayTracer::Math::Point3D &origin)
{
    this->_origin = origin;
    return *this;
}

RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::addRadius(double radius)
{
    this->_radius = radius;
    return *this;
}

RayTracer::CylinderBuilder &RayTracer::CylinderBuilder::addHeight(double height)
{
    this->_height = height;
    return *this;
}

// Builder
std::shared_ptr<RayTracer::IPrimitives> RayTracer::CylinderBuilder::build(void)
{
    return  std::make_shared<RayTracer::Cylinder>(this->_color, this->_radius, this->_height, this->_origin);
}
