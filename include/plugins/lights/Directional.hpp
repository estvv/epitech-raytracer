/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Directional
*/

#pragma once

#include "Point3D.hpp"

#include "ILights.hpp"

namespace RayTracer
{
    class Directional : public virtual ILights
    {
        public:
            // Constructors
            Directional();
            Directional(Math::Point3D origin);
            Directional(const Directional &light);

            // Destructors
            ~Directional();

            // Operators
            Directional &operator=(const Directional &light);

        private:
            Math::Point3D _origin;
    };
};
