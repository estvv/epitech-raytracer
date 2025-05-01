/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Directional
*/

// Headers
#include "Directional.hpp"

// Functions
// extern "C"
// {
//     std::shared_ptr<RayTracer::ILights> createLight(void)
//     {
//         return std::make_shared<RayTracer::Directional>();
//     }
// }

// Constructors
RayTracer::Directional::Directional()
{
    this->_origin = Math::Point3D();
    this->_color = Color(255, 255, 255);
}

RayTracer::Directional::Directional(Math::Point3D origin, Color color)
{
    this->_origin = origin;
    this->_color = color;
}

RayTracer::Directional::Directional(const Directional &light)
{
    this->_origin = light._origin;
    this->_color = light._color;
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

// Getters
RayTracer::Math::Point3D RayTracer::Directional::getOrigin(void) const
{
    return this->_origin;
}

RayTracer::Color RayTracer::Directional::getColor(void) const
{
    return this->_color;
}
