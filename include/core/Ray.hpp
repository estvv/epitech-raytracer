/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#pragma once

// Headers
#include "Point3D.hpp"

namespace RayTracer
{
    class Ray
    {
        public:
            // Constructors
            Ray();
            Ray(math::Point3D origin, math::Vector3D direction);

            // Destructors
            ~Ray();

            // Getters
            math::Point3D origin(void) const;
            math::Vector3D direction(void) const;

        private:
            math::Point3D _origin;
            math::Vector3D _direction;
    };
}
