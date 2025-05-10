/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Tracer
*/

#pragma once

#include "Scene.hpp"
#include "Color.hpp"
#include "Ray.hpp"
#include "Macros.hpp"

namespace RayTracer
{
    class Scene;

    class Tracer
    {
        public:
            // Constructors
            Tracer(const std::shared_ptr<Scene> &scene);

            // Destructors
            ~Tracer();

            // Methods
            std::pair<Color, bool> trace(const Ray &ray, int depth) const;
            Color getSkyColor(const Ray &ray) const;

        private:
            std::shared_ptr<Scene> _scene;
    };
};
