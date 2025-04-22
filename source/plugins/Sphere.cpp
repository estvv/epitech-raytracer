/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

// Headers
#include "Sphere.hpp"

// Constructors
RayTracer::Sphere::Sphere()
{
}

RayTracer::Sphere::Sphere(math::Point3D center, double radius)
{
    this->_center = center;
    this->_radius = radius;
}

// Destructors
RayTracer::Sphere::~Sphere()
{
}

// Getters
math::Point3D RayTracer::Sphere::center(void) const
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
    math::Vector3D oc = ray.origin() - this->center();
    math::Vector3D d = ray.direction();
    double a = d.dot(d);
    double b = 2 * oc.dot(d);
    double c = oc.dot(oc) - this->radius() * this->radius();
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;

    double val = std::sqrt(discriminant);
    double v0 = (-b - val) / (2 * a);
    double v1 = (-b + val) / (2 * a);

    if (v0 > 0 || v1 > 0)
        return true;

    return false;
}
