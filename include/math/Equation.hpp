/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Equation.hpp
*/

#pragma once

// Libraries
#include <ostream>
#include <vector>
#include <math.h>
#include "Macros.hpp"

namespace RayTracer
{
    namespace Math
    {
        class Equation
        {
            public:
                static std::vector<double> solveQuadratic(double a, double b, double c);
                static std::vector<double> solveCubic(double a, double b, double c, double d);
                static std::vector<double> solveQuartic(double a, double b, double c, double d, double e);
                static bool isZero(double a);
                static double cbrt_safe(double x);
        };
    };
};
