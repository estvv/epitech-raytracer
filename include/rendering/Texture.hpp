/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Texture
*/

#pragma once

// Libraries
#include <memory>
#include <vector>

// Headers
#include "Color.hpp"
#include "Point3D.hpp"

namespace RayTracer
{
    class Texture
    {
        public:
            // Destructors
            virtual ~Texture() = default;

            // Getters
            virtual Color getColorPatternAt(const Math::Point3D &point) const = 0;
            virtual Color getColorAtUV(double u, double v) const = 0;

            // Methods
            virtual void display(void) const = 0;

            // Attributes
            virtual void initAttributes(void) = 0;
            virtual bool setAttribute(const std::string &key, Parsing::Object value) = 0;
    };
};
