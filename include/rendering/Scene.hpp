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
#include <map>

// Headers
#include "Camera.hpp"
#include "PluginsManager.hpp"
#include "Primitive.hpp"
#include "Light.hpp"
#include "Material.hpp"
#include "Texture.hpp"

namespace RayTracer
{
    class Material;

    class Scene
    {
        public:
            // Constructors
            Scene(std::shared_ptr<Camera> camera, std::vector<std::shared_ptr<Primitive>> primitives, std::vector<std::shared_ptr<Light>> lights, std::map<std::string, std::shared_ptr<Material>> material, std::map<std::string, std::shared_ptr<Texture>> texture, double ambient, double diffuse, const Color &backgroundColor, double antialiasingN, double ambientOcclusion, double colorBleedStrength, double shadingDetail);
            Scene(const Scene &scene);
            Scene(Scene &&scene);

            // Destructors
            ~Scene();

            // Operators
            Scene &operator=(const Scene &scene);
            Scene &operator=(Scene &&scene);

            // Getters
            std::shared_ptr<Camera> getCamera(void) const;
            const std::vector<std::shared_ptr<Primitive>> &getPrimitives(void) const;
            const std::vector<std::shared_ptr<Light>> &getLights(void) const;
            const std::map<std::string, std::shared_ptr<Material>> &getMaterials(void) const;
            const std::map<std::string, std::shared_ptr<Texture>> &getTextures(void) const;
            double getAmbient(void) const;
            double getDepth(void) const;
            const Color &getBackgroundColor(void) const;
            double getAntialiasingN(void) const;
            double getAmbientOcclusion(void) const;
            double getColorBleedStrength(void) const;
            double getShadingDetail(void) const;

        private:
            double _ambient;
            double _depth;
            double _antialiasingN;
            double _ambientOcclusion;
            double _colorBleedStrength;
            double _shadingDetail;
            std::shared_ptr<Camera> _camera;
            std::vector<std::shared_ptr<Light>> _lights;
            std::vector<std::shared_ptr<Primitive>> _primitives;
            std::map<std::string, std::shared_ptr<Material>> _materials;
            std::map<std::string, std::shared_ptr<Texture>> _textures;
            Color _backgroundColor;
    };
};
