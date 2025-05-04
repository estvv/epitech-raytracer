/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SceneBuilder
*/

#pragma once

// Libraries
#include <memory>
#include <vector>

// Headers
#include "Scene.hpp"
#include "Camera.hpp"
#include "IPrimitives.hpp"
#include "ILights.hpp"

namespace RayTracer
{
    class SceneBuilder
    {
        public:
            // Methods
            SceneBuilder &addCamera(const std::shared_ptr<Camera> &camera);
            SceneBuilder &addObjects(std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> objects);
            SceneBuilder &addLights(std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> lights);
            SceneBuilder &addAmbient(double ambient);
            SceneBuilder &addDiffuse(double diffuse);

            // Builder
            std::shared_ptr<Scene> build(void);

        private:
            std::shared_ptr<Camera> _camera;
            double _diffuse;
            double _ambient;
            std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::IPrimitives>>> _objects;
            std::vector<std::tuple<std::shared_ptr<RayTracer::PluginsLoader>, std::shared_ptr<RayTracer::ILights>>> _lights;
    };
}
