/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#pragma once

#include <iostream>

namespace RayTracer
{
    class Color
    {
        public:
            // Constructors
            Color();
            Color(double rgb);
            Color(double r, double g, double b);
            Color(const RayTracer::Color &color);

            // Destructors
            ~Color();

            // Operators
            Color &operator=(const Color &color);

            // Getters
            double getRed(void) const;
            double getGreen(void) const;
            double getBlue(void) const;

            // Methods
            void clamp(double min, double max);

        private:
            double _r;
            double _g;
            double _b;
    };
};
