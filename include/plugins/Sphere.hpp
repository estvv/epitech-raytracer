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
#include "Ray.hpp"

namespace RayTracer
{
    class Sphere {
        public:
            // Constructors
            Sphere();
            Sphere(math::Point3D center, double radius);

            // Destructors
            ~Sphere();

            // Getters
            math::Point3D center(void) const;
            double radius(void) const;

            // Methods
            bool hits(const RayTracer::Ray &ray) const;

        private:
            math::Point3D _center;
            double _radius;
    };
}
