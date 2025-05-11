/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Hit
*/

#include "Hit.hpp"

// Constructors
RayTracer::Hit::Hit()
{
    this->_distance = 0;
    this->_point = Math::Point3D();
    this->_normal = Math::Vector3D();
    this->_primitive = nullptr;
    this->_material = nullptr;
}

RayTracer::Hit::Hit(double distance, const Math::Point3D &point, const Math::Vector3D &normal, const std::shared_ptr<IPrimitives> &prim, const std::shared_ptr<Material> &mat)
{
    this->_distance = distance;
    this->_point = point;
    this->_normal = normal;
    this->_primitive = prim;
    this->_material = mat;
}

RayTracer::Hit::Hit(const Hit &hit)
{
    this->_distance = hit._distance;
    this->_point = hit._point;
    this->_normal = hit._normal;
    this->_primitive = hit._primitive;
    this->_material = hit._material;
}

RayTracer::Hit::Hit(Hit &&hit)
{
    this->_distance = hit._distance;
    this->_point = hit._point;
    this->_normal = hit._normal;
    this->_primitive = hit._primitive;
    this->_material = hit._material;
}

// Destructors
RayTracer::Hit::~Hit()
{
}

// Operators
RayTracer::Hit &RayTracer::Hit::operator=(const Hit &hit)
{
    this->_distance = hit._distance;
    this->_point = hit._point;
    this->_normal = hit._normal;
    this->_primitive = hit._primitive;
    this->_material = hit._material;
    return *this;
}

RayTracer::Hit &RayTracer::Hit::operator=(Hit &&hit)
{
    this->_distance = hit._distance;
    this->_point = hit._point;
    this->_normal = hit._normal;
    this->_primitive = hit._primitive;
    this->_material = hit._material;
    return *this;
}

bool RayTracer::Hit::operator==(const Hit &hit) const
{
    return (this->_distance == hit._distance &&
            this->_point == hit._point &&
            this->_normal == hit._normal &&
            this->_primitive == hit._primitive &&
            this->_material == hit._material);
}

bool RayTracer::Hit::operator!=(const Hit &hit) const
{
    return !(*this == hit);
}

// Getters
double RayTracer::Hit::getDistance(void) const
{
    return this->_distance;
}

const RayTracer::Math::Point3D &RayTracer::Hit::getPoint(void) const
{
    return this->_point;
}

const RayTracer::Math::Vector3D &RayTracer::Hit::getNormal(void) const
{
    return this->_normal;
}

const std::shared_ptr<RayTracer::IPrimitives> &RayTracer::Hit::getPrimitive(void) const
{
    return this->_primitive;
}

const std::shared_ptr<RayTracer::Material> &RayTracer::Hit::getMaterial(void) const
{
    return this->_material;
}
