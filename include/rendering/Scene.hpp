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
#include "ILights.hpp"
#include "Camera.hpp"

namespace RayTracer
{
    class Scene
    {
        public:
            // Constructors
            Scene(Camera camera, std::vector<std::shared_ptr<RayTracer::IObjects3D>> objects, std::vector<std::shared_ptr<RayTracer::ILights>> lights);
            Scene(const Scene &other);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &other);

            // Getters
            Camera getCamera(void);
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> getObjects(void);
            std::vector<std::shared_ptr<RayTracer::ILights>> getLights(void);

        private:
            Camera _camera;
            std::vector<std::shared_ptr<RayTracer::ILights>> _lights;
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> _objects;
    };
};
