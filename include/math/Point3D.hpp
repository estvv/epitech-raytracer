/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#pragma once

// Libraries
#include <ostream>

// Headers
#include "Vector3D.hpp"


namespace RayTracer
{
    namespace Math
    {
        class Vector3D;
        class Point3D
        {
            public:
                // Constructors
                Point3D();
                Point3D(double x, double y, double z);
                Point3D(const Point3D &point);
                Point3D(Point3D &&point);

                // Destructors
                ~Point3D();

                // Operators
                Point3D &operator=(const Point3D &point);
                Point3D &operator=(Point3D &&point);

                bool operator==(const Point3D &point) const;
                bool operator!=(const Point3D &point) const;

                Vector3D operator+(const Point3D &point) const;
                Vector3D operator-(const Point3D &point) const;

                Point3D operator+(const Vector3D &vector) const;
                Point3D operator-(const Vector3D &vector) const;

                // Getters
                double getX(void) const;
                double getY(void) const;
                double getZ(void) const;

                // Setters
                void setX(const double &x);
                void setY(const double &y);
                void setZ(const double &z);

                // Methods
                RayTracer::Math::Point3D rotation(double angle, Point3D centroid, RayTracer::Math::Axis axis) const;

            private:
                double _x;
                double _y;
                double _z;
        };
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Math::Point3D &point);
};
