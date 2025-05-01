/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IPrimitives
*/

#pragma once

// Libraries
#include "Ray.hpp"
#include "Color.hpp"

namespace RayTracer
{
    class IPrimitives
    {
        public:
            // Destructors
            virtual ~IPrimitives() = default;

            // Getters
            virtual Color getColor(void) const = 0;

            // Methods
            virtual Math::Vector3D normalAt(const Math::Point3D &point) const = 0;
            virtual double getHitDistance(const Ray &ray) const = 0;

        private:
    };
};
