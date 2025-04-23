/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IPrimitives
*/

#pragma once

// Libraries
#include "Ray.hpp"

namespace RayTracer
{
    class IPrimitives
    {
        public:
            // Destructors
            virtual ~IPrimitives() = default;

            // Methods
            virtual bool hits(const RayTracer::Ray &ray) const = 0;

        private:
    };
};
