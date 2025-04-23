/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#pragma once

// Libraries
#include <cmath>

// Headers
#include "Point3D.hpp"
#include "IObjects3D.hpp"

namespace RayTracer
{
    class Sphere : public virtual IObjects3D
    {
        public:
            // Constructors
            Sphere();
            Sphere(Math::Point3D center, double radius);

            // Destructors
            ~Sphere();

            // Getters
            Math::Point3D center(void) const;
            double radius(void) const;

            // Methods
            bool hits(const RayTracer::Ray &ray) const;

        private:
            Math::Point3D _center;
            double _radius;
    };
}
