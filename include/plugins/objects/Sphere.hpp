/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#pragma once

// Libraries
#include <cmath>
#include <vector>

// Headers
#include "Point3D.hpp"
#include "IObjects3D.hpp"
#include "Color.hpp"

namespace RayTracer
{
    class Sphere : public virtual IObjects3D
    {
        public:
            // Constructors
            Sphere();
            Sphere(Color color, double radius, Math::Point3D center);

            // Destructors
            ~Sphere();

            // Getters
            Math::Point3D getCenter(void) const;
            double getRadius(void) const;
            Color getColor(void) const;

            // Methods
            bool hits(const Ray &ray) const;
            Math::Vector3D normalAt(const Math::Point3D &point) const;

        private:
            Color _color;
            double _radius;
            Math::Point3D _center;
    };
}
