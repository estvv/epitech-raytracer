/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Primitive
*/

#include "Primitive.hpp"

// Constructors
RayTracer::Primitive::Primitive(const std::shared_ptr<PluginsLoader> &loader, const std::shared_ptr<IPrimitives> &primitive)
{
    this->_loader = loader;
    this->_primitive = primitive;
}

// Destructors
RayTracer::Primitive::~Primitive()
{
}

// Operators
RayTracer::Primitive::operator bool(void) const
{
    return static_cast<bool>(_primitive);
}

RayTracer::IPrimitives *RayTracer::Primitive::operator->(void) const
{
    return _primitive.get();
}

// Getters
std::shared_ptr<RayTracer::IPrimitives> RayTracer::Primitive::getPrimitive(void) const
{
    return this->_primitive;
}

std::shared_ptr<RayTracer::PluginsLoader> RayTracer::Primitive::getLoader(void) const
{
    return this->_loader;
}
