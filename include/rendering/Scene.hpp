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
#include "IObjects3D.hpp"
#include "Camera.hpp"

namespace RayTracer
{
    class Scene
    {
        public:
            // Constructors
            Scene(Camera camera, std::vector<std::shared_ptr<RayTracer::IObjects3D>> Objects3D);
            Scene(const Scene &other);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &other);

            // Getters
            Camera camera(void);
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> Objects3D(void);

        private:
            Camera _camera;
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> _Objects3D;
    };
};
