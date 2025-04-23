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
            Ray(Math::Point3D origin, Math::Vector3D direction);

            // Destructors
            ~Ray();

            // Getters
            Math::Point3D origin(void) const;
            Math::Vector3D direction(void) const;

        private:
            Math::Point3D _origin;
            Math::Vector3D _direction;
    };
}
