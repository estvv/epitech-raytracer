/*
** EPITECH PROJECT, 2025
** Raytracer
** File description:
** Vector4D.hpp
*/

#pragma once

#include <cmath>
#include <iostream>

namespace RayTracer
{
    namespace Math
    {
        class Vector4D
        {
            public :
                // Constructors
                Vector4D();
                Vector4D(double x, double y, double z, double w);
                Vector4D(const Vector4D &vector);
                Vector4D(Vector4D &&vector);

                // Destructors
                ~Vector4D();

                // Operators
                Vector4D &operator=(const Vector4D &vector);
                Vector4D &operator=(Vector4D &&vector);

                bool operator==(const Vector4D &vector) const;
                bool operator!=(const Vector4D &vector) const;

                Vector4D operator+(const Vector4D &vector) const;
                Vector4D &operator+=(const Vector4D &vector);
                Vector4D operator-(const Vector4D &vector) const;
                Vector4D &operator-=(const Vector4D &vector);
                Vector4D operator*(const Vector4D &vector) const;
                Vector4D &operator*=(const Vector4D &vector);
                Vector4D operator/(const Vector4D &value) const;
                Vector4D &operator/=(const Vector4D &value);

                Vector4D operator+(double value) const;
                Vector4D &operator+=(double value);
                Vector4D operator-(double value) const;
                Vector4D &operator-=(double value);
                Vector4D operator*(double value) const;
                Vector4D &operator*=(double value);
                Vector4D operator/(double value) const;
                Vector4D &operator/=(double value);
                double &operator[](int index);

                // Setters
                void setX(const double &x);
                void setY(const double &y);
                void setZ(const double &z);
                void setW(const double &w);

                // Getters
                double getX(void) const;
                double getY(void) const;
                double getZ(void) const;
                double getW(void) const;

            private:
                double _x;
                double _y;
                double _z;
                double _w;
        };
    };
    std::ostream &operator<<(std::ostream &os, const Math::Vector4D &vector);
};