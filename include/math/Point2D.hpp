/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point2D
*/

#pragma once

// Libraries
#include <ostream>

namespace RayTracer
{
    namespace Math
    {
        class Point2D
        {
            public:
                // Constructors
                Point2D();
                Point2D(double x, double y);
                Point2D(const Point2D &point);
                Point2D(Point2D &&point);

                // Destructors
                ~Point2D();

                // Operators
                Point2D &operator=(const Point2D &point);
                Point2D &operator=(Point2D &&point);

                bool operator==(const Point2D &point) const;
                bool operator!=(const Point2D &point) const;

                // Getters
                double getX(void) const;
                double getY(void) const;

                // Setters
                void setX(const double &x);
                void setY(const double &y);

            private:
                double _x;
                double _y;
        };
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Math::Point2D &point);
};
