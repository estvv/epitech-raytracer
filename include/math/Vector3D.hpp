/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#pragma once

// Libraries
#include <cmath>
#include <ostream>
#include "Axis.hpp"
#include "Point3D.hpp"

namespace RayTracer
{
    namespace Math
    {
        class Point3D;
        class Vector3D
        {
            public:
                // Constructors
                Vector3D();
                Vector3D(double x, double y, double z);
                Vector3D(const Vector3D &vector);
                Vector3D(Vector3D &&vector);

                // Destructors
                ~Vector3D();

                // Operators
                Vector3D &operator=(const Vector3D &vector);
                Vector3D &operator=(Vector3D &&vector);

                bool operator==(const Vector3D &vector) const;
                bool operator!=(const Vector3D &vector) const;

                Vector3D operator+(const Vector3D &vector) const;
                Vector3D &operator+=(const Vector3D &vector);
                Vector3D operator-(const Vector3D &vector) const;
                Vector3D &operator-=(const Vector3D &vector);
                Vector3D operator*(const Vector3D &vector) const;
                Vector3D &operator*=(const Vector3D &vector);
                Vector3D operator/(const Vector3D &value) const;
                Vector3D &operator/=(const Vector3D &value);

                Vector3D operator+(double value) const;
                Vector3D &operator+=(double value);
                Vector3D operator-(double value) const;
                Vector3D &operator-=(double value);
                Vector3D operator*(double value) const;
                Vector3D &operator*=(double value);
                Vector3D operator/(double value) const;
                Vector3D &operator/=(double value);

                // Setters
                void setX(const double &x);
                void setY(const double &y);
                void setZ(const double &z);

                // Getters
                double getX(void) const;
                double getY(void) const;
                double getZ(void) const;

                // Methods
                double length(void) const;
                double dot(const Vector3D &vector) const;
                Vector3D normalized(void) const;
                Vector3D cross(const Vector3D &other) const;
                Vector3D rotation(double angle, RayTracer::Math::Point3D &centroid, RayTracer::Math::Axis axis);
                Vector3D reflect(const Vector3D &normal) const;
                Vector3D inverted(void) const;
                Vector3D randomHemisphereDirection(const Vector3D &normal);

            private:
                double _x;
                double _y;
                double _z;
        };
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Math::Vector3D &ray);
};
