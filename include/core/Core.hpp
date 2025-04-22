/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Core
*/

#pragma once

// Libraries
#include <iostream>

// Headers
#include "Camera.hpp"
#include "Sphere.hpp"
#include "Config.hpp"

namespace RayTracer
{
    class Core
    {
        public:
            // Constructors
            Core();

            // Destructors
            ~Core();

            // Methods
            int process(const std::string &name);

        private:
    };
};
