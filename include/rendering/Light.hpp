/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

// Headers
#include "ILights.hpp"
#include "LightFactory.hpp"

namespace RayTracer
{
    class Light
    {
        public:
            // Constructors
            Light(const std::shared_ptr<LightFactory> &loader, const std::shared_ptr<ILights> &Light);

            // Destructors
            ~Light();

            // Operators
            operator bool(void) const;

            // Getters
            std::shared_ptr<ILights> getLight(void) const;
            std::shared_ptr<LightFactory> getLoader(void) const;

        private:
            std::shared_ptr<LightFactory> _loader;
            std::shared_ptr<ILights> _light;
    };
};
