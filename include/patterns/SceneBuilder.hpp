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
#include "IObjects3D.hpp"
#include "ILights.hpp"

namespace RayTracer
{
    class SceneBuilder
    {
        public:
            // Methods
            SceneBuilder &addCamera(const Camera &camera);
            SceneBuilder &addObjects(std::vector<std::shared_ptr<IObjects3D>> objects);
            SceneBuilder &addLights(std::vector<std::shared_ptr<ILights>> lights);
            SceneBuilder &addAmbient(double ambient);
            SceneBuilder &addDiffuse(double diffuse);

            // Builder
            Scene build(void);

        private:
            Camera _camera;
            double _diffuse;
            double _ambient;
            std::vector<std::shared_ptr<IObjects3D>> _objects;
            std::vector<std::shared_ptr<ILights>> _lights;
    };
}
