/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#pragma once

// Libraries
#include <vector>
#include <memory>

// Headers
#include "IPrimitives.hpp"
#include "Camera.hpp"

namespace RayTracer
{
    class Scene
    {
        public:
            // Constructors
            Scene(Camera camera);
            Scene(const Scene &other);
            // Scene(Scene &&other) = default;

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &other);
            // Scene &operator=(Scene &&other) = default;

            // Getters
            Camera camera(void);

        private:
            Camera _camera;
            // std::vector<std::unique_ptr<IPrimitives>> _primitives;
    };
};
