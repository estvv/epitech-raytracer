/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#pragma once

// Libraries
#include <iostream>
#include <algorithm>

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

            bool operator==(const Color &color) const;
            bool operator!=(const Color &color) const;

            Color operator+(const Color &color) const;
            Color &operator+=(const Color &color);
            Color operator-(const Color &color) const;
            Color &operator-=(const Color &color);
            Color operator*(const Color &color) const;
            Color &operator*=(const Color &color);
            Color operator/(const Color &color) const;
            Color &operator/=(const Color &color);

            Color operator+(double value) const;
            Color &operator+=(double value);
            Color operator-(double value) const;
            Color &operator-=(double value);
            Color operator*(double value) const;
            Color &operator*=(double value);
            Color operator/(double value) const;
            Color &operator/=(double value);

            // Getters
            double getRed(void) const;
            double getGreen(void) const;
            double getBlue(void) const;

            // Methods
            void clamp(double min = 0, double max = 255);

        private:
            double _r;
            double _g;
            double _b;
    };

    // Functions
    std::ostream &operator<<(std::ostream &os, const Color &color);
};
