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
// extern "C"
// {
//     std::shared_ptr<RayTracer::IPrimitives> createPrimitive(void)
//     {
//         return std::make_shared<RayTracer::Sphere>();
//     }
// }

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

// Setters
void RayTracer::Sphere::setCenter(Math::Point3D center)
{
    this->_center = center;
}

void RayTracer::Sphere::setRadius(double radius)
{
    this->_radius = radius;
}

void RayTracer::Sphere::setColor(Color color)
{
    this->_color = color;
}

// Methods
RayTracer::Math::Vector3D RayTracer::Sphere::normalAt(const RayTracer::Math::Point3D &point) const
{
    return (point - this->_center).normalized();
}

double RayTracer::Sphere::getHitDistance(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D oc = ray.getOrigin() - this->_center;
    double a = ray.getDirection().dot(ray.getDirection());
    double b = 2.0 * oc.dot(ray.getDirection());
    double c = oc.dot(oc) - this->_radius * this->_radius;
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return INFINITY;
    } else {
        double sqrtDiscriminant = std::sqrt(discriminant);
        double t1 = (-b - sqrtDiscriminant) / (2.0 * a);
        double t2 = (-b + sqrtDiscriminant) / (2.0 * a);

        if (t1 > EPSILON)
            return t1;
        if (t2 > EPSILON)
            return t2;
        return INFINITY;
    }
}
