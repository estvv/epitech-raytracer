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

namespace RayTracer
{
    class SceneBuilder
    {
        public:
            // Methods
            SceneBuilder &addCamera(const Camera &camera);
            SceneBuilder &addPrimitive(std::shared_ptr<IObjects3D> primitive);
            SceneBuilder &addObjects3D(std::vector<std::shared_ptr<IObjects3D>> Objects3D);

            // Builder
            Scene build(void);

        private:
            Camera _camera;
            std::vector<std::shared_ptr<IObjects3D>> _Objects3D;
    };
}
