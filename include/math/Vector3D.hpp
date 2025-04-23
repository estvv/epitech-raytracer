/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#pragma once

// Libraries
#include <cmath>

namespace RayTracer
{
    namespace Math
    {
        class Vector3D
        {
            public:
                // Constructors
                Vector3D();
                Vector3D(double x, double y, double z);

                // Destructors
                ~Vector3D();

                // Operators
                Vector3D operator+(const Vector3D &vector) const;
                Vector3D &operator+=(const Vector3D &vector);
                Vector3D operator-(const Vector3D &vector) const;
                Vector3D &operator-=(const Vector3D &vector);
                Vector3D operator*(const Vector3D &vector) const;
                Vector3D &operator*=(const Vector3D &vector);
                Vector3D operator*(const double &value) const;
                Vector3D &operator*=(const double &value);
                Vector3D operator/(const double &value) const;
                Vector3D &operator/=(const double &value);

                // Getters
                double x(void) const;
                double y(void) const;
                double z(void) const;

                // Methods
                double length(void) const;
                double dot(const Vector3D &vector) const;

            private:
                double _x;
                double _y;
                double _z;
        };
    };
};
