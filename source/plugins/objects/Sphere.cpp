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
extern "C"
{
    std::unique_ptr<RayTracer::IObjects3D> createPrimitive(void)
    {
        return std::make_unique<RayTracer::Sphere>();
    }
}

// Constructors
RayTracer::Sphere::Sphere()
{
    this->_center = RayTracer::Math::Point3D();
    this->_radius = 0;
}

RayTracer::Sphere::Sphere(Color color, double radius, Math::Point3D center)
{
    this->_color = color;
    this->_center = center;
    this->_radius = radius;
}

// Destructors
RayTracer::Sphere::~Sphere()
{
}

// Getters
RayTracer::Math::Point3D RayTracer::Sphere::getCenter(void) const
{
    return this->_center;
}

double RayTracer::Sphere::getRadius(void) const
{
    return this->_radius;
}

RayTracer::Color RayTracer::Sphere::getColor(void) const
{
    return this->_color;
}

// Methods
bool RayTracer::Sphere::hits(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D oc = ray.origin() - this->_center;
    RayTracer::Math::Vector3D d = ray.direction();
    double a = d.dot(d);
    double b = 2 * oc.dot(d);
    double c = oc.dot(oc) - this->_radius * this->_radius;
    double discriminant = b * b - 4 * a * c;

    return discriminant >= 0;
}

RayTracer::Math::Vector3D RayTracer::Sphere::normalAt(const RayTracer::Math::Point3D &point) const
{
    return (point - this->_center).normalized();
}
