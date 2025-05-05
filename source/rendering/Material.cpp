/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Material
*/

// Headers
#include "Material.hpp"

// Constructors
RayTracer::Material::Material(const std::shared_ptr<PluginsLoader> &loader, const std::shared_ptr<IMaterials> &material)
{
    this->_loader = loader;
    this->_material = material;
}

// Destructors
RayTracer::Material::~Material()
{
}

// Operators
RayTracer::Material::operator bool(void) const
{
    return static_cast<bool>(_material);
}

RayTracer::IMaterials *RayTracer::Material::operator->(void) const
{
    return _material.get();
}

// Getters
std::shared_ptr<RayTracer::IMaterials> RayTracer::Material::getMaterial(void) const
{
    return this->_material;
}

std::shared_ptr<RayTracer::PluginsLoader> RayTracer::Material::getLoader(void) const
{
    return this->_loader;
}
