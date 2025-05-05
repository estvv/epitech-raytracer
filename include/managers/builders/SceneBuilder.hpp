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
#include "Primitive.hpp"
#include "Light.hpp"
#include "Material.hpp"

namespace RayTracer
{
    class SceneBuilder
    {
        public:
            // Methods
            SceneBuilder &addCamera(const std::shared_ptr<Camera> &camera);
            SceneBuilder &addPrimitives(std::vector<Primitive> primitives);
            SceneBuilder &addLights(std::vector<Light> lights);
            SceneBuilder &addMaterials(std::map<std::string, Material> material);
            SceneBuilder &addAmbient(double ambient);
            SceneBuilder &addDiffuse(double diffuse);

            // Builder
            std::shared_ptr<Scene> build(void);

        private:
            std::shared_ptr<Camera> _camera;
            double _diffuse;
            double _ambient;
            std::vector<Primitive> _primitives;
            std::vector<Light> _lights;
            std::map<std::string, Material> _materials;
    };
}
