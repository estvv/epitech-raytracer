/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rendering
*/

#pragma once

// Libraries
#include "Scene.hpp"

// Macros
#define EPSILON 1e-4

namespace RayTracer
{
    class Rendering
    {
        public:
            // Constructors
            Rendering();

            // Destructors
            ~Rendering();

            // Methods
            void render(std::shared_ptr<Scene> scene);

        private:
    };
};
