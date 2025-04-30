/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#pragma once

// Libraries
#include <cmath>
#include <vector>

// Headers
#include "Point3D.hpp"
#include "IObjects.hpp"
#include "Color.hpp"

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class Cylinder : public virtual IObjects
    {
        public:
            // Constructors
            Cylinder();
            Cylinder(Color color, double radius, double height, Math::Point3D center);

            // Destructors
            ~Cylinder();

            // Getters
            Math::Point3D center(void) const;
            double radius(void) const;
            double height(void) const;
            Color getColor(void) const;

            // Methods
            bool hits(const RayTracer::Ray &ray) const;
            Math::Vector3D normalAt(const Math::Point3D &point) const;
            double getHitDistance(const RayTracer::Ray &ray) const;

        private:
            Color _color;
            Math::Point3D _center;
            double _radius;
            double _height;
    };
}
