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
            Scene(Camera camera, std::vector<std::shared_ptr<RayTracer::IObjects3D>> objects, std::vector<std::shared_ptr<RayTracer::ILights>> lights, double ambient, double diffuse);
            Scene(const Scene &other);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &other);

            // Getters
            Camera getCamera(void) const;
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> getObjects(void) const;
            std::vector<std::shared_ptr<RayTracer::ILights>> getLights(void) const;
            double getAmbient(void) const;
            double getDiffuse(void) const;

        private:
            double _ambient;
            double _diffuse;
            Camera _camera;
            std::vector<std::shared_ptr<RayTracer::ILights>> _lights;
            std::vector<std::shared_ptr<RayTracer::IObjects3D>> _objects;
    };
};
