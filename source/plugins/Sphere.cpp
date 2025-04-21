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
    double b = 2.0 * oc.dot(d);
    double c = oc.dot(oc) - this->radius() * this->radius();
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0.0)
        return false;

    double sqrt_discriminant = std::sqrt(discriminant);
    double t0 = (-b - sqrt_discriminant) / (2.0 * a);
    double t1 = (-b + sqrt_discriminant) / (2.0 * a);

    if (t0 > 0 || t1 > 0)
        return true;

    return false;
}
