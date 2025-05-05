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
#include "ILights.hpp"
#include "Camera.hpp"
#include "PluginsLoader.hpp"

namespace RayTracer
{
    class Scene
    {
        public:
            // Constructors
            Scene(std::shared_ptr<Camera> camera, std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> objects, std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> lights, double ambient, double diffuse);
            Scene(const Scene &scene);
            Scene(Scene &&scene);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &scene);
            Scene &operator=(Scene &&scene);

            // Getters
            std::shared_ptr<Camera> getCamera(void) const;
            std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> getObjects(void) const;
            std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> getLights(void) const;
            double getAmbient(void) const;
            double getDiffuse(void) const;

        private:
            double _ambient;
            double _diffuse;
            std::shared_ptr<Camera> _camera;
            std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> _lights;
            std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> _objects;
    };
};
