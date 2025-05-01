/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Directional
*/

#pragma once

// Libraries
#include <memory>

// Headers
#include "ILights.hpp"
#include "Point3D.hpp"

namespace RayTracer
{
    class Directional : public virtual ILights
    {
        public:
            // Constructors
            Directional();
            Directional(Math::Point3D origin, Color color);
            Directional(const Directional &light);

            // Destructors
            ~Directional();

            // Operators
            Directional &operator=(const Directional &light);

            // Getters
            RayTracer::Math::Point3D getOrigin(void) const;
            RayTracer::Color getColor(void) const;

        private:
            Math::Point3D _origin;
            RayTracer::Color _color;
    };
};
