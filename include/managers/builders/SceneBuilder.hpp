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
            SceneBuilder &addTextures(std::map<std::string, std::shared_ptr<Texture>> textures);
            SceneBuilder &addAmbient(double ambient);
            SceneBuilder &addDepth(double depth);
            SceneBuilder &addBackgroundColor(const Color &backgroundColor);
            SceneBuilder &addAntialiasingN(double antialiasingN);
            SceneBuilder &addAmbientOcclusion(double ambientOcclusion);
            SceneBuilder &addColorBleedStrength(double colorBleedStrength);
            SceneBuilder &addShadingDetail(double shadingDetail);

            // Builder
            std::shared_ptr<Scene> build(void);

        private:
            std::shared_ptr<Camera> _camera;
            double _depth;
            double _ambient;
            double _antialiasingN;
            double _ambientOcclusion;
            double _colorBleedStrength;
            double _shadingDetail;
            std::vector<std::shared_ptr<Primitive>> _primitives;
            std::vector<std::shared_ptr<Light>> _lights;
            std::map<std::string, std::shared_ptr<Material>> _materials;
            std::map<std::string, std::shared_ptr<Texture>> _textures;
            Color _backgroundColor;
    };
};
