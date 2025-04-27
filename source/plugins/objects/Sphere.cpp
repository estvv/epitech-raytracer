/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

// Headers
#include "Sphere.hpp"

// Libraries
#include <memory>

// Functions
/*extern "C"
{
    std::unique_ptr<RayTracer::IObjects3D> createPrimitive(void)
    {
        return std::make_unique<RayTracer::Sphere>();
    }
}*/

// Constructors
RayTracer::Sphere::Sphere()
{
    this->_center = RayTracer::Math::Point3D();
    this->_radius = 0;
}

RayTracer::Sphere::Sphere(RayTracer::Math::Point3D center, double radius)
{
    this->_center = center;
    this->_radius = radius;
}

// Destructors
RayTracer::Sphere::~Sphere()
{
}

// Getters
RayTracer::Math::Point3D RayTracer::Sphere::center(void) const
{
    return this->_center;
}

double RayTracer::Sphere::radius(void) const
{
    return this->_radius;
}

// Methods
bool RayTracer::Sphere::hits(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D oc = ray.origin() - this->center();
    RayTracer::Math::Vector3D d = ray.direction();
    double a = d.dot(d);
    double b = 2 * oc.dot(d);
    double c = oc.dot(oc) - this->radius() * this->radius();
    double discriminant = b * b - 4 * a * c;

    return discriminant >= 0;
}
