/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

// Headers
#include "Rectangle3D.hpp"
#include "Ray.hpp"

namespace RayTracer
{
    class Camera
    {
        public:
            // Constructors
            Camera();

            // Destructors
            ~Camera();

            // Method
            Ray ray(double u, double v);

        private:
            math::Point3D _origin;
            math::Rectangle3D _screen;
    };
};
