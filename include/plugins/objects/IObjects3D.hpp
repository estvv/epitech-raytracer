/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IObjects3D
*/

#pragma once

// Libraries
#include "Ray.hpp"

namespace RayTracer
{
    class IObjects3D
    {
        public:
            // Destructors
            virtual ~IObjects3D() = default;

            // Methods
            virtual bool hits(const RayTracer::Ray &ray) const = 0;

        private:
    };
};
