/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ILights
*/

#pragma once

#include "Point3D.hpp"
#include "Color.hpp"

namespace RayTracer
{
    class ILights
    {
        public:
            virtual ~ILights() = default;

            // Getters
            virtual RayTracer::Math::Point3D getOrigin(void) const = 0;
            virtual RayTracer::Color getColor(void) const = 0;
    };
};
