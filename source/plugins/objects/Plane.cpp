/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Plane.cpp
*/

// Headers
#include "Plane.hpp"

// Libraries
#include <memory>

// Functions

// extern "C"
// {
//     std::unique_ptr<RayTracer::IObjects3D> createPrimitive(void)
//     {
//         return std::make_unique<RayTracer::Plane>();
//     }
// }

// Constructors
RayTracer::Plane::Plane()
{
    this->_angle = RayTracer::Math::Point3D();
    this->_axis = RayTracer::Math::NONE;
    this->_position = 0;
}

RayTracer::Plane::Plane(Color color, RayTracer::Math::Axis axis, Math::Point3D angle, double position)
{
    this->_color = color;
    this->_angle = angle;
    this->_axis = axis;
    this->_position = position;
}

// Destructors
RayTracer::Plane::~Plane()
{
}

// Getters
RayTracer::Color RayTracer::Plane::getColor(void) const
{
    return this->_color;
}

RayTracer::Math::Point3D RayTracer::Plane::angle(void) const
{
    return this->_angle;
}

RayTracer::Math::Axis RayTracer::Plane::axis(void) const
{
    return this->_axis;
}

double RayTracer::Plane::position(void) const
{
    return this->_position;
}

// Methods
RayTracer::Math::Vector3D RayTracer::Plane::normalAt(const RayTracer::Math::Point3D &point[[maybe_unused]]) const
{
    if (this->_axis == RayTracer::Math::Axis::Z)
        return {0, 0, 1};
    else if (this->_axis == RayTracer::Math::Axis::Y)
        return {0, -1, 0};
    else if (this->_axis == RayTracer::Math::Axis::X)
        return {1, 0, 0};
    else
        return {0, 0, 0};
}

double RayTracer::Plane::getHitDistance(const RayTracer::Ray &ray) const
{
    if (this->_axis == RayTracer::Math::Axis::NONE)
        return INFINITY;

    if (this->_axis == RayTracer::Math::Axis::Z) {
        double dz = ray.getDirection().getZ();
        if (std::abs(dz) < 1e-6)
            return INFINITY;
        double t = (this->_position - ray.getOrigin().getZ()) / dz;
        if (t < 0)
            return INFINITY;
        return t;
    }

    if (this->_axis == RayTracer::Math::Axis::Y) {
        double dy = ray.getDirection().getY();
        if (std::abs(dy) < 1e-6)
            return INFINITY;
        double t = (this->_position - ray.getOrigin().getY()) / dy;
        if (t < 0)
            return INFINITY;
        return t;
    }

    if (this->_axis == RayTracer::Math::Axis::X) {
        double dx = ray.getDirection().getX();
        if (std::abs(dx) < 1e-6)
            return INFINITY;
        double t = (this->_position - ray.getOrigin().getX()) / dx;
        if (t < 0)
            return INFINITY;
        return t;
    }

    return INFINITY;
}
