/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

// Headers
#include "Light.hpp"

// Constructors
RayTracer::Light::Light(const std::shared_ptr<PluginsManager> &loader, const std::shared_ptr<ILights> &light)
{
    this->_loader = loader;
    this->_light = light;
}

// Destructors
RayTracer::Light::~Light()
{
}

// Operators
RayTracer::Light::operator bool(void) const
{
    return static_cast<bool>(this->_light);
}

// Getters
std::shared_ptr<RayTracer::ILights> RayTracer::Light::getLight(void) const
{
    return this->_light;
}

std::shared_ptr<RayTracer::PluginsManager> RayTracer::Light::getLoader(void) const
{
    return this->_loader;
}
