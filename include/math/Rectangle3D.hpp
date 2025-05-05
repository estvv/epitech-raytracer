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
                Rectangle3D(Rectangle3D &&rect);

                // Destructors
                ~Rectangle3D();

                // Operators
                Rectangle3D &operator=(const Rectangle3D &rect);
                Rectangle3D &operator=(Rectangle3D &&rect);

                bool operator==(const Rectangle3D &rect);
                bool operator!=(const Rectangle3D &rect);

                // Getters
                Point3D getOrigin(void) const;
                Vector3D getBottom(void) const;
                Vector3D getLeft(void) const;

                // Setters
                void setOrigin(const Point3D &point);
                void setBottom(const Vector3D &vector);
                void setLeft(const Vector3D &vector);

                // Methods
                Point3D pointAt(double u, double v);

            private:
                Point3D _origin;
                Vector3D _bottom;
                Vector3D _left;
        };
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Math::Rectangle3D &rectangle);
};
