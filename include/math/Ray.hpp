/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#pragma once

// Libraries
#include <iostream>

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
            Math::Point3D getOrigin(void) const;
            Math::Vector3D getDirection(void) const;

        private:
            Math::Point3D _origin;
            Math::Vector3D _direction;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Ray &ray);
};
