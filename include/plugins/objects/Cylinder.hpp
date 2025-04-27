/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#pragma once

// Libraries
#include <cmath>

// Headers
#include "Point3D.hpp"
#include "IObjects3D.hpp"

namespace RayTracer
{
    class Cylinder : public virtual IObjects3D
    {
        public:
            // Constructors
            Cylinder();
            Cylinder(Math::Point3D center, double radius, double height);

            // Destructors
            ~Cylinder();

            // Getters
            Math::Point3D center(void) const;
            double radius(void) const;
            double height(void) const;

            // Methods
            bool hits(const RayTracer::Ray &ray) const;

        private:
            Math::Point3D _center;
            double _radius;
            double _height;
    };
}
