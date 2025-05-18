/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shading
*/

#include <memory>
#include "Shading.hpp"

// Constructors
RayTracer::Shading::Shading()
{
    this->_hitPoint = Math::Point3D();
    this->_normal = Math::Vector3D();
    this->_viewDir = Math::Vector3D();
    this->_lightDir = Math::Vector3D();
    this->_lightColor = Color();
    this->_baseColor = Color();
    this->_ambient = 0;
    this->_depth = 0;
    this->_inShadow = false;
    this->_selfPrim = nullptr;
}

RayTracer::Shading::Shading(const Math::Point3D &hit, const Math::Vector3D &normal, const Math::Vector3D &view, const Math::Vector3D &light, const Color &lightColor, const Color &baseColor, double ambient, double depth, bool shadow, /* double ambientOcclusion, */ const std::shared_ptr<IPrimitives> &selfPrim)
{
    this->_hitPoint = hit;
    this->_normal = normal;
    this->_viewDir = view;
    this->_lightDir = light;
    this->_lightColor = lightColor;
    this->_baseColor = baseColor;
    this->_ambient = ambient;
    this->_depth = depth;
    this->_inShadow = shadow;
    this->_selfPrim = selfPrim;
}

// Destructors
RayTracer::Shading::~Shading()
{
}

// Getters
const RayTracer::Math::Point3D &RayTracer::Shading::getHitPoint(void) const
{
    return this->_hitPoint;
}

const RayTracer::Math::Vector3D &RayTracer::Shading::getNormal(void) const
{
    return this->_normal;
}

const RayTracer::Math::Vector3D &RayTracer::Shading::getViewDir(void) const
{
    return this->_viewDir;
}

const RayTracer::Math::Vector3D &RayTracer::Shading::getLightDir(void) const
{
    return this->_lightDir;
}

const RayTracer::Color &RayTracer::Shading::getLightColor(void) const
{
    return this->_lightColor;
}

const RayTracer::Color &RayTracer::Shading::getBaseColor(void) const
{
    return this->_baseColor;
}

double RayTracer::Shading::getAmbient(void) const
{
    return this->_ambient;
}

double RayTracer::Shading::getDepth(void) const
{
    return this->_depth;
}

bool RayTracer::Shading::isInShadow(void) const
{
    return this->_inShadow;
}

const std::shared_ptr<RayTracer::IPrimitives> &RayTracer::Shading::getSelfPrim(void) const
{
    return this->_selfPrim;
}
