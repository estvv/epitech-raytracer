/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** PlaneBuilder.cpp
*/

#include "PlaneBuilder.hpp"

// Constructors
RayTracer::PlaneBuilder::PlaneBuilder()
{
}

// Methods
RayTracer::PlaneBuilder &RayTracer::PlaneBuilder::addColor(const Color &color)
{
    this->_color = color;
    return *this;
}

RayTracer::PlaneBuilder &RayTracer::PlaneBuilder::addAxis(Math::Axis axis)
{
    this->_axis = axis;
    return *this;
}

RayTracer::PlaneBuilder &RayTracer::PlaneBuilder::addAngle(Math::Point3D angle)
{
    this->_angle = angle;
    return *this;
}

RayTracer::PlaneBuilder &RayTracer::PlaneBuilder::addPostion(double position)
{
    this->_position = position;
    return *this;
}

std::shared_ptr<RayTracer::IPrimitives> RayTracer::PlaneBuilder::build(void)
{
    return std::make_shared<RayTracer::Plane>(this->_color, this->_axis, this->_angle, this->_position);
}
