/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

// Headers
#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace RayTracer
{
    namespace Math
    {
        class Rectangle3D
        {
            public:
                // Constructors
                Rectangle3D();
                Rectangle3D(Point3D origin, Vector3D bottom, Vector3D left);
                Rectangle3D(const Rectangle3D &rect);

                // Destructors
                ~Rectangle3D();

                // Operators
                Rectangle3D &operator=(const Rectangle3D &rect);

                // Methods
                Point3D pointAt(double u, double v);

            private:
                Point3D _origin;
                Vector3D _bottom;
                Vector3D _left;
        };
    };
};
