/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

// Headers
#include "Cylinder.hpp"

// Libraries
#include <memory>
#include <initializer_list>
#include <iostream>

// Functions
extern "C"
{
    std::unique_ptr<RayTracer::IObjects3D> createPrimitive(void)
    {
        return std::make_unique<RayTracer::Cylinder>();
    }
}

// Constructors
RayTracer::Cylinder::Cylinder()
{
    this->_center = RayTracer::Math::Point3D();
    this->_radius = 0;
}

RayTracer::Cylinder::Cylinder(RayTracer::Math::Point3D center, double radius, double height)
{
    this->_center = center;
    this->_radius = radius;
    this->_height = height;
}

// Destructors
RayTracer::Cylinder::~Cylinder()
{
}

// Getters
RayTracer::Math::Point3D RayTracer::Cylinder::center(void) const
{
    return this->_center;
}

double RayTracer::Cylinder::radius(void) const
{
    return this->_radius;
}

double RayTracer::Cylinder::height(void) const
{
    return this->_height;
}

// Methods
bool RayTracer::Cylinder::hits(const RayTracer::Ray &ray) const
{
    RayTracer::Math::Vector3D oc = ray.origin() - this->center();
    RayTracer::Math::Vector3D d = ray.direction();
    double a = d.x() * d.x() + d.z() * d.z();
    double b = 2 * (oc.x() * d.x() + oc.z() * d.z());
    double c = oc.x() * oc.x() + oc.z() * oc.z() - this->_radius * this->_radius;
    double discriminant = b * b - 4 * a * c;

    // --- Check side hits
    if (discriminant >= 0) {
        double sqrt_disc = std::sqrt(discriminant);
        double t0 = (-b - sqrt_disc) / (2 * a);
        double t1 = (-b + sqrt_disc) / (2 * a);

        for (double t : {t0, t1}) {
            if (t < 0) continue;
            double y = ray.origin().y() + t * d.y();
            double y0 = this->_center.y() - (this->_height / 2);
            double y1 = this->_center.y() + (this->_height / 2);
            if (y >= y0 && y <= y1)
                return true;
        }
    }

    // --- Check bottom cap
    double y0 = this->_center.y() - (this->_height / 2);
    if (std::abs(d.y()) > 1e-6) { // avoid division by 0
        double t_cap = (y0 - ray.origin().y()) / d.y();
        if (t_cap >= 0) {
            double x = ray.origin().x() + t_cap * d.x();
            double z = ray.origin().z() + t_cap * d.z();
            double dx = x - this->_center.x();
            double dz = z - this->_center.z();
            if ((dx * dx + dz * dz) <= this->_radius * this->_radius)
                return true;
        }
    }

    // --- Check top cap
    double y1 = this->_center.y() + (this->_height / 2);
    if (std::abs(d.y()) > 1e-6) {
        double t_cap = (y1 - ray.origin().y()) / d.y();
        if (t_cap >= 0) {
            double x = ray.origin().x() + t_cap * d.x();
            double z = ray.origin().z() + t_cap * d.z();
            double dx = x - this->_center.x();
            double dz = z - this-> _center.z();
            if ((dx * dx + dz * dz) <= this->_radius * this->_radius)
                return true;
        }
    }

    return false;
}
