/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ModelInfos
*/

#include "ModelInfos.hpp"

RayTracer::ModelInfos::ModelInfos(const Math::Point3D &hitPoint, const Math::Vector3D &normal, const Math::Vector3D &viewDir, const Math::Vector3D &lightDir, const Color &base, double ambient, bool inShadow)
{
    this->_hitPoint = hitPoint;
    this->_normal = normal;
    this->_viewDir = viewDir;
    this->_lightDir = lightDir;
    this->_base = base;
    this->_ambient = ambient;
    this->_inShadow = inShadow;
}

// Getters
const RayTracer::Math::Point3D &RayTracer::ModelInfos::getHitPoint(void) const
{
    return this->_hitPoint;
}

const RayTracer::Math::Vector3D &RayTracer::ModelInfos::getNormal(void) const
{
    return this->_normal;
}

const RayTracer::Math::Vector3D &RayTracer::ModelInfos::getViewDir(void) const
{
    return this->_viewDir;
}

const RayTracer::Math::Vector3D &RayTracer::ModelInfos::getLightDir(void) const
{
    return this->_lightDir;
}

const RayTracer::Color &RayTracer::ModelInfos::getBaseColor(void) const
{
    return this->_base;
}

double RayTracer::ModelInfos::getAmbient(void) const
{
    return this->_ambient;
}

bool  RayTracer::ModelInfos::getInShadow(void) const
{
    return this->_inShadow;
}
