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
            SceneBuilder &addPrimitives(std::vector<std::shared_ptr<Primitive>> primitives);
            SceneBuilder &addLights(std::vector<std::shared_ptr<Light>> lights);
            SceneBuilder &addMaterials(std::map<std::string, std::shared_ptr<Material>> material);
            SceneBuilder &addAmbient(double ambient);
            SceneBuilder &addDiffuse(double diffuse);
            SceneBuilder &addBackgroundColor(const Color &backgroundColor);

            // Builder
            std::shared_ptr<Scene> build(void);

        private:
            std::shared_ptr<Camera> _camera;
            double _diffuse;
            double _ambient;
            std::vector<std::shared_ptr<Primitive>> _primitives;
            std::vector<std::shared_ptr<Light>> _lights;
            std::map<std::string, std::shared_ptr<Material>> _materials;
            Color _backgroundColor;
    };
};
