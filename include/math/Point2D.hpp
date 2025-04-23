/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point2D
*/

#pragma once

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

                // Destructors
                ~Point2D();

                // Getters
                double x(void) const;
                double y(void) const;

            private:
                double _x;
                double _y;
        };
    };
};
